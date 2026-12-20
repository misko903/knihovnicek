#include <fstream>
#include <sstream>

#include "fake_http.h"
#include "http.h"
#include "libraries_client.h"
#include "signature.h"
#include "test.h"
#include "update.h"
#include "util.h"

namespace {

// Signed by a throw-away key (key.pub); serial-mismatch.minisig is a valid signature "kniznice.json 7" of a list
// whose serial is 6.
std::string fixture(const std::string& name) {
    std::ifstream in("tests/fixtures/libraries/" + name, std::ios::binary);
    std::ostringstream os;
    os << in.rdbuf();
    return os.str();
}

std::string json() { return fixture("kniznice.json"); }
std::string sig() { return fixture("kniznice.json.minisig"); }
std::vector<std::string> keys() { return {kn::trim(fixture("key.pub"))}; }

std::string replaced(std::string s, const std::string& from, const std::string& to) {
    return s.replace(s.find(from), from.size(), to);
}

kn::LibrariesCheck fetch(long long current, kn::LibrariesDownload& d, std::string& err) {
    kn::Http http;
    return kn::fetchLibraries(http, current, keys(), d, err);
}

}  // namespace

TEST(signed_serial) {
    CHECK_EQ(kn::signedSerial(sig()), 7LL);
    CHECK_EQ(kn::signedSerial(replaced(sig(), "json 7\n", "json 7\r\n")), 7LL);
    CHECK_EQ(kn::signedSerial(""), -1LL);
    CHECK_EQ(kn::signedSerial("<html>404"), -1LL);
    for (const char* comment : {"knihovnicek.bin v1.0", "kniznice.json x", "kniznice.json -1", "kniznice.json ",
                                "kniznice.json 7 ", "kniznice.json 99999999999999999999"})
        CHECK_EQ(kn::signedSerial(replaced(sig(), "kniznice.json 7", comment)), -1LL);
}

TEST(open_libraries) {
    kn::LibraryList l;
    CHECK(kn::openLibraries(json(), sig(), keys(), 6, l));
    CHECK_EQ(l.serial, 7LL);
    CHECK_EQ(l.catalogs.size(), size_t(1));
    CHECK(!kn::openLibraries(json(), sig(), keys(), 7, l));  // not newer
    CHECK(!kn::openLibraries(replaced(json(), "a.example", "b.example"), sig(), keys(), 6, l));
    CHECK(!kn::openLibraries(json(), replaced(sig(), "json 7", "json 8"), keys(), 6, l));
    CHECK(!kn::openLibraries(json(), sig(), kn::updateKeys(), 6, l));
    CHECK(!kn::openLibraries(json(), sig(), {}, 6, l));
    const std::string six = replaced(json(), "\"serial\": 7", "\"serial\": 6");
    CHECK(kn::verifyMinisign(six, fixture("serial-mismatch.minisig"), keys(), "kniznice.json 7"));
    CHECK(!kn::openLibraries(six, fixture("serial-mismatch.minisig"), keys(), 5, l));
}

TEST(fetch_libraries_current) {  // only the small signature is asked for
    for (long long current : {7LL, 8LL}) {
        auto& n = kt::resetNet();
        n.page(sig());
        kn::LibrariesDownload d;
        std::string err;
        CHECK(fetch(current, d, err) == kn::LibrariesCheck::Current);
        CHECK_EQ(n.calls.size(), size_t(1));
        CHECK_EQ(n.calls[0].url, std::string(kn::LIBRARIES_URL) + ".minisig");
    }
}

TEST(fetch_libraries_updated) {
    auto& n = kt::resetNet();
    n.page(sig());
    n.page(json());
    kn::LibrariesDownload d;
    std::string err;
    CHECK(fetch(6, d, err) == kn::LibrariesCheck::Updated);
    CHECK_EQ(n.calls.size(), size_t(2));
    CHECK_EQ(n.calls[1].url, std::string(kn::LIBRARIES_URL));
    CHECK_EQ(d.list.serial, 7LL);
    CHECK(d.json == json() && d.minisig == sig());
}

TEST(fetch_libraries_failed) {
    struct Case {
        const char* name;
        void (*answers)(kt::FakeNet&);
    };
    const Case cases[] = {
        {"no signature", [](kt::FakeNet& n) { n.status(404); }},
        {"offline", [](kt::FakeNet& n) { n.fail("offline"); }},
        {"not a signature", [](kt::FakeNet& n) { n.page("<html>"); }},
        {"no list", [](kt::FakeNet& n) { n.page(sig()); n.status(404); }},
        {"list lost", [](kt::FakeNet& n) { n.page(sig()); n.fail("offline"); }},
        // GitHub's cache still gives the former list
        {"old list", [](kt::FakeNet& n) { n.page(sig()); n.page(replaced(json(), "\"serial\": 7", "\"serial\": 6")); }},
        {"too long", [](kt::FakeNet& n) { n.page(sig()); n.page(json() + std::string(300000, ' ')); }},
    };
    for (const Case& c : cases) {
        c.answers(kt::resetNet());
        kn::LibrariesDownload d;
        std::string err;
        CHECK(fetch(6, d, err) == kn::LibrariesCheck::Failed);
        CHECK(!err.empty());
        CHECK(d.json.empty() && d.list.catalogs.empty());
    }
}
