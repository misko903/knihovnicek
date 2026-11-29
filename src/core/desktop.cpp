#include "desktop.h"

#include <cstring>
#include <memory>

#include "cJSON.h"

namespace kn {

const char* const VIEW_JSON_PATH = "/mnt/ext1/system/config/desktop/view.json";

namespace {

// The firmware lists every program in /mnt/ext1/applications as "UR_<name>" among the user
// applications and starts it itself; an entry with this key only sets its title and icons.
const char* const ID = "UR_knihovnicek";
// Written by the first version: an own entry with a relative path (could not be started) that
// was put among the PocketBook applications.
const char* const OLD_ID = "U_knihovnicek";

cJSON* item(cJSON* parent, const char* key) { return cJSON_GetObjectItemCaseSensitive(parent, key); }

cJSON* pathObject(const char* path) {
    cJSON* o = cJSON_CreateObject();
    cJSON_AddStringToObject(o, "path", path);
    return o;
}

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

bool addDesktopEntry(const std::string& viewJson, std::string& out) {
    std::unique_ptr<cJSON, void (*)(cJSON*)> root(cJSON_Parse(viewJson.c_str()), cJSON_Delete);
    if (!root || !cJSON_IsObject(root.get())) return false;
    cJSON* apps = item(root.get(), "applications");
    if (!cJSON_IsObject(apps)) return false;

    bool changed = false;
    if (item(apps, OLD_ID)) {
        cJSON_DeleteItemFromObjectCaseSensitive(apps, OLD_ID);
        changed = true;
    }
    if (removeFromGroups(root.get(), OLD_ID)) changed = true;
    if (!item(apps, ID)) {
        cJSON* e = cJSON_CreateObject();
        cJSON_AddStringToObject(e, "title", "Knihovníček");
        cJSON_AddItemToObject(e, "icon", pathObject("applications/knihovnicek/icon.bmp"));
        cJSON_AddItemToObject(e, "focused_icon", pathObject("applications/knihovnicek/icon_f.bmp"));
        cJSON_AddItemToObject(apps, ID, e);
        changed = true;
    }
    if (!changed) return false;
    char* s = cJSON_Print(root.get());
    if (!s) return false;
    out = s;
    cJSON_free(s);
    return true;
}

}  // namespace kn
