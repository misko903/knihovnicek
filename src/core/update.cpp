#include "update.h"

#include <cctype>
#include <memory>
#include <vector>

#include "cJSON.h"
#include "miniz.h"

// The program for the readers with RK3566 lies next to the one for Allwinner, in the package and in the reader.
#ifdef KN_RK3566
#define KN_PROGRAM "knihovnicek-rk3566"
#else
#define KN_PROGRAM "knihovnicek"
#endif

namespace kn {

const char* const UPDATE_API = "https://api.github.com/repos/misko903/knihovnicek/releases/latest";
const char* const UPDATE_ASSET = "knihovnicek-pocketbook.zip";
const char* const UPDATE_SIGNATURE = "knihovnicek-pocketbook.zip.minisig";
const char* const APP_PATH = "/mnt/ext1/applications/knihovnicek.app";
const char* const PROGRAM_PATH = "/mnt/ext1/applications/knihovnicek/" KN_PROGRAM;
const char* const BACKUP_PATH = "/mnt/ext1/applications/knihovnicek/" KN_PROGRAM ".old";
const char* const PENDING_PATH = "/mnt/ext1/applications/knihovnicek/update.pending";
const char* const TRIED_PATH = "/mnt/ext1/applications/knihovnicek/update.tried";
const char* const FAILED_PATH = "/mnt/ext1/applications/knihovnicek/update.failed";
// The same text as assets/knihovnicek.app (a test checks it).
const char* const LAUNCHER_SCRIPT =
    "#!/bin/sh\n"
    "# Knihovn\xC3\xAD\xC4\x8D" "ek. Firmware 6.11 and newer refuses system libraries that ask for an executable stack\n"
    "# (libinkview.so) in other than PocketBook's own applications; allow them, then start the program.\n"
    "export GLIBC_TUNABLES=\"${GLIBC_TUNABLES}${GLIBC_TUNABLES:+:}glibc.rtld.execstack=2\"\n"
    "D=/mnt/ext1/applications/knihovnicek\n"
    "# Readers with RK3566 have hard-float libraries and their own program, the others soft-float ones. A program\n"
    "# whose libraries do not load cannot even answer --check; after a bad update the previous one answers.\n"
    "P=knihovnicek\n"
    "if [ -e /lib/ld-linux-armhf.so.3 ]; then\n"
    "  for f in knihovnicek-rk3566 knihovnicek-rk3566.old; do\n"
    "    if \"$D/$f\" --check >/dev/null 2>&1; then\n"
    "      P=knihovnicek-rk3566\n"
    "      break\n"
    "    fi\n"
    "  done\n"
    "fi\n"
    "# After an update $P.old is the previous program. It comes back when the new one is missing\n"
    "# or did not confirm its first start (it then deletes update.pending, see src/core/update.h).\n"
    "if [ -f \"$D/$P.old\" ]; then\n"
    "  if [ ! -f \"$D/$P\" ]; then\n"
    "    mv \"$D/$P.old\" \"$D/$P\"\n"
    "  elif [ -f \"$D/update.pending\" ]; then\n"
    "    if [ -f \"$D/update.tried\" ]; then\n"
    "      mv -f \"$D/$P.old\" \"$D/$P\" && mv -f \"$D/update.pending\" \"$D/update.failed\"\n"
    "      rm -f \"$D/update.tried\"\n"
    "    else\n"
    "      : > \"$D/update.tried\"\n"
    "    fi\n"
    "  fi\n"
    "fi\n"
    "exec \"$D/$P\" \"$@\"\n";

namespace {

// "v1.2.3" -> {1, 2, 3}; empty when it does not start with a number (after an optional "v").
std::vector<long> parts(const std::string& s) {
    std::vector<long> out;
    size_t i = 0;
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
    if (i < s.size() && (s[i] == 'v' || s[i] == 'V')) ++i;
    if (i >= s.size() || !std::isdigit(static_cast<unsigned char>(s[i]))) return out;
    long n = -1;
    for (; i <= s.size(); ++i) {
        if (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) {
            n = (n < 0 ? 0 : n * 10) + (s[i] - '0');
        } else if (n >= 0) {
            out.push_back(n);
            n = -1;
        }
    }
    return out;
}

// "sha256:<64 hex digits>" -> the digits in lower case, "" for anything else.
std::string sha256Digest(const std::string& digest) {
    const std::string prefix = "sha256:";
    if (digest.compare(0, prefix.size(), prefix) != 0 || digest.size() != prefix.size() + 64) return std::string();
    std::string out;
    for (size_t i = prefix.size(); i < digest.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(digest[i]);
        if (!std::isxdigit(c)) return std::string();
        out += static_cast<char>(std::tolower(c));
    }
    return out;
}

}  // namespace

bool isReleaseVersion(const std::string& v) { return !parts(v).empty(); }

bool isNewer(const std::string& latest, const std::string& current) {
    auto a = parts(latest), b = parts(current);
    if (a.empty()) return false;
    if (b.empty()) return true;
    for (size_t i = 0; i < std::max(a.size(), b.size()); ++i) {
        long x = i < a.size() ? a[i] : 0, y = i < b.size() ? b[i] : 0;
        if (x != y) return x > y;
    }
    return false;
}

namespace {

const size_t NOTE_CHARS = 90;  // characters (not bytes) of an item without a bold lead

std::string trimmed(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r");
    return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

// Markdown marks and control characters out, whitespace collapsed.
std::string plainText(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c == '`' || (c == '*' && i + 1 < s.size() && s[i + 1] == '*')) {
            if (c == '*') ++i;
            continue;
        }
        if (c < 0x20 || c == ' ') {
            if (!out.empty() && out.back() != ' ') out += ' ';
            continue;
        }
        out += static_cast<char>(c);
    }
    return trimmed(out);
}

// At most max UTF-8 characters, cut after a whole word, "…" added when cut.
std::string shortened(const std::string& s, size_t max) {
    size_t chars = 0, i = 0;
    for (; i < s.size(); ++i)
        if ((static_cast<unsigned char>(s[i]) & 0xC0) != 0x80 && ++chars > max) break;
    if (i >= s.size()) return s;
    size_t space = s.rfind(' ', i);
    std::string cut = trimmed(s.substr(0, space != std::string::npos && space > 0 ? space : i));
    while (!cut.empty() && (cut.back() == ',' || cut.back() == ':' || cut.back() == ';')) cut.pop_back();
    return cut + "\xE2\x80\xA6";
}

}  // namespace

