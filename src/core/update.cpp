#include "update.h"

#include <cctype>
#include <memory>
#include <vector>

#include "cJSON.h"

namespace kn {

const char* const UPDATE_API = "https://api.github.com/repos/misko903/knihovnicek/releases/latest";
const char* const UPDATE_ASSET = "knihovnicek.bin";  // GitHub does not allow ".app" assets
const char* const APP_PATH = "/mnt/ext1/applications/knihovnicek.app";
const char* const PROGRAM_PATH = "/mnt/ext1/applications/knihovnicek/knihovnicek";
// The same text as assets/knihovnicek.app (a test checks it).
const char* const LAUNCHER_SCRIPT =
    "#!/bin/sh\n"
    "# Knihovn\xC3\xAD\xC4\x8D" "ek. Firmware 6.11 and newer refuses system libraries that ask for an executable stack\n"
    "# (libinkview.so) in other than PocketBook's own applications; allow them, then start the program.\n"
    "export GLIBC_TUNABLES=\"${GLIBC_TUNABLES}${GLIBC_TUNABLES:+:}glibc.rtld.execstack=2\"\n"
    "exec /mnt/ext1/applications/knihovnicek/knihovnicek \"$@\"\n";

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

bool parseRelease(const std::string& json, Release& out, std::string& err) {
    std::unique_ptr<cJSON, void (*)(cJSON*)> root(cJSON_Parse(json.c_str()), cJSON_Delete);
    const cJSON* tag = root ? cJSON_GetObjectItemCaseSensitive(root.get(), "tag_name") : nullptr;
    if (!cJSON_IsString(tag) || !tag->valuestring) {
        err = "invalid release";
        return false;
    }
    out = Release();
    out.version = tag->valuestring;
    const cJSON* a = nullptr;
    cJSON_ArrayForEach(a, cJSON_GetObjectItemCaseSensitive(root.get(), "assets")) {
        const cJSON* name = cJSON_GetObjectItemCaseSensitive(a, "name");
        const cJSON* url = cJSON_GetObjectItemCaseSensitive(a, "browser_download_url");
        if (cJSON_IsString(name) && std::string(name->valuestring) == UPDATE_ASSET && cJSON_IsString(url))
            out.url = url->valuestring;
    }
    return true;
}

bool updateDue(long long lastCheck, long long now) { return lastCheck > now || now - lastCheck >= 86400; }

bool isProgramFile(const std::string& head) {
    return head.size() >= 4 && head.compare(0, 4, std::string("\x7f" "ELF", 4)) == 0;
}

bool looksLikeApp(const std::string& head, long long size) {
    return size >= 100 * 1024 && isProgramFile(head);
}

}  // namespace kn
