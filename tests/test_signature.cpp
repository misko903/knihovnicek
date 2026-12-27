#include "signature.h"
#include "test.h"
#include "update.h"

namespace {

const std::string MAIN = "RWTGhp2KdyddavQUOmj9NiyOTua2dgroEhNe4hG6XtQuj+Wuw7hdSKmR";
const std::string BACKUP = "RWQZ0ZTTrnoFvTlrZonj5zEYgmEsOvu6ydigzlCxSDsktgJjSyHYtrsQ";
const std::string COMMENT = "knihovnicek.bin v0.5.0";

std::string minisig(const std::string& sig, const std::string& comment, const std::string& global) {
    return "untrusted comment: x\n" + sig + "\ntrusted comment: " + comment + "\n" + global + "\n";
}

// signatures of "program 1" by throw-away keys
const std::string MAIN_SIG =
    "RUTGhp2Kdyddap8vzpM6BmXFusoUcX9u/24CbuF4+2pEDSXKpQvv0fCEcHIc5c2Tf6k2zpwQ1RU6ACHTmiNZn5qzvBgTMxGR6AE=";
const std::string MAIN_GLOBAL =
    "c7QjzzHumrKxvjHdw/4sHMEX3Au0IhEiChABajvdA1uunIPpVpYU6cIx2f3baIzWyghiDO+PUsg/1cKFYr1QBw==";
const std::string BACKUP_SIG =
    "RUQZ0ZTTrnoFvVSCV5yWoOyQArMqTMAMHNBUxLC775Z6KhCmU6odj0IcpksV+ZptfWOYGZLJ2SF9TMHXriRtUvHpM9QmA2Yl+wc=";
const std::string BACKUP_GLOBAL =
    "2QgZhqFki3F0CF8k2P1LlYyXf1PV5MAUrVG3vplpEGRnxAr5H3YqcLAl95ffttLtFHxMoPzz/lZJgV8FWDmuAw==";
const std::string FOREIGN_SIG =
    "RURqc0+4gxaFTRagg1a8tdEsHNuRVljHnhF8ZE2uiwLvXpxX3ir6n4rRBu56oCceFOyLfWQA2+7pxiK86s9GoHj/q9d0UE0JrA4=";
const std::string FOREIGN_GLOBAL =
    "z0VvK6bNr7pC4KrxH5ovxazR5u5kxpssaab5SaiKeUmdmYc5QEbOy5nXSWrpaJhtWitM4OHcY4NIVKE8t67iCg==";

}  // namespace

TEST(signature_of_the_minisign_project) {
    CHECK(kn::verifyMinisign(
        "test",
        "untrusted comment: signature from minisign secret key\n"
        "RUQf6LRCGA9i559r3g7V1qNyJDApGip8MfqcadIgT9CuhV3EMhHoN1mGTkUidF/z7SrlQgXdy8ofjb7bNJJylDOocrCo8KLzZwo=\n"
        "trusted comment: timestamp:1633700835\tfile:test\tprehashed\n"
        "wLMDjy9FLAuxZ3q4NlEvkgtyhrr0gtTu6KC4KBJdITbbOeAi1zBIYo0v4iTgt8jJpIidRJnp94ABQkJAgAooBQ==\n",
        {"RWQf6LRCGA9i53mlYecO4IzT51TGPpvWucNSCh1CBM0QTaLn73Y7GFO3"},
        "timestamp:1633700835\tfile:test\tprehashed"));
}

TEST(signature_main_and_backup_key) {
    CHECK(kn::verifyMinisign("program 1", minisig(MAIN_SIG, COMMENT, MAIN_GLOBAL), {MAIN, BACKUP}, COMMENT));
    CHECK(kn::verifyMinisign("program 1", minisig(BACKUP_SIG, COMMENT, BACKUP_GLOBAL), {MAIN, BACKUP}, COMMENT));
    // Windows line ends
    CHECK(kn::verifyMinisign("program 1",
                             "untrusted comment: x\r\n" + MAIN_SIG + "\r\ntrusted comment: " + COMMENT + "\r\n" +
                                 MAIN_GLOBAL + "\r\n",
                             {MAIN}, COMMENT));
}

TEST(signature_refused) {
    const std::string good = minisig(MAIN_SIG, COMMENT, MAIN_GLOBAL);
    CHECK(!kn::verifyMinisign("program 2", good, {MAIN, BACKUP}, COMMENT));  // another program
    CHECK(!kn::verifyMinisign("program 1", minisig(FOREIGN_SIG, COMMENT, FOREIGN_GLOBAL), {MAIN, BACKUP}, COMMENT));
    CHECK(!kn::verifyMinisign("program 1", good, {BACKUP}, COMMENT));
    CHECK(!kn::verifyMinisign("program 1", good, {}, COMMENT));
    // the key id of a trusted key in front of a foreign signature: "RUTGhp2Kdydda" + the rest
    std::string forged = MAIN_SIG.substr(0, 14) + FOREIGN_SIG.substr(14);
    CHECK(!kn::verifyMinisign("program 1", minisig(forged, COMMENT, FOREIGN_GLOBAL), {MAIN}, COMMENT));
}

TEST(signature_old_version_offered_as_new) {
    const std::string newer = "knihovnicek.bin v0.9.0";
    CHECK(!kn::verifyMinisign("program 1", minisig(MAIN_SIG, COMMENT, MAIN_GLOBAL), {MAIN}, newer));
    CHECK(!kn::verifyMinisign("program 1", minisig(MAIN_SIG, newer, MAIN_GLOBAL), {MAIN}, newer));
}

TEST(signature_broken_file) {
    for (const std::string& text : {std::string(), std::string("<html>404"), std::string("\n\n\n\n"), MAIN_SIG,
                                    minisig("", COMMENT, MAIN_GLOBAL), minisig(MAIN_SIG, COMMENT, ""),
                                    minisig(MAIN_SIG.substr(0, 40), COMMENT, MAIN_GLOBAL),
                                    minisig("====", COMMENT, "====")})
        CHECK(!kn::verifyMinisign("program 1", text, {MAIN}, COMMENT));
}

TEST(update_signature_rules) {
    CHECK_EQ(kn::updateComment("v0.5.0"), std::string("knihovnicek-pocketbook.zip v0.5.0"));
    for (const std::string& k : kn::updateKeys()) CHECK_EQ(k.size(), static_cast<size_t>(56));
}