std::vector<std::string> releaseNotes(const std::string& body) {
    std::vector<std::string> notes;
    bool inList = false, more = false;
    size_t start = 0;
    while (start <= body.size()) {
        size_t end = body.find('\n', start);
        if (end == std::string::npos) end = body.size();
        const std::string line = trimmed(body.substr(start, end - start));
        start = end + 1;
        if (line.rfind("## What's Changed", 0) == 0 || line.rfind("**Full Changelog**", 0) == 0) break;
        const bool item = line.size() > 2 && (line[0] == '-' || line[0] == '*') && line[1] == ' ';
        if (!item) {
            if (inList && !line.empty()) break;  // the first list is over
            continue;
        }
        inList = true;
        if (notes.size() == RELEASE_NOTES_MAX) {
            more = true;
            break;
        }
        std::string text = trimmed(line.substr(2)), note;
        size_t close = text.compare(0, 2, "**") == 0 ? text.find("**", 2) : std::string::npos;
        if (close != std::string::npos) note = plainText(text.substr(2, close - 2));
        while (!note.empty() && (note.back() == ':' || note.back() == '.')) note.pop_back();
        if (note.empty()) note = shortened(plainText(text), NOTE_CHARS);
        if (!note.empty()) notes.push_back(note);
    }
    if (more) notes.push_back("\xE2\x80\xA6");
    return notes;
}

