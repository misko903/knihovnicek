#include "settings.h"
#include "test.h"
#include <cstdlib>
#include <fstream>
#include <sstream>

#include "update.h"

namespace {
std::string readFixture(const char* path) {
    std::ifstream in(path, std::ios::binary);
    std::stringstream s;
    s << in.rdbuf();
    return s.str();
}
}  // namespace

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
    CHECK(s.str().find("D=/mnt/ext1/applications/knihovnicek\n") != std::string::npos);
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
    CHECK(kn::parseRelease(R"({"tag_name":"v0.9.0","assets":[
        {"name":"knihovnicek.bin","browser_download_url":"https://x/app"},
        {"name":"knihovnicek.bin.minisig","browser_download_url":"https://x/appsig"},
        {"name":"knihovnicek-pocketbook.zip.minisig","browser_download_url":"https://x/sig"},
        {"name":"knihovnicek-pocketbook.zip","browser_download_url":"https://x/zip"}]})",
                           r, err));
    CHECK_EQ(r.version, std::string("v0.9.0"));
    CHECK_EQ(r.signatureUrl, std::string("https://x/sig"));
    CHECK_EQ(r.url, std::string("https://x/zip"));
    CHECK_EQ(kn::updateComment("v0.9.0"), std::string("knihovnicek-pocketbook.zip v0.9.0"));
}

TEST(update_program_of_the_package) {
    const std::string zip = readFixture("tests/fixtures/update/package.zip");
    std::string program, expected;
    for (int i = 0; i < 50; ++i) expected += "allwinner ";
    CHECK(kn::programFromPackage(zip, program));
    CHECK_EQ(program, expected);

    // damaged packages
    CHECK(!kn::programFromPackage("", program));
    CHECK(program.empty());
    CHECK(!kn::programFromPackage("<html>error</html>", program));
    CHECK(!kn::programFromPackage(zip.substr(0, zip.size() / 2), program));
    std::string bad = zip;
    bad[bad.find("applications/knihovnicek/knihovnicek") + 40] ^= 0x55;  // in the compressed program
    CHECK(!kn::programFromPackage(bad, program));
    CHECK(program.empty());
}

TEST(update_release_notes) {
    // the description of v0.5.0, shortened
    const std::string body =
        "## Čo je nové\r\n\r\n"
        "- **83 knižníc vo výbere:** 39 slovenských a 44 českých.\r\n"
        "- **Opravy:** znova požičaná kniha sa stiahne.\r\n"
        "- Formát `EPUB` aj vo výsledkoch\r\n"
        "\r\nAktualizujete v aplikácii cez **O aplikácii**.\r\n\r\n"
        "- nie je to prvý zoznam\r\n\r\n"
        "**Full Changelog**: https://github.com/misko903/knihovnicek/compare/v0.4.0...v0.5.0";
    auto notes = kn::releaseNotes(body);
    CHECK_EQ(notes.size(), size_t(3));
    CHECK_EQ(notes[0], std::string("83 knižníc vo výbere"));
    CHECK_EQ(notes[1], std::string("Opravy"));
    CHECK_EQ(notes[2], std::string("Formát EPUB aj vo výsledkoch"));

    // the notes GitHub generates are no list for the reader
    CHECK(kn::releaseNotes("## What's Changed in v0.6.0\n* Commit by @someone in https://x/pull/1\n").empty());
    CHECK(kn::releaseNotes("").empty());

    // a long item is cut after a word, a long list after RELEASE_NOTES_MAX items
    std::string list;
    for (int i = 0; i < 10; ++i) list += "* položka " + std::to_string(i) + "\n";
    list += "- " + std::string(30, 'a') + " " + std::string(30, 'b') + " " + std::string(40, 'c') + "\n";
    notes = kn::releaseNotes(list);
    CHECK_EQ(notes.size(), kn::RELEASE_NOTES_MAX + 1);
    CHECK_EQ(notes.back(), std::string("…"));
    notes = kn::releaseNotes("- " + std::string(30, 'a') + " " + std::string(30, 'b') + " " + std::string(40, 'c'));
    CHECK_EQ(notes.size(), size_t(1));
    CHECK_EQ(notes[0], std::string(30, 'a') + " " + std::string(30, 'b') + "…");

    kn::Release r;
    std::string err;
    CHECK(kn::parseRelease(R"({"tag_name":"v0.6.0","body":"- **Nov\u00e9:** x\r\n- **Opravy**"})", r, err));
    CHECK_EQ(r.notes.size(), size_t(2));
    CHECK_EQ(r.notes[1], std::string("Opravy"));
}

TEST(update_release_without_app_asset) {
    kn::Release r;
    std::string err;
    CHECK(kn::parseRelease(R"({"tag_name":"v0.1.0","assets":[{"name":"knihovnicek.bin","browser_download_url":"https://x/app"}]})", r, err));
    CHECK(r.url.empty());
    CHECK(r.signatureUrl.empty());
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

TEST(update_release_digest) {
    const std::string hex = "90db43660335be3ae45f532045b074356344fe9008bbde46ee79a808a7ca9fa2";
    auto sha = [](const std::string& digest) {
        kn::Release r;
        std::string err;
        CHECK(kn::parseRelease("{\"tag_name\":\"v1\",\"assets\":[{\"name\":\"knihovnicek-pocketbook.zip\","
                               "\"browser_download_url\":\"https://x/app\",\"digest\":" + digest + "}]}", r, err));
        CHECK_EQ(r.url, std::string("https://x/app"));
        return r.sha256;
    };
    CHECK_EQ(sha("\"sha256:" + hex + "\""), hex);
    CHECK_EQ(sha("\"sha256:9" + std::string(63, 'A') + "\""), "9" + std::string(63, 'a'));
    CHECK_EQ(sha("null"), std::string());
    CHECK_EQ(sha("\"sha512:" + hex + "\""), std::string());
    CHECK_EQ(sha("\"sha256:1234\""), std::string());
}

TEST(update_state_after_start) {
    using S = kn::UpdateState;
    CHECK(kn::updateState("", "", false, "v0.4.0") == S::None);
    CHECK(kn::updateState("v0.4.0", "", true, "v0.4.0") == S::Confirm);
    CHECK(kn::updateState("v0.4.0", "", true, "v0.3.0") == S::OldStillRuns);
    CHECK(kn::updateState("v0.4.0", "", false, "v0.3.0") == S::Leftover);
    CHECK(kn::updateState("", "v0.4.0", false, "v0.3.0") == S::RolledBack);
    CHECK(kn::updateState("", "v0.4.0", false, "v0.4.0") == S::None);  // a second tap while it was starting
}

TEST(settings_update_skip) {
    kn::Settings s, t;
    s.updateSkip = "v0.4.0";
    t.parse(s.serialize());
    CHECK_EQ(t.updateSkip, std::string("v0.4.0"));
}

#ifndef _WIN32
// Runs the real script with its folder replaced by a temporary one (tests/test_launcher.sh).
TEST(launcher_brings_the_backup_back) { CHECK_EQ(std::system("sh tests/test_launcher.sh"), 0); }
#endif
