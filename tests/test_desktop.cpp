#include "cJSON.h"
#include "desktop.h"
#include "test.h"

namespace {

// Shortened view.json of a PocketBook Verse Pro (firmware 6.x).
const char* VIEW = R"({
    "version": "7",
    "applications": {
        "_comment": [ "Fields - application key id, must start from \"U_\" for user application\n", "end." ]
    },
    "view": {
        "_comment": [ "\"groups\" - array of application groups\n" ],
        "groups": [
            { "title": "@General", "sort": "title", "apps": [ "PB_Browser", "PB_Settings" ] },
            { "title": "@Games", "sort": "title", "apps": [ "PB_Chess" ] }
        ]
    }
})";

// What earlier versions wrote: U_knihovnicek with a relative path (could not be started) in
// @General, and UR_knihovnicek (the firmware does not accept icons for user apps).
const char* OLD = R"({
    "applications": {
        "_comment": [ "x" ],
        "U_knihovnicek": { "path": "applications/knihovnicek.app", "title": "Knihovníček" },
        "UR_knihovnicek": { "title": "Knihovníček", "icon": { "path": "applications/knihovnicek/icon.bmp" } }
    },
    "view": { "groups": [ { "title": "@General", "apps": [ "PB_Settings", "U_knihovnicek" ] } ] }
})";

cJSON* obj(cJSON* parent, const char* key) { return cJSON_GetObjectItemCaseSensitive(parent, key); }

int countInGroups(cJSON* root, const char* id) {
    int n = 0;
    cJSON* g = nullptr;
    cJSON_ArrayForEach(g, obj(obj(root, "view"), "groups")) {
        cJSON* a = nullptr;
        cJSON_ArrayForEach(a, obj(g, "apps")) if (cJSON_IsString(a) && std::string(a->valuestring) == id)++ n;
    }
    return n;
}

}  // namespace

TEST(desktop_clean_file_untouched) {
    std::string out;
    CHECK(!kn::removeDesktopEntries(VIEW, out));
}

TEST(desktop_removes_old_entries) {
    std::string out;
    CHECK(kn::removeDesktopEntries(OLD, out));
    cJSON* root = cJSON_Parse(out.c_str());
    CHECK(root != nullptr);
    if (!root) return;
    CHECK(obj(obj(root, "applications"), "U_knihovnicek") == nullptr);
    CHECK(obj(obj(root, "applications"), "UR_knihovnicek") == nullptr);
    CHECK(cJSON_IsArray(obj(obj(root, "applications"), "_comment")));
    CHECK_EQ(countInGroups(root, "U_knihovnicek"), 0);
    CHECK_EQ(countInGroups(root, "PB_Settings"), 1);
    cJSON_Delete(root);
}

TEST(desktop_second_cleanup_changes_nothing) {
    std::string once, twice;
    CHECK(kn::removeDesktopEntries(OLD, once));
    CHECK(!kn::removeDesktopEntries(once, twice));
}

TEST(desktop_refuses_unknown_shapes) {
    std::string out;
    CHECK(!kn::removeDesktopEntries("{broken", out));
    CHECK(!kn::removeDesktopEntries("[]", out));
}
