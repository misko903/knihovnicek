// src/core/update.cpp built for the readers with RK3566 (KN_RK3566): their program has its own file in the
// release and in the reader.
#include "../test.h"
#include "update.h"

TEST(rk3566_has_its_own_files) {
    const std::string dir = "/mnt/ext1/applications/knihovnicek/";
    CHECK_EQ(std::string(kn::PROGRAM_PATH), dir + "knihovnicek-rk3566");
    CHECK_EQ(std::string(kn::BACKUP_PATH), dir + "knihovnicek-rk3566.old");
    CHECK_EQ(kn::updateComment("v0.8.0"), std::string("knihovnicek-rk3566.bin v0.8.0"));
}

TEST(rk3566_takes_its_program_of_the_release) {
    kn::Release r;
    std::string err;
    CHECK(kn::parseRelease(R"({"tag_name":"v0.8.0","assets":[
        {"name":"knihovnicek-rk3566.bin","browser_download_url":"https://x/rk"},
        {"name":"knihovnicek-rk3566.bin.minisig","browser_download_url":"https://x/rksig"},
        {"name":"knihovnicek.bin","browser_download_url":"https://x/app"},
        {"name":"knihovnicek.bin.minisig","browser_download_url":"https://x/sig"}]})", r, err));
    CHECK_EQ(r.url, std::string("https://x/rk"));
    CHECK_EQ(r.signatureUrl, std::string("https://x/rksig"));
}

TEST(rk3566_does_not_take_the_program_for_allwinner) {
    kn::Release r;
    std::string err;
    CHECK(kn::parseRelease(R"({"tag_name":"v0.7.0","assets":[
        {"name":"knihovnicek.bin","browser_download_url":"https://x/app"},
        {"name":"knihovnicek.bin.minisig","browser_download_url":"https://x/sig"}]})", r, err));
    CHECK(r.url.empty());
    CHECK(r.signatureUrl.empty());
}
