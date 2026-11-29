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

TEST(desktop_adds_entry_and_group) {
    std::string out;
    CHECK(kn::addDesktopEntry(VIEW, out));
    cJSON* root = cJSON_Parse(out.c_str());
    CHECK(root != nullptr);
    if (!root) return;
    cJSON* e = obj(obj(root, "applications"), "U_knihovnicek");
    CHECK(cJSON_IsObject(e));
    CHECK_EQ(std::string(obj(e, "path")->valuestring), std::string("applications/knihovnicek.app"));
    CHECK_EQ(std::string(obj(e, "title")->valuestring), std::string("Knihovníček"));
    CHECK_EQ(std::string(obj(obj(e, "icon"), "path")->valuestring), std::string("applications/knihovnicek/icon.bmp"));
    CHECK_EQ(std::string(obj(obj(e, "focused_icon"), "path")->valuestring),
             std::string("applications/knihovnicek/icon_f.bmp"));
    // added to @General, other content kept
    cJSON* general = cJSON_GetArrayItem(obj(obj(root, "view"), "groups"), 0);
    CHECK_EQ(cJSON_GetArraySize(obj(general, "apps")), 3);
    CHECK_EQ(countInGroups(root, "U_knihovnicek"), 1);
    CHECK_EQ(std::string(obj(root, "version")->valuestring), std::string("7"));
    CHECK(cJSON_IsArray(obj(obj(root, "applications"), "_comment")));
    cJSON_Delete(root);
}

TEST(desktop_second_run_changes_nothing) {
    std::string once, twice;
    CHECK(kn::addDesktopEntry(VIEW, once));
    CHECK(!kn::addDesktopEntry(once, twice));
}

TEST(desktop_entry_exists_but_not_in_group) {
    std::string once, twice;
    kn::addDesktopEntry(VIEW, once);
    cJSON* root = cJSON_Parse(once.c_str());
    cJSON* general = cJSON_GetArrayItem(obj(obj(root, "view"), "groups"), 0);
    cJSON_DeleteItemFromArray(obj(general, "apps"), 2);
    char* s = cJSON_Print(root);
    std::string removed = s;
    cJSON_free(s);
    cJSON_Delete(root);
    CHECK(kn::addDesktopEntry(removed, twice));
    cJSON* r2 = cJSON_Parse(twice.c_str());
    CHECK_EQ(countInGroups(r2, "U_knihovnicek"), 1);
    cJSON_Delete(r2);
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
    CHECK(!kn::addDesktopEntry(R"({"applications":{}})", out));                     // no view
    CHECK(!kn::addDesktopEntry(R"({"applications":{},"view":{"groups":[]}})", out));  // no group
    CHECK(!kn::addDesktopEntry(R"({"view":{"groups":[{"title":"X","apps":[]}]}})", out));  // no applications
}
