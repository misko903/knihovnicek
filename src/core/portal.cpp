#include "portal.h"

#include <cctype>
#include <cstdlib>
#include <memory>

#include "cJSON.h"
#include "util.h"

namespace kn {

namespace {

const std::string RECORD = "palmknihy.";  // "palmknihy.422190"

std::string text(const cJSON* v) { return cJSON_IsString(v) && v->valuestring ? trim(v->valuestring) : std::string(); }

std::string withoutComma(std::string s) {
    if (!s.empty() && s.back() == ',') s.pop_back();
    return trim(s);
}

// "Andrzej Sapkowski, 1948-" -> "Andrzej Sapkowski"
std::string withoutYears(const std::string& name) {
    for (size_t pos = name.find(", "); pos != std::string::npos; pos = name.find(", ", pos + 1))
        if (pos + 2 < name.size() && std::isdigit(static_cast<unsigned char>(name[pos + 2]))) return name.substr(0, pos);
    return withoutComma(name);
}

std::string firstOf(const cJSON* record, const char* key) {
    return withoutComma(text(cJSON_GetArrayItem(cJSON_GetObjectItemCaseSensitive(record, key), 0)));
}

}  // namespace

const char* const PORTAL_URL = "https://www.knihovny.cz";

bool isPortal(const CatalogUrl& u) { return u.host == PORTAL_URL; }

std::string portalSearchUrl(const CatalogUrl& u, const std::string& query, int page) {
    std::string url = u.host + "/api/v1/search?type=AllFields&lookfor=" + urlEncode(searchWords(query)) +
                      "&limit=" + std::to_string(KATALOG_PAGE_SIZE) + "&page=" + std::to_string(page);
    for (const char* filter : {"region_institution_facet_mv:\"2/Others/ebook/PALMKNIHY/\"",
                               "record_format_facet_mv:\"0/EBOOK/\"", "statuses_facet_mv:\"member\""})
        url += "&filter%5B%5D=" + urlEncode(filter);
    for (const char* field : {"id", "title", "primaryAuthors", "publishers", "publicationDates"})
        url += std::string("&field%5B%5D=") + field;
    return url;
}

SearchPage parsePortalSearch(const std::string& json) {
    SearchPage page;
    page.total = -1;
    std::unique_ptr<cJSON, void (*)(cJSON*)> root(cJSON_Parse(json.c_str()), cJSON_Delete);
    const cJSON* count = cJSON_GetObjectItemCaseSensitive(root.get(), "resultCount");
    if (!cJSON_IsNumber(count)) return page;
    page.total = count->valueint;
    const cJSON* record = nullptr;
    cJSON_ArrayForEach(record, cJSON_GetObjectItemCaseSensitive(root.get(), "records")) {  // missing when none found
        const std::string id = text(cJSON_GetObjectItemCaseSensitive(record, "id"));
        Work w;
        if (id.compare(0, RECORD.size(), RECORD) == 0) w.palmId = std::atoll(id.c_str() + RECORD.size());
        w.title = text(cJSON_GetObjectItemCaseSensitive(record, "title"));
        if (w.palmId <= 0 || w.title.empty()) continue;
        w.workId = w.palmId;
        w.ebook = true;
        const cJSON* author = nullptr;
        cJSON_ArrayForEach(author, cJSON_GetObjectItemCaseSensitive(record, "primaryAuthors")) {
            std::string name = withoutYears(text(author));
            if (!name.empty()) w.authors.push_back(name);
        }
        w.publishInfo = firstOf(record, "publishers");
        const std::string year = firstOf(record, "publicationDates");
        if (!year.empty()) w.publishInfo += (w.publishInfo.empty() ? "" : ", ") + year;
        page.works.push_back(w);
    }
    return page;
}

std::string portalRecordUrl(const CatalogUrl& u, long long palmId) {
    return u.host + "/Record/" + RECORD + std::to_string(palmId);
}

}  // namespace kn
