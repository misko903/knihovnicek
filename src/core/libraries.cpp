#include "libraries.h"

#include <memory>
#include <set>
#include <utility>

#include "arl.h"
#include "cJSON.h"
#include "dawinci.h"
#include "portal.h"

namespace kn {

namespace {

const char* const BUILT_IN[] = {
#include "libraries_data.inc"
};

const cJSON* member(const cJSON* object, const char* key) { return cJSON_GetObjectItemCaseSensitive(object, key); }

std::string text(const cJSON* object, const char* key) {
    const cJSON* v = member(object, key);
    return cJSON_IsString(v) && v->valuestring ? v->valuestring : std::string();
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
    const std::string system = text(item, "system");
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

}  // namespace kn
