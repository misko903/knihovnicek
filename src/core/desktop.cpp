#include "desktop.h"

#include <cstring>
#include <memory>

#include "cJSON.h"

namespace kn {

const char* const VIEW_JSON_PATH = "/mnt/ext1/system/config/desktop/view.json";

namespace {

cJSON* item(cJSON* parent, const char* key) { return cJSON_GetObjectItemCaseSensitive(parent, key); }

// Removes every occurrence of value from the "apps" arrays of the groups; true when found.
bool removeFromGroups(cJSON* root, const char* value) {
    bool removed = false;
    cJSON* g = nullptr;
    cJSON_ArrayForEach(g, item(item(root, "view"), "groups")) {
        cJSON* apps = item(g, "apps");
        if (!cJSON_IsArray(apps)) continue;
        for (int i = cJSON_GetArraySize(apps) - 1; i >= 0; --i) {
            cJSON* a = cJSON_GetArrayItem(apps, i);
            if (cJSON_IsString(a) && std::strcmp(a->valuestring, value) == 0) {
                cJSON_DeleteItemFromArray(apps, i);
                removed = true;
            }
        }
    }
    return removed;
}

}  // namespace

bool removeDesktopEntries(const std::string& viewJson, std::string& out) {
    std::unique_ptr<cJSON, void (*)(cJSON*)> root(cJSON_Parse(viewJson.c_str()), cJSON_Delete);
    if (!root || !cJSON_IsObject(root.get())) return false;
    bool changed = false;
    cJSON* apps = item(root.get(), "applications");
    for (const char* id : {"U_knihovnicek", "UR_knihovnicek"}) {
        if (cJSON_IsObject(apps) && item(apps, id)) {
            cJSON_DeleteItemFromObjectCaseSensitive(apps, id);
            changed = true;
        }
        if (removeFromGroups(root.get(), id)) changed = true;
    }
    if (!changed) return false;
    char* s = cJSON_Print(root.get());
    if (!s) return false;
    out = s;
    cJSON_free(s);
    return true;
}

}  // namespace kn
