#include <fstream>
#include <sstream>

#include "dawinci.h"
#include "fake_http.h"
#include "katalog_client.h"
#include "test.h"

namespace {

const char* const MKB = "https://opac.mestskakniznica.sk";
const char* const FOUND = "<script>window.location.assign(\"?fn=resultform&rankfield=true&prequelF=\");</script>";

// Saved pages of the catalogue, cut to a few records (tests run from the repository root).
std::string page(const char* name) {
    std::ifstream in(std::string("tests/fixtures/katalog-") + name, std::ios::binary);
    std::ostringstream os;
    os << in.rdbuf();
    CHECK(!os.str().empty());
    return os.str();
}

kn::CatalogUrl mkb() {
    kn::CatalogUrl u;
    CHECK(kn::parseCatalogUrl(MKB, u));
    return u;
}

kn::SearchPage books(int total, const std::vector<long long>& ids) {
    kn::SearchPage p;
    p.total = total;
    for (long long id : ids) {
        kn::Work w;
        w.workId = id;
        w.ebook = true;
        p.works.push_back(w);
    }
    return p;
}

// Answers of one found search: the form, the page size, the list.
void queueFound(kt::FakeNet& n, const std::string& list) {
    n.page(FOUND);
    n.page("");
    n.page(list);
}

}  // namespace

TEST(dawinci_address) {
    CHECK(kn::isDawinci(mkb()));
    kn::CatalogUrl u;
    CHECK(kn::parseCatalogUrl("opac.mestskakniznica.sk/?fn=searchform", u));
    CHECK(kn::isDawinci(u));
    CHECK(!kn::isDawinci(std::string("https://petrzalka.tritius.sk")));
    CHECK(!kn::isDawinci(std::string()));
    CHECK_EQ(kn::catalogName(MKB), std::string("Mestská knižnica v Bratislave"));
    CHECK(!kn::catalogWebOnly(MKB));
    CHECK(kn::isDawinci(std::string("https://kpoh.dawinci.sk")));
    CHECK(kn::isDawinci(std::string("https://opac.kbnm.sk")));
    CHECK(!kn::isDawinci(std::string("https://dawinci.sk")));
    CHECK(!kn::isDawinci(std::string("https://dawinci.sk.example.com")));
    int count = 0;
    for (const auto& c : kn::knownCatalogs()) count += kn::isDawinci(std::string(c.url));
    CHECK_EQ(count, 23);
}

// The other two layouts of a record.
TEST(dawinci_record_layouts) {
    const struct { const char* file; long long id; const char* author; const char* publisher; } layouts[] = {
        {"dawinci-presov.html", 982020, "Erich Maria Remarque", "Ikar CZ, 2023"},
        {"dawinci-trnava.html", 636563, "Maria Remarque Erich", "2023, Ikar CZ, čeština"}};
    for (const auto& l : layouts) {
        kn::SearchPage p = kn::parseDwSearch(page(l.file));
        CHECK_EQ(p.total, 3);
        CHECK_EQ(p.works.size(), size_t(2));  // the saved page is cut
        if (p.works.size() != 2) continue;
        CHECK_EQ(p.works[0].title, std::string("ASCONA. E. M. Remarque v emigraci"));
        const kn::Work& w = p.works[1];
        CHECK_EQ(w.workId, l.id);
        CHECK_EQ(w.title, std::string("Cesta zpátky"));
        CHECK_EQ(w.publishInfo, std::string(l.publisher));
        CHECK_EQ(w.authors.size(), size_t(1));
        if (!w.authors.empty()) CHECK_EQ(w.authors[0], std::string(l.author));
        CHECK(w.ebook && !w.audiobook);
    }
}

TEST(client_dawinci_one_field) {
    auto& n = kt::resetNet();
    queueFound(n, page("dawinci-presov.html"));
    kn::CatalogUrl u;
    CHECK(kn::parseCatalogUrl("https://kpoh.dawinci.sk", u));
    kn::KatalogClient k(u, "me@x.sk", "secret", nullptr);
    kn::SearchResult r;
    std::string err;
    CHECK(k.search("a&b", 1, r, err));
    CHECK_EQ(r.works.size(), size_t(2));
    CHECK_EQ(n.calls.size(), size_t(3));  // one search is enough
    if (n.calls.empty()) return;
    CHECK_EQ(n.calls[0].url, std::string("https://kpoh.dawinci.sk/?fn=searchform"));
    CHECK(n.calls[0].body.find("googleedit=a%26b+E-knihy&googlecombo=allwords") != std::string::npos);
}

TEST(dawinci_search_page) {
    kn::SearchPage p = kn::parseDwSearch(page("mkb-search.html"));
    CHECK_EQ(p.total, 11);
    CHECK_EQ(p.works.size(), size_t(3));
    if (p.works.size() != 3) return;
    const kn::Work& w = p.works[0];
    CHECK_EQ(w.workId, 301496LL);
    CHECK_EQ(w.title, std::string("Percy Jackson 5 – Vojna bohov"));
    CHECK_EQ(w.publishInfo, std::string("Fragment, 2021"));
    CHECK_EQ(w.authors.size(), size_t(1));
    if (!w.authors.empty()) CHECK_EQ(w.authors[0], std::string("Rick Riordan"));
    CHECK(!w.keywords.empty());
    CHECK(w.ebook);
    // also an audiobook, but the e-book can be borrowed
    CHECK_EQ(p.works[2].workId, 323811LL);
    CHECK(p.works[2].ebook && !p.works[2].audiobook);
}

