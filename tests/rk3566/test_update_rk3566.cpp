// src/core/update.cpp built for the readers with RK3566 (KN_RK3566): their program has its own file in the
// package and in the reader.
#include <fstream>
#include <sstream>

#include "../test.h"
#include "update.h"

namespace {
std::string package(const std::string& name) {
    std::ifstream in("tests/fixtures/update/" + name, std::ios::binary);
    std::stringstream s;
    s << in.rdbuf();
    return s.str();
}
}  // namespace

TEST(rk3566_has_its_own_files) {
    const std::string dir = "/mnt/ext1/applications/knihovnicek/";
    CHECK_EQ(std::string(kn::PROGRAM_PATH), dir + "knihovnicek-rk3566");
    CHECK_EQ(std::string(kn::BACKUP_PATH), dir + "knihovnicek-rk3566.old");
}

TEST(rk3566_has_the_same_package) {
    kn::Release r;
    std::string err;
    CHECK(kn::parseRelease(R"({"tag_name":"v0.9.0","assets":[
        {"name":"knihovnicek-pocketbook.zip","browser_download_url":"https://x/zip"},
        {"name":"knihovnicek-pocketbook.zip.minisig","browser_download_url":"https://x/sig"}]})", r, err));
    CHECK_EQ(r.url, std::string("https://x/zip"));
    CHECK_EQ(r.signatureUrl, std::string("https://x/sig"));
    CHECK_EQ(kn::updateComment("v0.9.0"), std::string("knihovnicek-pocketbook.zip v0.9.0"));
}

TEST(rk3566_takes_its_program_of_the_package) {
    std::string program, expected;
    for (int i = 0; i < 50; ++i) expected += "rk3566 ";
    CHECK(kn::programFromPackage(package("package.zip"), program));
    CHECK_EQ(program, expected);
}

TEST(rk3566_does_not_take_the_program_for_allwinner) {
    std::string program;
    CHECK(!kn::programFromPackage(package("allwinner-only.zip"), program));
    CHECK(program.empty());
}
