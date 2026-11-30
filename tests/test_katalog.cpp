#include <fstream>
#include <sstream>

#include "katalog.h"
#include "test.h"

namespace {
// Saved catalogue pages (tests run from the repository root).
std::string fixture(const char* name) {
    std::ifstream in(std::string("tests/fixtures/") + name, std::ios::binary);
    if (!in) {
        std::cerr << "missing fixture " << name << "\n";
        ++kt::failures();
        return std::string();
    }
    std::ostringstream os;
    os << in.rdbuf();
    return os.str();
}
}  // namespace

TEST(parse_catalog_url_variants) {
    kn::CatalogUrl u;
    CHECK(kn::parseCatalogUrl("https://katalog.tsk.sk/library/vkmr", u));
    CHECK_EQ(u.host, std::string("https://katalog.tsk.sk"));
    CHECK_EQ(u.path, std::string("/library/vkmr"));
    CHECK_EQ(u.code, std::string("vkmr"));
    CHECK(kn::parseCatalogUrl("  katalog.tsk.sk/library/vkmr/search?q=x  ", u));
    CHECK_EQ(u.text(), std::string("https://katalog.tsk.sk/library/vkmr"));
    CHECK(kn::parseCatalogUrl("http://Tritius.KnihovnaTrinec.cz/", u));
    CHECK_EQ(u.text(), std::string("https://tritius.knihovnatrinec.cz"));
    CHECK_EQ(u.code, std::string(""));
    CHECK(kn::parseCatalogUrl("https://tritius.knihovnatrinec.cz/search?q=a", u));
    CHECK_EQ(u.path, std::string(""));
    CHECK(kn::parseCatalogUrl("https://tritius.knihovnatrinec.cz/library/hradek/", u));
    CHECK_EQ(u.code, std::string("hradek"));
    CHECK(kn::parseCatalogUrl("https://tritius.knihovnatrinec.cz/library/Obk_bocanovice", u));
    CHECK_EQ(u.code, std::string("Obk_bocanovice"));
}

TEST(parse_catalog_url_invalid) {
    kn::CatalogUrl u;
    CHECK(!kn::parseCatalogUrl("", u));
    CHECK(!kn::parseCatalogUrl("knihy", u));
    CHECK(!kn::parseCatalogUrl("ftp://a.sk", u));
    CHECK(!kn::parseCatalogUrl("https://a.sk/library/", u));
    CHECK(!kn::parseCatalogUrl("https://a.sk:8080/", u));
}

TEST(ebook_area) {
    kn::CatalogUrl u;
    kn::parseCatalogUrl("katalog.tsk.sk/library/vkmr", u);
    CHECK_EQ(kn::ebookArea(u), 701);
    kn::parseCatalogUrl("katalog.tsk.sk/library/gmab", u);
    CHECK_EQ(kn::ebookArea(u), -1);
    kn::parseCatalogUrl("tritius.knihovnatrinec.cz", u);
    CHECK_EQ(kn::ebookArea(u), -1);
}

TEST(search_url) {
    kn::CatalogUrl u;
    kn::parseCatalogUrl("https://tritius.knihovnatrinec.cz", u);
    CHECK_EQ(kn::searchUrl(u, "Mornštajnová a&b", 2),
             std::string("https://tritius.knihovnatrinec.cz/search?field=0&q=Morn%C5%A1tajnov%C3%A1%20a%26b"
                         "&area=-1&allsrc=on&pageSize=100&page=2"));
    kn::parseCatalogUrl("https://katalog.tsk.sk/library/vkmr", u);
    CHECK_EQ(kn::searchUrl(u, "x", 1),
             std::string("https://katalog.tsk.sk/library/vkmr/search?field=0&q=x&area=701&allsrc=on&pageSize=100&page=1"));
}

TEST(form_encode) {
    CHECK_EQ(kn::formEncode({{"username", "a b@c.sk"}, {"password", "p&=%"}}),
             std::string("username=a+b%40c.sk&password=p%26%3D%25"));
}

TEST(find_csrf) {
    CHECK(!kn::findCsrf(fixture("katalog-tsk-home.html")).empty());
    CHECK(!kn::findCsrf(fixture("katalog-trinec-home.html")).empty());
    CHECK_EQ(kn::findCsrf("<meta name=\"_csrf\" content=\"abc\" />"), std::string("abc"));
    CHECK_EQ(kn::findCsrf("<input value=\"v1\" type=\"hidden\" name=\"_csrf\" />"), std::string("v1"));
    CHECK_EQ(kn::findCsrf("<input type=\"hidden\" name=\"_csrf\" value=\"\" />"), std::string(""));
}

TEST(bot_check_and_strip) {
    CHECK(kn::isBotCheck("https://h/i-am-not-a-robot?returnUrl=x"));
    CHECK(kn::isBotCheck("/library/vkmr/i-am-a-robot"));
    CHECK(!kn::isBotCheck("https://h/library/vkmr/"));
    CHECK_EQ(kn::stripQuery("https://h/x?search=1&page=2"), std::string("https://h/x"));
    CHECK_EQ(kn::stripQuery("https://h/x"), std::string("https://h/x"));
}

TEST(classify_login) {
    CHECK(kn::classifyLogin(302, "https://h/library/vkmr/") == kn::CatResult::Ok);
    CHECK(kn::classifyLogin(302, "https://h/login?error") == kn::CatResult::BadLogin);
    CHECK(kn::classifyLogin(302, "https://h/?error=bad") == kn::CatResult::BadLogin);
    CHECK(kn::classifyLogin(302, "https://h/i-am-not-a-robot") == kn::CatResult::BotCheck);
    CHECK(kn::classifyLogin(200, "") == kn::CatResult::Unexpected);
}

TEST(classify_borrow) {
    CHECK(kn::classifyBorrow(302, "https://h/library/vkmr/eborrow-success?x") == kn::CatResult::Ok);
    CHECK(kn::classifyBorrow(302, "https://h/library/vkmr/login") == kn::CatResult::NeedLogin);
    CHECK(kn::classifyBorrow(302, "https://h/i-am-a-robot") == kn::CatResult::BotCheck);
    CHECK(kn::classifyBorrow(302, "https://h/library/vkmr/eborrow/1?error") == kn::CatResult::Unexpected);
    CHECK(kn::classifyBorrow(200, "") == kn::CatResult::Unexpected);
}
