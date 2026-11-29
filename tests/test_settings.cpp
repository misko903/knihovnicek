#include "settings.h"
#include "test.h"

TEST(settings_defaults) {
    kn::Settings s;
    CHECK(s.parse(""));
    CHECK_EQ(s.dir, std::string("/mnt/ext1/Knihovnicek"));
    CHECK(s.email.empty());
    CHECK(!s.hasLogin());
}

TEST(settings_roundtrip) {
    kn::Settings s;
    s.email = "a@b.sk";
    s.password = "p=ss word #1\\";
    s.dir = "/mnt/ext2/Knihy";
    kn::Settings t;
    CHECK(t.parse(s.serialize()));
    CHECK_EQ(t.email, s.email);
    CHECK_EQ(t.password, s.password);
    CHECK_EQ(t.dir, s.dir);
    CHECK(t.hasLogin());
}

TEST(settings_newline_in_value) {
    kn::Settings s;
    s.password = "a\nb\r";
    kn::Settings t;
    t.parse(s.serialize());
    CHECK_EQ(t.password, std::string("a\nb\r"));
}

TEST(settings_ignores_junk_and_empty_dir) {
    kn::Settings t;
    t.parse("# comment\nnonsense\nemail=x@y.cz\r\ndir=\n");
    CHECK_EQ(t.email, std::string("x@y.cz"));
    CHECK_EQ(t.dir, std::string("/mnt/ext1/Knihovnicek"));
}

TEST(settings_start_actions) {
    kn::Settings s;
    CHECK(!s.autoDownload);  // nothing is downloaded at start unless asked for
    CHECK(!s.autoClean);     // files are never deleted unless asked for
    s.autoDownload = true;
    s.autoClean = true;
    kn::Settings t;
    t.parse(s.serialize());
    CHECK(t.autoDownload);
    CHECK(t.autoClean);
}
