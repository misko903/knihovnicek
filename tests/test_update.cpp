#include "settings.h"
#include "test.h"
#include <fstream>
#include <sstream>

#include "update.h"

TEST(update_is_newer) {
    CHECK(kn::isNewer("v0.2.0", "v0.1.0"));
    CHECK(kn::isNewer("0.1.1", "v0.1.0"));
    CHECK(kn::isNewer("v1.0", "v0.9.9"));
    CHECK(kn::isNewer("v0.10.0", "v0.9.0"));
    CHECK(!kn::isNewer("v0.1.0", "v0.1.0"));
    CHECK(!kn::isNewer("v0.1", "v0.1.0"));
    CHECK(!kn::isNewer("v0.0.9", "v0.1.0"));
    CHECK(!kn::isNewer("nightly", "v0.1.0"));
}

TEST(launcher_is_the_shipped_script) {
    std::ifstream in("assets/knihovnicek.app", std::ios::binary);
    std::stringstream s;
    s << in.rdbuf();
    CHECK_EQ(s.str(), std::string(kn::LAUNCHER_SCRIPT));
    CHECK(s.str().find("glibc.rtld.execstack=2") != std::string::npos);
    CHECK(s.str().find(std::string("exec ") + kn::PROGRAM_PATH + " ") != std::string::npos);
    CHECK(s.str().find('\r') == std::string::npos);
}

TEST(program_file_is_elf) {
    CHECK(kn::isProgramFile(std::string("\x7f" "ELF\x01\x01", 6)));
    CHECK(!kn::isProgramFile("#!/bin/sh\n"));
    CHECK(!kn::isProgramFile(""));
}

TEST(update_dev_build_is_not_updatable) {
    CHECK(kn::isReleaseVersion("v0.1.0"));
    CHECK(!kn::isReleaseVersion("dev"));
    CHECK(!kn::isReleaseVersion("dev-3c84008"));
    CHECK(!kn::isReleaseVersion(""));
}

TEST(update_parse_release) {
    kn::Release r;
    std::string err;
    CHECK(kn::parseRelease(R"({"tag_name":"v0.2.0","assets":[
        {"name":"knihovnicek-pocketbook.zip","browser_download_url":"https://x/zip"},
        {"name":"knihovnicek.bin","browser_download_url":"https://x/app"}]})",
                           r, err));
    CHECK_EQ(r.version, std::string("v0.2.0"));
    CHECK_EQ(r.url, std::string("https://x/app"));
}

TEST(update_release_without_app_asset) {
    kn::Release r;
    std::string err;
    CHECK(kn::parseRelease(R"({"tag_name":"v0.1.0","assets":[{"name":"knihovnicek-pocketbook.zip"}]})", r, err));
    CHECK(r.url.empty());
}

TEST(update_parse_garbage) {
    kn::Release r;
    std::string err;
    CHECK(!kn::parseRelease("{}", r, err));
    CHECK(!kn::parseRelease("<html>", r, err));
}

TEST(update_due_once_a_day) {
    const long long day = 86400, now = 1796119200LL;
    CHECK(kn::updateDue(0, now));
    CHECK(!kn::updateDue(now - day + 60, now));
    CHECK(kn::updateDue(now - day, now));
    CHECK(kn::updateDue(now + 3600, now));  // clock went back
}

TEST(update_looks_like_app) {
    std::string elf = std::string("\x7f" "ELF", 4) + std::string(200000, 'x');
    CHECK(kn::looksLikeApp(elf.substr(0, 16), elf.size()));
    CHECK(!kn::looksLikeApp("<html>error", 300000));
    CHECK(!kn::looksLikeApp(elf.substr(0, 16), 1000));  // too small for the application
}

TEST(settings_update_fields) {
    kn::Settings s;
    CHECK(s.autoUpdate);  // on by default
    CHECK_EQ(s.updateChecked, 0LL);
    s.autoUpdate = false;
    s.updateChecked = 1796119200LL;
    kn::Settings t;
    t.parse(s.serialize());
    CHECK(!t.autoUpdate);
    CHECK_EQ(t.updateChecked, 1796119200LL);
}