bool parseRelease(const std::string& json, Release& out, std::string& err) {
    std::unique_ptr<cJSON, void (*)(cJSON*)> root(cJSON_Parse(json.c_str()), cJSON_Delete);
    const cJSON* tag = root ? cJSON_GetObjectItemCaseSensitive(root.get(), "tag_name") : nullptr;
    if (!cJSON_IsString(tag) || !tag->valuestring) {
        err = "invalid release";
        return false;
    }
    out = Release();
    out.version = tag->valuestring;
    const cJSON* body = cJSON_GetObjectItemCaseSensitive(root.get(), "body");
    if (cJSON_IsString(body) && body->valuestring) out.notes = releaseNotes(body->valuestring);
    const cJSON* a = nullptr;
    cJSON_ArrayForEach(a, cJSON_GetObjectItemCaseSensitive(root.get(), "assets")) {
        const cJSON* name = cJSON_GetObjectItemCaseSensitive(a, "name");
        const cJSON* url = cJSON_GetObjectItemCaseSensitive(a, "browser_download_url");
        if (cJSON_IsString(name) && std::string(name->valuestring) == UPDATE_ASSET && cJSON_IsString(url)) {
            out.url = url->valuestring;
            const cJSON* digest = cJSON_GetObjectItemCaseSensitive(a, "digest");
            out.sha256 = cJSON_IsString(digest) ? sha256Digest(digest->valuestring) : std::string();
        }
        if (cJSON_IsString(name) && std::string(name->valuestring) == UPDATE_SIGNATURE && cJSON_IsString(url))
            out.signatureUrl = url->valuestring;
    }
    return true;
}

std::vector<std::string> updateKeys() {
    return {
#include "update_keys.inc"
    };
}

std::string updateComment(const std::string& version) { return std::string(UPDATE_ASSET) + " " + version; }

bool updateDue(long long lastCheck, long long now) { return lastCheck > now || now - lastCheck >= 86400; }

bool programFromPackage(const std::string& zip, std::string& program) {
    const mz_uint64 MAX_PROGRAM = 32 * 1024 * 1024;
    program.clear();
    mz_zip_archive z;
    mz_zip_zero_struct(&z);
    if (!mz_zip_reader_init_mem(&z, zip.data(), zip.size(), 0)) return false;
    const int i = mz_zip_reader_locate_file(&z, "applications/knihovnicek/" KN_PROGRAM, nullptr,
                                            MZ_ZIP_FLAG_CASE_SENSITIVE);
    mz_zip_archive_file_stat st;
    bool ok = i >= 0 && mz_zip_reader_file_stat(&z, static_cast<mz_uint>(i), &st) && st.m_uncomp_size > 0 &&
              st.m_uncomp_size <= MAX_PROGRAM;
    if (ok) {
        program.assign(static_cast<size_t>(st.m_uncomp_size), '\0');
        ok = mz_zip_reader_extract_to_mem(&z, static_cast<mz_uint>(i), &program[0], program.size(), 0);  // checks CRC-32
    }
    mz_zip_reader_end(&z);
    if (!ok) program.clear();
    return ok;
}

bool isProgramFile(const std::string& head) {
    return head.size() >= 4 && head.compare(0, 4, std::string("\x7f" "ELF", 4)) == 0;
}

bool looksLikeApp(const std::string& head, long long size) {
    return size >= 100 * 1024 && isProgramFile(head);
}

UpdateState updateState(const std::string& pending, const std::string& failed, bool hasBackup,
                        const std::string& current) {
    if (!pending.empty()) {
        if (pending == current) return UpdateState::Confirm;
        return hasBackup ? UpdateState::OldStillRuns : UpdateState::Leftover;
    }
    if (!failed.empty() && failed != current) return UpdateState::RolledBack;
    return UpdateState::None;
}

}  // namespace kn
