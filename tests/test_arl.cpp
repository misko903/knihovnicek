// ARL catalogues; the pages are cut down from real answers (2026-12-19).
#include <fstream>
#include <sstream>

#include "arl.h"
#include "fake_http.h"
#include "katalog_client.h"
#include "test.h"

namespace {

const char* const RUZ = "https://www.library.sk/arl-ruz";
const char* const MAL = "https://arl4.library.sk/arl-mal";

std::string page(const char* name) {
    std::ifstream in(std::string("tests/fixtures/") + name, std::ios::binary);
    CHECK(static_cast<bool>(in));
    std::stringstream s;
    s << in.rdbuf();
    return s.str();
}

kn::CatalogUrl at(const char* url) {
    kn::CatalogUrl u;
    CHECK(kn::parseCatalogUrl(url, u));
    return u;
}

// A page of results: the records have an e-book or only an audiobook.
std::string list(int total, int id, bool audio, bool links = true) {
    std::string s = "Nájdených záznamov: " + std::to_string(total) + " &nbsp;";
    if (links) s += "<a href=\"" + std::string(RUZ) + "/sk/vysledky/?pg=2&amp;iset=7\">2</a>";
    return s + "<li data-idx=\"ruz_un_cat*00" + std::to_string(id) + "\"><h2><span>1.</span>Kniha</a></h2>" +
           "<li class=\"ebook nav-item\"><a href=\"x" + (audio ? "&amp;type=eaudio" : "") + "\"></a></li>";
}

}  // namespace

TEST(arl_addresses) {
    CHECK(kn::isArl(std::string(RUZ)));
    CHECK(kn::isArl(std::string(MAL)));
    CHECK(!kn::isArl(std::string("https://most.tritius.cz")));
    CHECK(!kn::isArl(std::string("https://zsk.tritius.sk/library/cadca")));
    CHECK(!kn::isArl(std::string()));
    CHECK_EQ(kn::arlSearchUrl(at(MAL), "meč osudu"),
             std::string(MAL) + "/sk/vysledky/?op=result&src=mal_un_cat&field=G&term=me%C4%8D%20osudu&pagesize=100"
                                "&limv_AVAIL=g");
    CHECK(kn::arlSearchUrl(at(RUZ), "x").find("&zf=TF_UN_CAT_FULL_RUZ") != std::string::npos);
    // only words are looked for
    CHECK(kn::arlSearchUrl(at(MAL), "\"Kde je?\"").find("&term=Kde%20je&") != std::string::npos);
    CHECK(kn::arlSearchUrl(at(MAL), "Jo-Jo O'Neil").find("&term=Jo-Jo%20O%27Neil&") != std::string::npos);
    CHECK_EQ(kn::arlPageUrl(at(RUZ), "7", 3), std::string(RUZ) + "/sk/vysledky/?pg=3&iset=7");
}

TEST(arl_search_ruzinov) {
    std::string html = page("katalog-arl-ruzinov.html");
    CHECK_EQ(kn::parseArlSet(html), std::string("1"));
    kn::SearchPage p = kn::parseArlSearch(html);
    CHECK_EQ(p.total, 181);
    CHECK_EQ(p.works.size(), size_t(2));
    if (p.works.size() != 2) return;
    const kn::Work& w = p.works[0];
    CHECK_EQ(w.workId, 52248LL);
    CHECK_EQ(w.palmId, 408153LL);
    CHECK_EQ(w.title, std::string("Pat a Mat: a je to"));
    CHECK_EQ(w.authors.size(), size_t(1));
    CHECK(!w.authors.empty() && w.authors[0] == "Beneš Marek");
    CHECK_EQ(w.publishInfo, std::string("Praha: Egmont, 2024. - 72 s., 23 cm"));
    CHECK_EQ(w.workType, std::string("e-kniha"));
    CHECK(w.ebook && !w.audiobook);
    const kn::Work& a = p.works[1];
    CHECK(a.audiobook && !a.ebook);
    CHECK_EQ(a.palmId, 0LL);
    CHECK(a.authors.size() >= 3 && a.authors[0] == "Borovský Karel Havlíček" && a.authors[2] == "Mácha Karel Hynek");
}

TEST(arl_search_malacky) {
    kn::SearchPage p = kn::parseArlSearch(page("katalog-arl-malacky.html"));
    CHECK_EQ(p.total, 25);
    CHECK_EQ(p.works.size(), size_t(3));
    if (p.works.size() != 3) return;
    CHECK(p.works[0].authors.size() == 2 && p.works[0].authors[1] == "Sapkowski Andrzej");  // not the translator
    CHECK_EQ(p.works[1].title, std::string("Husitská trilógia. III"));
    CHECK(p.works[1].authors.size() == 1 && p.works[1].authors[0] == "Sapkowski Andrzej");  // without 1948-
    CHECK_EQ(p.works[2].workId, 33501LL);
    CHECK_EQ(p.works[2].palmId, 349546LL);
    CHECK_EQ(p.works[2].title, std::string("Zaklínač III Krv elfov"));
    CHECK_EQ(p.works[2].publishInfo, std::string("Lindeni, 2020"));
    for (const auto& w : p.works) CHECK(w.ebook && !w.audiobook);
}

