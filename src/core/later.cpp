#include "later.h"

#include <algorithm>
#include <memory>

#include "cJSON.h"

namespace kn {

const char* const LATER_PATH = "/mnt/ext1/system/config/knihovnicek-later.json";

namespace {

std::string str(const cJSON* obj, const char* key) {
    const cJSON* v = cJSON_GetObjectItemCaseSensitive(obj, key);
    return cJSON_IsString(v) && v->valuestring ? v->valuestring : "";
}

long long number(const cJSON* obj, const char* key) {
    const cJSON* v = cJSON_GetObjectItemCaseSensitive(obj, key);
    return cJSON_IsNumber(v) ? static_cast<long long>(v->valuedouble) : 0;
}

std::vector<std::string> strings(const cJSON* obj, const char* key) {
    std::vector<std::string> out;
    const cJSON* v = nullptr;
    cJSON_ArrayForEach(v, cJSON_GetObjectItemCaseSensitive(obj, key)) {
        if (cJSON_IsString(v) && v->valuestring) out.push_back(v->valuestring);
    }
    return out;
}

void addStrings(cJSON* obj, const char* key, const std::vector<std::string>& items) {
    cJSON* a = cJSON_AddArrayToObject(obj, key);
    for (const auto& s : items) cJSON_AddItemToArray(a, cJSON_CreateString(s.c_str()));
}

}  // namespace

bool LaterList::load(const std::string& json) {
    items_.clear();
    std::unique_ptr<cJSON, void (*)(cJSON*)> j(cJSON_Parse(json.c_str()), cJSON_Delete);
    if (!j || !cJSON_IsArray(j.get())) return false;
    const cJSON* o = nullptr;
    cJSON_ArrayForEach(o, j.get()) {
        Item i;
        i.catalog = str(o, "catalog");
        i.work.workId = number(o, "work_id");
        if (i.catalog.empty() || i.work.workId <= 0 || has(i.catalog, i.work.workId)) continue;
        i.work.palmId = number(o, "palm_id");
        i.work.title = str(o, "title");
        i.work.publishInfo = str(o, "publish_info");
        i.work.authors = strings(o, "authors");
        i.work.keywords = strings(o, "keywords");
        i.work.ebook = true;
        items_.push_back(i);
    }
    return true;
}

std::string LaterList::save() const {
    std::unique_ptr<cJSON, void (*)(cJSON*)> j(cJSON_CreateArray(), cJSON_Delete);
    for (const Item& i : items_) {
        cJSON* o = cJSON_CreateObject();
        cJSON_AddStringToObject(o, "catalog", i.catalog.c_str());
        cJSON_AddNumberToObject(o, "work_id", static_cast<double>(i.work.workId));
        cJSON_AddNumberToObject(o, "palm_id", static_cast<double>(i.work.palmId));
        cJSON_AddStringToObject(o, "title", i.work.title.c_str());
        cJSON_AddStringToObject(o, "publish_info", i.work.publishInfo.c_str());
        addStrings(o, "authors", i.work.authors);
        addStrings(o, "keywords", i.work.keywords);
        cJSON_AddItemToArray(j.get(), o);
    }
    char* s = cJSON_Print(j.get());
    std::string out = s ? s : "[]";
    cJSON_free(s);
    return out;
}

bool LaterList::has(const std::string& catalog, long long workId) const {
    return std::any_of(items_.begin(), items_.end(),
                       [&](const Item& i) { return i.work.workId == workId && i.catalog == catalog; });
}

bool LaterList::add(const std::string& catalog, const Work& w) {
    if (!has(catalog, w.workId) && items_.size() >= LATER_SIZE) return false;
    Item item{catalog, w};  // a copy first: w may be one of the items
    remove(catalog, w.workId);
    items_.insert(items_.begin(), item);
    return true;
}

bool LaterList::remove(const std::string& catalog, long long workId) {
    auto it = std::remove_if(items_.begin(), items_.end(),
                             [&](const Item& i) { return i.work.workId == workId && i.catalog == catalog; });
    bool found = it != items_.end();
    items_.erase(it, items_.end());
    return found;
}

std::vector<Work> LaterList::of(const std::string& catalog) const {
    std::vector<Work> out;
    for (const Item& i : items_)
        if (i.catalog == catalog) out.push_back(i.work);
    return out;
}

}  // namespace kn
