#include "palm.h"

#include <cstdlib>
#include <memory>
#include <set>
#include <vector>

#include "cJSON.h"
#include "util.h"

namespace kn {

const char* const PALM_BASE = "https://prodapp.palmknihy.cz";

namespace {

using Json = std::unique_ptr<cJSON, void (*)(cJSON*)>;

Json parse(const std::string& body) { return Json(cJSON_Parse(body.c_str()), cJSON_Delete); }

std::string str(const cJSON* obj, const char* key) {
    const cJSON* v = cJSON_GetObjectItemCaseSensitive(obj, key);
    return cJSON_IsString(v) && v->valuestring ? v->valuestring : "";
}

// Number or numeric string -> value; false when missing or null.
bool num(const cJSON* obj, const char* key, long long& out) {
    const cJSON* v = cJSON_GetObjectItemCaseSensitive(obj, key);
    if (cJSON_IsNumber(v)) {
        out = static_cast<long long>(v->valuedouble);
        return true;
    }
    if (cJSON_IsString(v) && v->valuestring && *v->valuestring) {
        char* end = nullptr;
        long long n = std::strtoll(v->valuestring, &end, 10);
        if (end && *end == '\0') {
            out = n;
            return true;
        }
    }
    return false;
}

std::string authorsOf(const cJSON* book) {
    std::vector<std::string> names;
    const cJSON* persons = cJSON_GetObjectItemCaseSensitive(book, "persons");
    const cJSON* p = nullptr;
    cJSON_ArrayForEach(p, persons) {
        const cJSON* a = cJSON_GetObjectItemCaseSensitive(p, "author");
        if (str(p, "type") != "author" || !cJSON_IsObject(a)) continue;
        names.push_back(str(a, "firstname") + " " + str(a, "surname"));
    }
    return joinAuthors(names);
}

// Formats and size from "files" of a loan: [{"mime": "application/pdf", "size": 20294828, ...}].
void readFiles(const cJSON* book, Rent& r) {
    const cJSON* files = cJSON_GetObjectItemCaseSensitive(book, "files");
    bool epub = false, pdf = false;
    const cJSON* f = nullptr;
    cJSON_ArrayForEach(f, files) {
        const std::string mime = toLower(str(f, "mime"));
        if (mime.find("/epub") != std::string::npos) epub = true;
        else if (mime.find("/pdf") != std::string::npos) pdf = true;
    }
    if (epub) r.formats = "EPUB";
    if (pdf) r.formats += epub ? ", PDF" : "PDF";
    long long size = 0;
    if (!r.formats.empty() && cJSON_GetArraySize(files) == 1 && num(cJSON_GetArrayItem(files, 0), "size", size) && size > 0)
        r.size = size;
}

// Words of a name, lower case (ASCII), without titles such as "Sir"; spaces, no-break spaces and
// invisible characters separate words.
std::vector<std::string> nameWords(const std::string& name) {
    std::vector<std::string> words;
    std::string w;
    auto flush = [&] {
        std::string l = toLower(w);
        if (!l.empty() && l != "sir" && l != "dr." && l != "dr" && l != "prof." && l != "ing." && l != "mgr.")
            words.push_back(l);
        w.clear();
    };
    for (size_t i = 0; i < name.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(name[i]);
        if (c == ' ' || c == '\t' || c == ',') {
            flush();
        } else if (c == 0xC2 && i + 1 < name.size() && static_cast<unsigned char>(name[i + 1]) == 0xA0) {
            flush();  // no-break space
            ++i;
        } else if (c == 0xE2 && i + 2 < name.size() && static_cast<unsigned char>(name[i + 1]) == 0x80 &&
                   (static_cast<unsigned char>(name[i + 2]) >= 0x8B && static_cast<unsigned char>(name[i + 2]) <= 0x8F)) {
            flush();  // zero-width space / joiners / direction marks
            i += 2;
        } else if (c == 0xEF && i + 2 < name.size() && static_cast<unsigned char>(name[i + 1]) == 0xBB &&
                   static_cast<unsigned char>(name[i + 2]) == 0xBF) {
            i += 2;  // BOM
        } else {
            w += name[i];
        }
    }
    flush();
    return words;
}

std::string cleanName(const std::string& name) {
    std::string out;
    std::vector<std::string> raw;
    std::string w;
    // keep the original spelling, only normalise the separators
    for (size_t i = 0; i <= name.size(); ++i) {
        unsigned char c = i < name.size() ? static_cast<unsigned char>(name[i]) : ' ';
        size_t skip = 0;
        if (c == 0xC2 && i + 1 < name.size() && static_cast<unsigned char>(name[i + 1]) == 0xA0) skip = 1;
        else if (c == 0xE2 && i + 2 < name.size() && static_cast<unsigned char>(name[i + 1]) == 0x80 &&
                 static_cast<unsigned char>(name[i + 2]) >= 0x8B && static_cast<unsigned char>(name[i + 2]) <= 0x8F)
            skip = 2;
        else if (c == 0xEF && i + 2 < name.size() && static_cast<unsigned char>(name[i + 1]) == 0xBB &&
                 static_cast<unsigned char>(name[i + 2]) == 0xBF) {
            i += 2;
            continue;
        }
        if (c == ' ' || c == '\t' || skip) {
            if (!w.empty()) raw.push_back(w);
            w.clear();
            i += skip;
        } else {
            w += name[i];
        }
    }
    for (const auto& r : raw) out += (out.empty() ? "" : " ") + r;
    return out;
}

// The same person written differently: same last word (surname) somewhere in the other name and
// first names starting alike ("Arthur" / "Artur"), or no first name at all ("Sir Doyle").
bool samePerson(const std::vector<std::string>& a, const std::vector<std::string>& b) {
    if (a.empty() || b.empty()) return false;
    auto has = [](const std::vector<std::string>& ws, const std::string& w) {
        for (const auto& x : ws)
            if (x == w) return true;
        return false;
    };
    if (!has(b, a.back()) && !has(a, b.back())) return false;
    if (a.size() == 1 || b.size() == 1) return true;
    return a.front().compare(0, 3, b.front(), 0, 3) == 0;
}

}  // namespace

std::string joinAuthors(const std::vector<std::string>& names) {
    std::vector<std::vector<std::string>> kept;
    std::string out;
    for (const auto& n : names) {
        std::string name = cleanName(n);
        std::vector<std::string> words = nameWords(name);
        if (words.empty()) continue;
        bool dup = false;
        for (const auto& k : kept)
            if (samePerson(k, words)) dup = true;
        if (dup) continue;
        kept.push_back(words);
        if (!out.empty()) out += ", ";
        out += name;
    }
    return out;
}

bool parseLogin(const std::string& body, std::string& token, std::string& err) {
    Json j = parse(body);
    if (!j || str(j.get(), "token").empty()) {
        err = "Palmknihy: invalid answer";
        return false;
    }
    token = str(j.get(), "token");
    return true;
}

bool parseRents(const std::string& body, std::vector<Rent>& out, std::string& err) {
    Json j = parse(body);
    if (!j || !cJSON_IsObject(j.get())) {
        err = "Palmknihy: invalid answer";
        return false;
    }
    out.clear();
    const cJSON* b = nullptr;
    cJSON_ArrayForEach(b, cJSON_GetObjectItemCaseSensitive(j.get(), "results")) {
        Rent r;
        if (str(b, "item_type") == "audiobook" || !num(b, "palm_id", r.palmId)) continue;
        if (!num(b, "variant_palm_id", r.variantPalmId)) r.variantPalmId = 1;
        r.title = str(b, "title");
        if (r.title.empty()) r.title = "?";
        r.authors = authorsOf(b);
        r.endTime = str(b, "end_time");
        readFiles(b, r);
        out.push_back(r);
    }
    return true;
}

bool parseFileInfo(const std::string& body, long long palmId, FileInfo& out, std::string& err) {
    Json j = parse(body);
    if (!j || !cJSON_IsObject(j.get())) {
        err = "Palmknihy: invalid answer";
        return false;
    }
    out = FileInfo();
    const cJSON* status = cJSON_GetObjectItemCaseSensitive(j.get(), "status");
    std::string file = str(j.get(), "file");
    if (!cJSON_IsTrue(status) || file.empty()) return true;  // not ready yet
    out.ready = true;
    size_t q = file.find('?');
    auto params = parseQuery(q == std::string::npos ? "" : file.substr(q + 1));
    out.baseName = safeName(params["filename"], "book-" + std::to_string(palmId));
    const std::string& cdn = params["url"];
    out.url = toLower(cdn).compare(0, 24, "https://cdn.palmknihy.cz") == 0 ? cdn : file;
    return true;
}

std::string loginBody(const std::string& email, const std::string& password) {
    Json j(cJSON_CreateObject(), cJSON_Delete);
    cJSON_AddStringToObject(j.get(), "email", email.c_str());
    cJSON_AddStringToObject(j.get(), "password", password.c_str());
    char* s = cJSON_PrintUnformatted(j.get());
    std::string out = s ? s : "{}";
    cJSON_free(s);
    return out;
}

}  // namespace kn