TEST(arl_search_czech) {
    const char* const KJM = "https://katalog.kjm.cz/arl-kjm";
    CHECK_EQ(kn::arlSearchUrl(at(KJM), "x"), std::string(KJM) + "/cs/vysledky/?op=result&src=kjm_us_cat&field=G&term=x"
                                                                "&pagesize=100&limv_AVAIL=g&zf=TF_KUF_KJM");
    CHECK_EQ(kn::arlPageUrl(at(KJM), "1", 2), std::string(KJM) + "/cs/vysledky/?pg=2&iset=1");

    std::string html = page("katalog-arl-brno.html");
    CHECK_EQ(kn::parseArlSet(html), std::string("1"));
    kn::SearchPage p = kn::parseArlSearch(html);
    CHECK_EQ(p.total, 8540);
    CHECK_EQ(p.works.size(), size_t(2));
    if (p.works.size() != 2) return;
    CHECK_EQ(p.works[0].workId, 97527LL);
    CHECK_EQ(p.works[0].title, std::string("... za kamna vlezem: aneb,hrst pranostik, povídání o tradicích a osvědčené "
                                           "babiččiny recepty"));
    CHECK(p.works[0].authors.size() == 1 && p.works[0].authors[0] == "Skopová, Kamila");
    CHECK_EQ(p.works[0].publishInfo, std::string("Praha: Grada Publishing, 2024"));
    CHECK(p.works[0].ebook && !p.works[0].audiobook);
    CHECK(p.works[1].audiobook && !p.works[1].ebook);

    p = kn::parseArlSearch(page("katalog-arl-liberec.html"));
    CHECK_EQ(p.total, 7398);
    CHECK_EQ(p.works.size(), size_t(1));
    if (p.works.size() != 1) return;
    CHECK_EQ(p.works[0].title, std::string("1938 jiná historie"));
    CHECK(p.works[0].ebook && p.works[0].authors.size() == 1 && p.works[0].authors[0] == "Junek, Václav");
    CHECK_EQ(p.works[0].publishInfo, std::string("Praha 8 - Karlín: Olympia, 2026"));

    p = kn::parseArlSearch("Nalezeno záznamů: 1 <li data-idx=\"li_us_cat*1358943\"><table><tr><th scope=\"row\">Osobní jméno"
                           "</th><td><mark>Sapkowski</mark>, Andrzej\n</td></tr></table>");
    CHECK(p.works.size() == 1 && p.works[0].authors.size() == 1 && p.works[0].authors[0] == "Sapkowski, Andrzej");

    html = page("katalog-arl-kladno.html");
    CHECK_EQ(kn::parseArlSet(html), std::string("1"));
    p = kn::parseArlSearch(html);
    CHECK_EQ(p.total, 10585);
    CHECK_EQ(p.works.size(), size_t(2));
    if (p.works.size() != 2) return;
    CHECK_EQ(p.works[0].title, std::string("Knihovna vypůjčených srdcí"));
    CHECK(p.works[0].authors.size() == 1 && p.works[0].authors[0] == "Gilmore, Lucy");  // not the translator
    CHECK_EQ(p.works[0].publishInfo, std::string("Praha: Dobrovský s.r.o., 2026"));
    CHECK(p.works[0].ebook && p.works[1].audiobook && !p.works[1].ebook);
}

TEST(arl_search_shared_catalogues) {
    kn::SearchPage p = kn::parseArlSearch(page("katalog-arl-oldrichov.html"));
    CHECK_EQ(p.total, 7452);
    CHECK_EQ(p.works.size(), size_t(1));
    if (p.works.size() != 1) return;
    CHECK_EQ(p.works[0].title, std::string("1938 jiná historie"));
    CHECK(p.works[0].ebook && p.works[0].authors.size() == 1 && p.works[0].authors[0] == "Junek, Václav");

    p = kn::parseArlSearch(page("katalog-arl-slavkov.html"));
    CHECK_EQ(p.total, 4097);
    CHECK_EQ(p.works.size(), size_t(1));
    if (p.works.size() != 1) return;
    CHECK_EQ(p.works[0].workId, 333666LL);
    CHECK_EQ(p.works[0].title, std::string("Pekelné krásky. 1, Kráska na věčnosti"));
    CHECK(p.works[0].ebook && p.works[0].authors.size() == 1);
    CHECK_EQ(p.works[0].authors.empty() ? std::string() : p.works[0].authors[0], std::string("Lynn, Jaysea"));
    CHECK_EQ(p.works[0].publishInfo, std::string("Praha: Dobrovský s.r.o., 2026"));
}

