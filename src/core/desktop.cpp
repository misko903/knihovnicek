#include "desktop.h"

#include <cstring>
#include <memory>

#include "cJSON.h"

namespace kn {

const char* const VIEW_JSON_PATH = "/mnt/ext1/system/config/desktop/view.json";

namespace {

const char* const ID = "U_knihovnicek";
const char* const USER_APP_ID = "UR_knihovnicek";
const char* const APP_PATH = "/mnt/ext1/applications/knihovnicek.app";

#include "desktop_icons.inc"

cJSON* item(cJSON* parent, const char* key) { return cJSON_GetObjectItemCaseSensitive(parent, key); }

cJSON* pathObject(const char* path) {
    cJSON* o = cJSON_CreateObject();
    cJSON_AddStringToObject(o, "path", path);
    return o;
}

bool inArray(cJSON* array, const char* value) {
    cJSON* a = nullptr;
    cJSON_ArrayForEach(a, array) if (cJSON_IsString(a) && std::strcmp(a->valuestring, value) == 0) return true;
    return false;
}

void removeFrom(cJSON* array, const char* value) {
    for (int i = cJSON_GetArraySize(array) - 1; i >= 0; --i) {
        cJSON* a = cJSON_GetArrayItem(array, i);
        if (cJSON_IsString(a) && std::strcmp(a->valuestring, value) == 0) cJSON_DeleteItemFromArray(array, i);
    }
}

cJSON* newEntry() {
    cJSON* e = cJSON_CreateObject();
    cJSON_AddStringToObject(e, "path", APP_PATH);
    cJSON_AddStringToObject(e, "title", "Knihovníček");
    cJSON_AddItemToObject(e, "icon", pathObject("applications/knihovnicek/icon.bmp"));
    cJSON_AddItemToObject(e, "focused_icon", pathObject("applications/knihovnicek/icon_f.bmp"));
    return e;
}

}  // namespace

std::vector<IconFile> desktopIcons() {
    const std::string dir = "/mnt/ext1/applications/knihovnicek/";
    return {{dir + "icon.bmp", std::string(reinterpret_cast<const char*>(ICON_BMP), sizeof ICON_BMP)},
            {dir + "icon_f.bmp", std::string(reinterpret_cast<const char*>(ICON_F_BMP), sizeof ICON_F_BMP)}};
}

bool addDesktopEntry(const std::string& viewJson, std::string& out, bool& sort) {
    std::unique_ptr<cJSON, void (*)(cJSON*)> root(cJSON_Parse(viewJson.c_str()), cJSON_Delete);
    if (!root || !cJSON_IsObject(root.get())) return false;
    cJSON* apps = item(root.get(), "applications");
    cJSON* groups = item(item(root.get(), "view"), "groups");
    if (!cJSON_IsObject(apps) || !cJSON_IsArray(groups) || cJSON_GetArraySize(groups) == 0) return false;

    bool changed = false;
    if (item(apps, USER_APP_ID)) {
        cJSON_DeleteItemFromObjectCaseSensitive(apps, USER_APP_ID);
        changed = true;
    }
    cJSON* e = item(apps, ID);
    cJSON* path = item(e, "path");
    if (!cJSON_IsObject(e) || !cJSON_IsString(path) || std::strcmp(path->valuestring, APP_PATH) != 0) {
        if (e) cJSON_DeleteItemFromObjectCaseSensitive(apps, ID);
        cJSON_AddItemToObject(apps, ID, newEntry());
        changed = true;
    }

    bool listed = false;
    cJSON* services = nullptr;
    cJSON* general = nullptr;
    cJSON* g = nullptr;
    cJSON_ArrayForEach(g, groups) {
        if (!cJSON_IsObject(g)) continue;
        if (inArray(item(g, "apps"), ID)) listed = true;
        cJSON* title = item(g, "title");
        if (!cJSON_IsString(title)) continue;
        if (!services && std::strcmp(title->valuestring, "@Services") == 0) services = g;
        if (!general && std::strcmp(title->valuestring, "@General") == 0) general = g;
    }
    if (sort && services && inArray(item(general, "apps"), ID)) {
        removeFrom(item(general, "apps"), ID);
        listed = false;
    }
    if (!listed) {
        cJSON* target = services ? services : general ? general : cJSON_GetArrayItem(groups, 0);
        if (!cJSON_IsObject(target)) return false;
        cJSON* list = item(target, "apps");
        if (!list) {
            list = cJSON_CreateArray();
            cJSON_AddItemToObject(target, "apps", list);
        }
        if (!cJSON_IsArray(list)) return false;
        cJSON_AddItemToArray(list, cJSON_CreateString(ID));
        changed = true;
    }
    if (services) sort = false;
    if (!changed) return false;
    char* s = cJSON_Print(root.get());
    if (!s) return false;
    out = s;
    cJSON_free(s);
    return true;
}

}  // namespace kn