TEST(dawinci_other_pages) {
    CHECK(kn::classifyDwSearch(FOUND) == kn::DwAnswer::Found);
    CHECK(kn::classifyDwSearch(page("mkb-empty.html")) == kn::DwAnswer::Nothing);
    CHECK(kn::classifyDwSearch("window.location.replace(\"?fn=error\");") == kn::DwAnswer::Unexpected);
    CHECK_EQ(kn::parseDwSearch(page("mkb-empty.html")).total, -1);
    CHECK_EQ(kn::parseDwPalmId(page("mkb-detail.html")), 366348LL);
    CHECK_EQ(kn::parseDwPalmId("<html></html>"), 0LL);
}

TEST(dawinci_merge) {
    kn::SearchResult r = kn::mergeDwPages({books(2, {1, 2}), books(2, {2, 3})}, "q", 1);
    CHECK_EQ(r.works.size(), size_t(3));
    CHECK_EQ(r.total, 3);
    CHECK_EQ(r.pages, 1);
    // the second page: the shorter list has none, whatever the catalogue answered
    r = kn::mergeDwPages({books(2, {1, 2}), books(149, {5})}, "q", 2);
    CHECK_EQ(r.works.size(), size_t(1));
    CHECK_EQ(r.pages, 2);
    CHECK_EQ(r.total, 151);
}

TEST(client_dawinci_search) {
    auto& n = kt::resetNet();
    queueFound(n, page("mkb-search.html"));
    n.page(page("mkb-empty.html"));  // no such title
    kn::KatalogClient k(mkb(), "me@x.sk", "secret", nullptr);
    kn::SearchResult r;
    std::string err;
    CHECK(k.search("láska a&b", 1, r, err));
    CHECK_EQ(r.works.size(), size_t(3));
    CHECK_EQ(n.calls.size(), size_t(4));
    CHECK(n.answers.empty());
    if (n.calls.size() != 4) return;
    CHECK_EQ(n.calls[0].url, std::string(MKB) + "/?fn=searchform");
    CHECK(n.calls[0].body.find("condCombo2=3&srchEdit2=l%C3%A1ska+a%26b&") != std::string::npos);
    CHECK(n.calls[1].body.find("clbc=100") != std::string::npos);
    CHECK_EQ(n.calls[2].method, std::string("GET"));
    CHECK_EQ(n.calls[2].url, std::string(MKB) + "/?fn=resultform");
    CHECK(n.calls[3].body.find("condCombo2=4&") != std::string::npos);
    for (const auto& c : n.calls) CHECK(c.body.find("secret") == std::string::npos);
}

TEST(client_dawinci_second_page) {
    auto& n = kt::resetNet();
    n.page(FOUND);
    n.page("");
    n.page("");
    n.page(page("mkb-search.html"));
    n.page(page("mkb-empty.html"));
    kn::KatalogClient k(mkb(), "", "", nullptr);
    kn::SearchResult r;
    std::string err;
    CHECK(k.search("x", 2, r, err));
    CHECK(n.calls.size() == 5 && n.calls[2].body.find("DWNavigator1_2") != std::string::npos);
    CHECK(r.works.empty());  // 11 records have no second page
}

TEST(client_dawinci_nothing_and_errors) {
    auto& n = kt::resetNet();
    n.page(page("mkb-empty.html"));
    n.page(page("mkb-empty.html"));
    kn::KatalogClient k(mkb(), "", "", nullptr);
    kn::SearchResult r;
    std::string err;
    CHECK(k.search("zzz", 1, r, err));
    CHECK(r.works.empty() && r.pages == 1);
    n.status(503);
    CHECK(!k.search("zzz", 1, r, err));
    CHECK_EQ(err, std::string("Katalog: HTTP 503"));
    n.page("window.location.replace(\"?fn=error\");");
    CHECK(!k.search("zzz", 1, r, err));
    CHECK(err.compare(0, 9, "Katalog: ") == 0);
    n.page(FOUND);
    n.page("");
    n.page("<html>changed</html>");
    CHECK(!k.search("zzz", 1, r, err));
    CHECK(err.compare(0, 9, "Katalog: ") == 0);
}

// The password must not go to a server whose login is not known to the app.
TEST(client_dawinci_never_logs_in) {
    auto& n = kt::resetNet();
    kn::KatalogClient k(mkb(), "me@x.sk", "secret", nullptr);
    bool posted = true;
    std::string err;
    kn::LoanQuota q;
    CHECK(!k.borrow(1, posted, err));
    CHECK(!posted);
    CHECK_EQ(err, std::string("cat_borrow"));
    CHECK(!k.loanQuota(-1, q, err));
    CHECK(n.calls.empty());
}
