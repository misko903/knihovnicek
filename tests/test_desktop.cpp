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

// What version 1 wrote: a U_ entry with a relative path (not startable) in @General.
const char* OLD = R"({
    "applications": {
        "U_knihovnicek": { "path": "applications/knihovnicek.app", "title": "Knihovníček" }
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

TEST(desktop_sets_icon_of_user_app) {
    std::string out;
    CHECK(kn::addDesktopEntry(VIEW, out));
    cJSON* root = cJSON_Parse(out.c_str());
    CHECK(root != nullptr);
    if (!root) return;
    cJSON* e = obj(obj(root, "applications"), "UR_knihovnicek");
    CHECK(cJSON_IsObject(e));
    CHECK(obj(e, "path") == nullptr);  // the firmware starts its own user apps
    CHECK_EQ(std::string(obj(e, "title")->valuestring), std::string("Knihovníček"));
    CHECK_EQ(std::string(obj(obj(e, "icon"), "path")->valuestring), std::string("applications/knihovnicek/icon.bmp"));
    CHECK_EQ(std::string(obj(obj(e, "focused_icon"), "path")->valuestring),
             std::string("applications/knihovnicek/icon_f.bmp"));
    // not put among the PocketBook applications; the rest is kept
    CHECK_EQ(countInGroups(root, "UR_knihovnicek"), 0);
    CHECK_EQ(cJSON_GetArraySize(obj(cJSON_GetArrayItem(obj(obj(root, "view"), "groups"), 0), "apps")), 2);
    CHECK_EQ(std::string(obj(root, "version")->valuestring), std::string("7"));
    CHECK(cJSON_IsArray(obj(obj(root, "applications"), "_comment")));
    cJSON_Delete(root);
}

TEST(desktop_removes_old_entry) {
    std::string out;
    CHECK(kn::addDesktopEntry(OLD, out));
    cJSON* root = cJSON_Parse(out.c_str());
    CHECK(obj(obj(root, "applications"), "U_knihovnicek") == nullptr);
    CHECK(cJSON_IsObject(obj(obj(root, "applications"), "UR_knihovnicek")));
    CHECK_EQ(countInGroups(root, "U_knihovnicek"), 0);
    CHECK_EQ(countInGroups(root, "PB_Settings"), 1);
    cJSON_Delete(root);
}

TEST(desktop_second_run_changes_nothing) {
    std::string once, twice;
    CHECK(kn::addDesktopEntry(VIEW, once));
    CHECK(!kn::addDesktopEntry(once, twice));
}

TEST(desktop_refuses_unknown_shapes) {
    std::string out;
    CHECK(!kn::addDesktopEntry("{broken", out));
    CHECK(!kn::addDesktopEntry("[]", out));
    CHECK(!kn::addDesktopEntry(R"({"view":{"groups":[]}})", out));  // no applications
}
