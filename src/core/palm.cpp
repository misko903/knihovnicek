#include "palm.h"

#include <cstdlib>
#include <memory>
#include <set>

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
    std::string names;
    std::set<std::string> seen;
    const cJSON* persons = cJSON_GetObjectItemCaseSensitive(book, "persons");
    const cJSON* p = nullptr;
    cJSON_ArrayForEach(p, persons) {
        const cJSON* a = cJSON_GetObjectItemCaseSensitive(p, "author");
        if (str(p, "type") != "author" || !cJSON_IsObject(a)) continue;
        std::string full = trim(str(a, "firstname") + " " + str(a, "surname"));
        if (full.empty() || !seen.insert(full).second) continue;
        if (!names.empty()) names += ", ";
        names += full;
    }
    return names;
}

}  // namespace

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
