#include <fstream>
#include <sstream>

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

// What earlier versions wrote: U_knihovnicek with a relative path (could not be started) and
// UR_knihovnicek (the firmware does not accept icons for its own user-app entries).
const char* OLD = R"({
    "applications": {
        "U_knihovnicek": { "path": "applications/knihovnicek.app", "title": "Knihovníček" },
        "UR_knihovnicek": { "title": "Knihovníček", "icon": { "path": "applications/knihovnicek/icon.bmp" } }
    },
    "view": { "groups": [ { "title": "@General", "apps": [ "PB_Settings", "U_knihovnicek" ] } ] }
})";

const std::string APP_PATH = "/mnt/ext1/applications/knihovnicek.app";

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

TEST(desktop_icons_are_the_shipped_files) {
    auto icons = kn::desktopIcons();
    CHECK_EQ(icons.size(), size_t(2));
    const std::string dir = "/mnt/ext1/applications/knihovnicek/";
    for (const auto& icon : icons) {
        CHECK_EQ(icon.path.substr(0, dir.size()), dir);
        std::ifstream in("assets/" + icon.path.substr(dir.size()), std::ios::binary);
        std::stringstream s;
        s << in.rdbuf();
        CHECK(!s.str().empty());
        CHECK(s.str() == icon.data);
    }
    // the paths the desktop entry points to
    std::string out;
    CHECK(kn::addDesktopEntry(VIEW, out));
    for (const auto& icon : icons) CHECK(out.find("\"" + icon.path.substr(10) + "\"") != std::string::npos);
}

TEST(desktop_adds_entry_and_group) {
    std::string out;
    CHECK(kn::addDesktopEntry(VIEW, out));
    cJSON* root = cJSON_Parse(out.c_str());
    CHECK(root != nullptr);
    if (!root) return;
    cJSON* e = obj(obj(root, "applications"), "U_knihovnicek");
    CHECK(cJSON_IsObject(e));
    CHECK_EQ(std::string(obj(e, "path")->valuestring), APP_PATH);
    CHECK_EQ(std::string(obj(e, "title")->valuestring), std::string("Knihovníček"));
    CHECK_EQ(std::string(obj(obj(e, "icon"), "path")->valuestring), std::string("applications/knihovnicek/icon.bmp"));
    CHECK_EQ(std::string(obj(obj(e, "focused_icon"), "path")->valuestring),
             std::string("applications/knihovnicek/icon_f.bmp"));
    cJSON* general = cJSON_GetArrayItem(obj(obj(root, "view"), "groups"), 0);
    CHECK_EQ(cJSON_GetArraySize(obj(general, "apps")), 3);
    CHECK_EQ(countInGroups(root, "U_knihovnicek"), 1);
    CHECK_EQ(std::string(obj(root, "version")->valuestring), std::string("7"));
    CHECK(cJSON_IsArray(obj(obj(root, "applications"), "_comment")));
    cJSON_Delete(root);
}

TEST(desktop_fixes_old_entries) {
    std::string out;
    CHECK(kn::addDesktopEntry(OLD, out));
    cJSON* root = cJSON_Parse(out.c_str());
    cJSON* e = obj(obj(root, "applications"), "U_knihovnicek");
    CHECK_EQ(std::string(obj(e, "path")->valuestring), APP_PATH);
    CHECK(cJSON_IsObject(obj(e, "icon")));
    CHECK(obj(obj(root, "applications"), "UR_knihovnicek") == nullptr);
    CHECK_EQ(countInGroups(root, "U_knihovnicek"), 1);
    CHECK_EQ(countInGroups(root, "PB_Settings"), 1);
    cJSON_Delete(root);
}

TEST(desktop_second_run_changes_nothing) {
    std::string once, twice;
    CHECK(kn::addDesktopEntry(VIEW, once));
    CHECK(!kn::addDesktopEntry(once, twice));
}

TEST(desktop_no_general_uses_first_group) {
    std::string out;
    CHECK(kn::addDesktopEntry(R"({"applications":{},"view":{"groups":[{"title":"X","apps":[]}]}})", out));
    cJSON* root = cJSON_Parse(out.c_str());
    CHECK_EQ(countInGroups(root, "U_knihovnicek"), 1);
    cJSON_Delete(root);
}

TEST(desktop_refuses_unknown_shapes) {
    std::string out;
    CHECK(!kn::addDesktopEntry("{broken", out));
    CHECK(!kn::addDesktopEntry("[]", out));
    CHECK(!kn::addDesktopEntry(R"({"applications":{}})", out));                      // no view
    CHECK(!kn::addDesktopEntry(R"({"applications":{},"view":{"groups":[]}})", out));  // no group
    CHECK(!kn::addDesktopEntry(R"({"view":{"groups":[{"title":"X","apps":[]}]}})", out));  // no applications
}
