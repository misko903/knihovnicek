// Knihovny.cz; the records are from a real answer of its API (2026-12-20).
#include "fake_http.h"
#include "katalog_client.h"
#include "portal.h"
#include "settings.h"
#include "test.h"

namespace {

const std::string URL = "https://www.knihovny.cz";

const char* const FOUND = R"({"resultCount":250,"records":[
{"id":"palmknihy.422190","title":"Zaklínač : román o Geraltovi. Rozcestí krkavců","primaryAuthors":["Andrzej Sapkowski, 1948-"],"publishers":["Leonardo,"],"publicationDates":["2025"]},
{"id":"palmknihy.349546","title":"Zaklínač III Krv elfov","primaryAuthors":["Sapkowski, Andrzej"],"publishers":[" Lindeni"],"publicationDates":["2020"]},
{"id":"palmknihy.1","title":"Bez údajov","primaryAuthors":[],"publishers":[],"publicationDates":[]},
{"id":"nkp.NKC01-003436923","title":"Tlačená kniha"}],"status":"OK"})";

kn::CatalogUrl portal() {
    kn::CatalogUrl u;
    CHECK(kn::parseCatalogUrl("knihovny.cz", u));
    return u;
}

}  // namespace

TEST(portal_address) {
    CHECK_EQ(portal().text(), URL);
    CHECK(kn::isPortal(portal()));
    CHECK_EQ(kn::catalogName(URL), std::string("Knihovny.cz"));
    CHECK(kn::catalogCzech(URL) && !kn::catalogWebOnly(URL));
    kn::CatalogUrl other;
    CHECK(kn::parseCatalogUrl("https://most.tritius.cz", other));
    CHECK(!kn::isPortal(other));
    CHECK_EQ(kn::portalRecordUrl(portal(), 422190), URL + "/Record/palmknihy.422190");
    kn::Settings s;
    s.setCatalog(URL);
    CHECK(s.searchOnly() && s.portal());
    s.setCatalog("https://katalog.kjm.cz/arl-kjm");
    CHECK(s.searchOnly() && !s.portal());
    s.setCatalog("https://most.tritius.cz");
    CHECK(!s.searchOnly());
    std::string url = kn::portalSearchUrl(portal(), "meč osudu", 2);
    CHECK_EQ(url.find(URL + "/api/v1/search?type=AllFields&lookfor=me%C4%8D%20osudu&limit=100&page=2&"), size_t(0));
    // only words are looked for
    CHECK(kn::portalSearchUrl(portal(), "\"meč (osudu", 1).find("&lookfor=me%C4%8D%20%20osudu&") != std::string::npos);
    CHECK(url.find("PALMKNIHY") != std::string::npos);
}

TEST(portal_results) {
    kn::SearchPage p = kn::parsePortalSearch(FOUND);
    CHECK_EQ(p.total, 250);
    CHECK_EQ(p.works.size(), size_t(3));
    if (p.works.size() != 3) return;
    CHECK(p.works[0].palmId == 422190 && p.works[0].workId == 422190 && p.works[0].ebook);
    CHECK_EQ(p.works[0].title, std::string("Zaklínač : román o Geraltovi. Rozcestí krkavců"));
    CHECK(p.works[0].authors.size() == 1 && p.works[0].authors[0] == "Andrzej Sapkowski");
    CHECK_EQ(p.works[0].publishInfo, std::string("Leonardo, 2025"));
    CHECK(p.works[1].authors.size() == 1 && p.works[1].authors[0] == "Sapkowski, Andrzej");
    CHECK_EQ(p.works[1].publishInfo, std::string("Lindeni, 2020"));
    CHECK(p.works[2].authors.empty() && p.works[2].publishInfo.empty());
    p = kn::parsePortalSearch("{\"resultCount\":0,\"status\":\"OK\"}");
    CHECK(p.total == 0 && p.works.empty());
    CHECK_EQ(kn::parsePortalSearch("{\"status\":\"ERROR\"}").total, -1);
    CHECK_EQ(kn::parsePortalSearch("<html></html>").total, -1);
}

TEST(client_portal_searches_and_never_sends_the_password) {
    auto& n = kt::resetNet();
    kn::KatalogClient k(portal(), "me@x.cz", "tajne", nullptr);
    kn::SearchResult r;
    std::string err;
    n.page(FOUND);
    CHECK(k.search("zaklínač", 2, r, err));
    CHECK(r.page == 2 && r.pages == 3 && r.total == 250 && r.works.size() == 3);
    CHECK_EQ(n.calls.size(), size_t(1));
    n.page("<html></html>");
    CHECK(!k.search("x", 1, r, err));
    CHECK_EQ(err, std::string("Katalog: unexpected answer"));
    n.status(418);  // the robot check
    CHECK(!k.search("x", 1, r, err));
    CHECK_EQ(err, std::string("Katalog: HTTP 418"));
    const size_t calls = n.calls.size();
    bool posted = false;
    kn::LoanQuota q;
    CHECK(!k.borrow(422190, posted, err) && !posted);
    CHECK(!k.loanQuota(-1, q, err));
    CHECK_EQ(n.calls.size(), calls);
}