TEST(arl_search_address_of_shared_catalogues) {
    CHECK(kn::arlSearchUrl(at("https://svijany.kniholib.cz/arl-lir"), "praha")
              .find("https://svijany.kniholib.cz/arl-lir/cs/vysledky/?op=result&src=lir_us_cat&") == 0);
    CHECK(kn::arlSearchUrl(at("https://www.library.sk/arl-vy-p3"), "praha")
              .find("https://www.library.sk/arl-vy-p3/cs/vysledky/?op=result&src=vy_us_cat-slavkov&") == 0);
}

TEST(arl_search_nothing_and_other_pages) {
    kn::SearchPage p = kn::parseArlSearch(page("katalog-arl-empty.html"));
    CHECK_EQ(p.total, 0);
    CHECK(p.works.empty());
    CHECK_EQ(kn::parseArlSearch("<html>CQL chyba: Neznámy index</html>").total, -1);
    CHECK_EQ(kn::parseArlSearch(list(1, 5, false)).works[0].title, std::string("Kniha"));  // a record without a table
    CHECK_EQ(kn::parseArlSet("<html></html>"), std::string());
}

TEST(client_arl_search) {
    auto& n = kt::resetNet();
    kn::KatalogClient k(at(RUZ), "me@x.sk", "x", nullptr);
    kn::SearchResult r;
    std::string err;
    n.page(list(250, 1, false));
    CHECK(k.search("kniha", 1, r, err));
    CHECK_EQ(r.pages, 3);
    CHECK(r.page == 1 && r.works.size() == 1 && n.calls.size() == 1);
    // another page: the search again (its set may be gone), then the page
    n.page(list(250, 1, false));
    n.page(list(250, 3, false));
    CHECK(k.search("kniha", 3, r, err));
    CHECK(r.page == 3 && r.works.size() == 1 && r.works[0].workId == 3);
    CHECK_EQ(n.calls.back().url, std::string(RUZ) + "/sk/vysledky/?pg=3&iset=7");
    CHECK_EQ(n.calls.size(), size_t(3));
    // a page of audiobooks is passed over
    n.page(list(250, 1, true));
    n.page(list(250, 2, false));
    CHECK(k.search("kniha", 1, r, err));
    CHECK(r.page == 2 && r.first == 1 && r.last == 2 && r.works.size() == 1);
    // nothing but audiobooks on one page
    n.page(list(1, 1, true, false));
    CHECK(k.search("kniha", 1, r, err));
    CHECK(r.works.empty() && r.pages == 1);
    n.page("<html>CQL chyba</html>");
    CHECK(!k.search("kniha", 1, r, err));
    CHECK_EQ(err, std::string("Katalog: unexpected answer"));
    n.status(503);
    CHECK(!k.search("kniha", 1, r, err));
    CHECK_EQ(err, std::string("Katalog: HTTP 503"));
}

TEST(client_arl_never_sends_the_password) {
    auto& n = kt::resetNet();
    kn::KatalogClient k(at(RUZ), "me@x.sk", "tajne", nullptr);
    kn::LoanQuota q;
    std::string err;
    bool posted = false;
    CHECK(!k.borrow(5, posted, err));
    CHECK(!posted);
    CHECK_EQ(err, std::string("cat_borrow"));
    CHECK(!k.loanQuota(-1, q, err));
    CHECK(n.calls.empty());
}

// The addresses made by the app are those the catalogues themselves link to.
TEST(arl_loan_address_is_the_link_of_the_catalogue) {
    const char* const pages[][2] = {{RUZ, "katalog-arl-ruzinov.html"},
                                    {MAL, "katalog-arl-malacky.html"},
                                    {"https://katalog.kjm.cz/arl-kjm", "katalog-arl-brno.html"},
                                    {"https://ipac.kvkli.cz/arl-li", "katalog-arl-liberec.html"},
                                    {"https://ipac.svkkl.cz/arl-kl", "katalog-arl-kladno.html"},
                                    {"https://oldrichov.kniholib.cz/arl-lir", "katalog-arl-oldrichov.html"},
                                    {"https://www.library.sk/arl-vy-p3", "katalog-arl-slavkov.html"}};
    for (const auto& p : pages) {
        const std::string html = page(p[1]);
        int ebooks = 0;
        for (const kn::Work& w : kn::parseArlSearch(html).works) {
            if (!w.ebook) continue;
            ++ebooks;
            CHECK(html.find("href=\"" + kn::arlLoanUrl(at(p[0]), w.workId) + "&amp;") != std::string::npos);
        }
        CHECK(ebooks > 0);
    }
    CHECK_EQ(kn::arlLoanUrl(at(RUZ), 52248), std::string("https://www.library.sk/arl-ruz/sk/ebook/?idx=ruz_un_cat*0052248"));
    CHECK_EQ(kn::arlLoanUrl(at("https://www.library.sk/arl-xyz"), 5), std::string("https://www.library.sk/arl-xyz"));
    CHECK_EQ(kn::arlLoanUrl(at(RUZ), 0), std::string(RUZ));
}
