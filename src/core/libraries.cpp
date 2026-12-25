#include "libraries.h"

#include <cctype>
#include <memory>
#include <set>
#include <utility>

#include "arl.h"
#include "cJSON.h"
#include "dawinci.h"
#include "portal.h"
#include "signature.h"

namespace kn {

const char* const LIBRARIES_PATH = "/mnt/ext1/system/config/knihovnicek-kniznice.json";
const char* const LIBRARIES_SIGNATURE_PATH = "/mnt/ext1/system/config/knihovnicek-kniznice.json.minisig";

namespace {

const char* const BUILT_IN[] = {
#include "libraries_data.inc"
};

const std::string SIGNED_NAME = "kniznice.json ";  // and the serial: the signed comment

const cJSON* member(const cJSON* object, const char* key) { return cJSON_GetObjectItemCaseSensitive(object, key); }

std::string text(const cJSON* object, const char* key) {
    const cJSON* v = member(object, key);
    return cJSON_IsString(v) && v->valuestring ? v->valuestring : std::string();
}

// Only a note for the reader: a wrong value is left out, it does not spoil the list.
int eloanLimit(const cJSON* item) {
    const cJSON* v = member(item, "eloanLimit");
    if (!cJSON_IsNumber(v) || !(v->valuedouble >= 1 && v->valuedouble <= 99)) return -1;
    const int limit = static_cast<int>(v->valuedouble);
    return limit == v->valuedouble ? limit : -1;
}

// The system has to agree with what the address makes the app do (KatalogClient).
bool systemFits(const std::string& system, const CatalogUrl& u) {
    if (isArl(u) != (system == "arl") || isPortal(u) != (system == "portal")) return false;
    return system == "dawinci" || !isDawinci(u);
}

enum class Entry { Ok, Skip, Bad };

Entry parseEntry(const cJSON* item, KnownCatalog& c) {
    c.name = text(item, "name");
    c.url = text(item, "url");
    c.town = text(item, "town");
    c.webOnly = cJSON_IsTrue(member(item, "webOnly"));
    c.eloanLimit = eloanLimit(item);
    c.system = text(item, "system");
    const std::string& system = c.system;
    CatalogUrl u;
    if (c.name.empty() || system.empty() || !parseCatalogUrl(c.url, u) || u.text() != c.url) return Entry::Bad;
    if (system != "tritius" && system != "dawinci" && system != "arl" && system != "portal")
        return c.webOnly ? Entry::Ok : Entry::Skip;
    c.dawinci = system == "dawinci";
    return systemFits(system, u) ? Entry::Ok : Entry::Bad;
}

bool parseCountry(const cJSON* regions, bool czech, std::set<std::string>& urls, std::vector<KnownCatalog>& out) {
    const cJSON* region = nullptr;
    cJSON_ArrayForEach(region, regions) {
        const cJSON* item = nullptr;
        cJSON_ArrayForEach(item, member(region, "libraries")) {
            KnownCatalog c;
            c.region = text(region, "region");
            c.czech = czech;
            const Entry entry = parseEntry(item, c);
            if (entry == Entry::Bad || !urls.insert(c.url).second) return false;
            if (entry == Entry::Ok) out.push_back(std::move(c));
        }
    }
    return true;
}

}  // namespace

bool parseLibraries(const std::string& json, LibraryList& out) {
    std::unique_ptr<cJSON, void (*)(cJSON*)> root(cJSON_Parse(json.c_str()), cJSON_Delete);
    const cJSON* serial = member(root.get(), "serial");
    if (!cJSON_IsNumber(serial) || serial->valuedouble < 1 || serial->valuedouble > 1e12) return false;
    LibraryList list;
    list.serial = static_cast<long long>(serial->valuedouble);
    if (static_cast<double>(list.serial) != serial->valuedouble) return false;
    std::set<std::string> urls;
    if (!parseCountry(member(root.get(), "slovak"), false, urls, list.catalogs) ||
        !parseCountry(member(root.get(), "czech"), true, urls, list.catalogs) || list.catalogs.empty())
        return false;
    out = std::move(list);
    return true;
}

std::string builtInLibrariesJson() {
    std::string json;
    for (const char* line : BUILT_IN) json += std::string(line) + "\n";
    return json;
}

long long signedSerial(const std::string& minisig) {
    const std::string start = "\ntrusted comment: " + SIGNED_NAME;
    size_t pos = minisig.find(start);
    if (pos == std::string::npos) return -1;
    long long serial = 0;
    size_t first = pos + start.size(), p = first;
    for (; p < minisig.size() && std::isdigit(static_cast<unsigned char>(minisig[p])); ++p) {
        if (p - first >= 12) return -1;
        serial = serial * 10 + (minisig[p] - '0');
    }
    if (p == first || p == minisig.size() || (minisig[p] != '\n' && minisig[p] != '\r')) return -1;
    return serial;
}

bool openLibraries(const std::string& json, const std::string& minisig, const std::vector<std::string>& keys,
                   long long newerThan, LibraryList& out) {
    const long long serial = signedSerial(minisig);
    LibraryList list;
    if (serial <= newerThan || !verifyMinisign(json, minisig, keys, SIGNED_NAME + std::to_string(serial)) ||
        !parseLibraries(json, list) || list.serial != serial)
        return false;
    out = std::move(list);
    return true;
}

}  // namespace kn
