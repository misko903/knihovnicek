#include <algorithm>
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
    CHECK(kn::parseCatalogUrl("www.library.sk/arl-ruz/sk/vysledky/?op=result", u));
    CHECK_EQ(u.text(), std::string("https://www.library.sk/arl-ruz"));
    CHECK(kn::parseCatalogUrl("https://a.sk/arl-/", u));
    CHECK_EQ(u.text(), std::string("https://a.sk"));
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
    CHECK(kn::isCaptcha("https://h/challenge?rd=%2Fsearch%3Fq%3Dx"));
    CHECK(kn::isCaptcha("/challenge"));
    CHECK(!kn::isCaptcha("https://h/search?q=/challenge"));
    CHECK(!kn::isCaptcha("https://h/i-am-not-a-robot?returnUrl=x"));
    CHECK_EQ(kn::stripQuery("https://h/x?search=1&page=2"), std::string("https://h/x"));
    CHECK_EQ(kn::stripQuery("https://h/x"), std::string("https://h/x"));
}

TEST(classify_login) {
    CHECK(kn::classifyLogin(302, "https://h/library/vkmr/") == kn::CatResult::Ok);
    CHECK(kn::classifyLogin(302, "https://h/login?error") == kn::CatResult::BadLogin);
    CHECK(kn::classifyLogin(302, "https://h/?error=bad") == kn::CatResult::BadLogin);
    CHECK(kn::classifyLogin(302, "https://h/i-am-not-a-robot") == kn::CatResult::BotCheck);
    CHECK(kn::classifyLogin(302, "/challenge?rd=%2Fprocess-login") == kn::CatResult::Captcha);
    CHECK(kn::classifyLogin(200, "") == kn::CatResult::Unexpected);
}

TEST(classify_borrow) {
    CHECK(kn::classifyBorrow(302, "https://h/library/vkmr/eborrow-success?x") == kn::CatResult::Ok);
    CHECK(kn::classifyBorrow(302, "https://h/library/vkmr/login") == kn::CatResult::NeedLogin);
    CHECK(kn::classifyBorrow(302, "https://h/i-am-a-robot") == kn::CatResult::BotCheck);
    CHECK(kn::classifyBorrow(302, "https://h/library/vkmr/eborrow/1?error") == kn::CatResult::Unexpected);
    CHECK(kn::classifyBorrow(302, "/challenge?rd=%2Flogin") == kn::CatResult::Captcha);
    CHECK(kn::classifyBorrow(200, "") == kn::CatResult::Unexpected);
}

TEST(html_text) {
    CHECK_EQ(kn::htmlText(" <b>Ka&amp;Ko</b>\n  &#269;&#x161;&nbsp;x &quot;y&quot; "),
             std::string("Ka&Ko \xC4\x8D\xC5\xA1 x \"y\""));
}

TEST(parse_search_tsk) {
    kn::SearchPage p = kn::parseSearch(fixture("katalog-tsk-search.html"));
    CHECK_EQ(p.total, 12);
    CHECK_EQ(p.works.size(), size_t(12));
    const kn::Work* w = nullptr;
    for (const auto& x : p.works)
        if (x.workId == 1477627) w = &x;
    CHECK(w != nullptr);
    if (w) {
        CHECK_EQ(w->title, std::string("Obsluhoval jsem anglick\xC3\xA9ho kr\xC3\xA1le"));
        CHECK_EQ(w->palmId, 386194LL);
        CHECK(w->ebook);
        CHECK(!w->audiobook);
    }
    for (const auto& x : p.works)
        if (x.workId == 1439831)
            CHECK_EQ(x.authors.empty() ? std::string() : x.authors[0], std::string("Frejtichov\xC3\xA1, Jarmila"));
}

TEST(parse_search_trinec) {
    kn::SearchPage p = kn::parseSearch(fixture("katalog-trinec-search.html"));
    CHECK_EQ(p.total, 97);
    CHECK_EQ(p.works.size(), size_t(20));
    int ebooks = 0;
    for (const auto& x : p.works) ebooks += x.ebook ? 1 : 0;
    CHECK_EQ(ebooks, 6);
}

TEST(parse_search_empty) {
    kn::SearchPage p = kn::parseSearch(fixture("katalog-tsk-empty.html"));
    CHECK_EQ(p.total, 0);
    CHECK(p.works.empty());
}

TEST(filter_borrowable_trinec) {
    kn::SearchResult r = kn::filterBorrowable(kn::parseSearch(fixture("katalog-trinec-search.html")), "Viewegh", 1);
    CHECK_EQ(r.works.size(), size_t(6));
    if (!r.works.empty()) CHECK_EQ(r.works[0].workId, 1910272LL);
    CHECK_EQ(r.pages, 1);
    CHECK_EQ(r.total, 6);
    CHECK_EQ(r.query, std::string("Viewegh"));
}

TEST(filter_drops_audiobooks) {
    kn::SearchPage p;
    kn::Work a;
    a.workId = 1;
    a.ebook = true;
    a.audiobook = true;
    kn::Work b;
    b.workId = 2;
    b.ebook = true;
    kn::Work c;
    c.workId = 3;
    p.total = 3;
    p.works = {a, b, c};
    kn::SearchResult r = kn::filterBorrowable(p, "q", 1);
    CHECK_EQ(r.works.size(), size_t(1));
    if (!r.works.empty()) CHECK_EQ(r.works[0].workId, 2LL);
}

TEST(filter_page_without_ebooks) {
    kn::SearchPage p;
    kn::Work c;
    c.workId = 3;
    p.total = 250;
    p.works = {c};
    kn::SearchResult r = kn::filterBorrowable(p, "q", 1);
    CHECK(r.works.empty());
    CHECK_EQ(r.pages, 3);
    CHECK_EQ(r.total, 250);
}

TEST(audiobook_detection) {
    std::string html =
        "<div class=\"result\" data-work-id=\"5\"><span class=\"work-type\" title=\"Audioknihy - \"></span>"
        "<a href=\"/eborrow/5\">x</a></div>"
        "<div class=\"result\" data-work-id=\"6\"><span class=\"work-type\" title=\"Audiovizu\xC3\xA1ln\xC3\xAD - \"></span>"
        "<a href=\"/eborrow/6\">x</a></div>";
    kn::SearchPage p = kn::parseSearch(html);
    CHECK_EQ(p.works.size(), size_t(2));
    if (p.works.size() == 2) {
        CHECK(p.works[0].audiobook);
        CHECK_EQ(p.works[0].workType, std::string("Audioknihy"));
        CHECK(!p.works[1].audiobook);
    }
}

TEST(parse_bot_token) {
    CHECK_EQ(kn::parseBotToken("{\n  \"token\" : \"35251e40-b6d9-499e-bf28-947ef7019ffc\"\n}"),
             std::string("35251e40-b6d9-499e-bf28-947ef7019ffc"));
    CHECK_EQ(kn::parseBotToken("<html>"), std::string(""));
    CHECK_EQ(kn::parseBotToken("{\"token\": 5}"), std::string(""));
}

TEST(absolute_location) {
    kn::CatalogUrl u;
    kn::parseCatalogUrl("https://katalog.tsk.sk/library/vkmr", u);
    CHECK_EQ(kn::absoluteUrl(u, "/library/vkmr/search?q=1"), std::string("https://katalog.tsk.sk/library/vkmr/search?q=1"));
    CHECK_EQ(kn::absoluteUrl(u, "https://other.sk/x"), std::string("https://other.sk/x"));
}

TEST(strip_query_drops_session_id) {
    CHECK_EQ(kn::stripQuery("https://h/library/vkmr/;jsessionid=ABC123"), std::string("https://h/library/vkmr/"));
    CHECK_EQ(kn::stripQuery("https://h/x;jsessionid=A?b=1"), std::string("https://h/x"));
}

TEST(known_catalogs) {
    const auto& list = kn::knownCatalogs();
    CHECK_EQ(list.size(), size_t(331));
    for (const auto& c : list) {
        kn::CatalogUrl u;
        CHECK(kn::parseCatalogUrl(c.url, u));
        CHECK_EQ(u.text(), std::string(c.url));  // stored as is, matches what the settings keep
        CHECK(std::string(c.name).size() > 0);
    }
    CHECK_EQ(kn::catalogName("https://tritius.knihovnatrinec.cz"), std::string("Knihovna T\xC5\x99inec"));
    CHECK_EQ(kn::catalogName("https://katalog.tsk.sk/library/vkmr"),
             std::string("Verejn\xC3\xA1 kni\xC5\xBEnica M. Re\xC5\xA1\x65tku, Tren\xC4\x8D\xC3\xADn"));
    CHECK_EQ(kn::catalogName("https://kkpce.tritius.cz"), std::string("Krajská knihovna v Pardubicích"));
    CHECK_EQ(kn::catalogName("https://petrzalka.tritius.sk"), std::string("Knižnica Petržalka, Bratislava"));
    CHECK_EQ(kn::catalogName("https://snv.tritius.sk"), std::string("Spišská knižnica, Spišská Nová Ves"));
    CHECK_EQ(kn::catalogName("https://dobruska.tritius.cz"), std::string("Městská knihovna Dobruška"));
    CHECK_EQ(kn::catalogName("https://novybor.tritius.cz"), std::string("Knihovna Vladislava Jindry, Nový Bor"));
    CHECK_EQ(kn::catalogName("https://vimperk.tritius.cz"), std::string("Městská knihovna Vimperk"));
    CHECK_EQ(kn::catalogName("https://pezinok.tritius.sk"), std::string("Malokarpatská knižnica, Pezinok"));
    CHECK_EQ(kn::catalogName("https://zsk.tritius.sk"), std::string("Krajská knižnica v Žiline"));
    CHECK_EQ(kn::catalogName("https://zsk.tritius.sk/library/cadca"), std::string("Kysucká knižnica v Čadci"));
    CHECK_EQ(kn::catalogName("https://vkjb.tritius.sk"), std::string(""));  // no e-books to borrow
    CHECK_EQ(kn::catalogName("https://tritius.kmo.cz"), std::string("Knihovna města Ostravy"));
    CHECK_EQ(kn::catalogName("https://katalog.tsk.sk/library/gmab"), std::string(""));
}

TEST(known_catalogs_by_region) {
    const auto regions = kn::catalogRegions(false), czech = kn::catalogRegions(true);
    CHECK_EQ(czech.size(), size_t(14));
    CHECK_EQ(regions.size(), size_t(8));  // each once: its libraries are together in the list
    int slovak = 0;
    for (const auto& c : kn::knownCatalogs()) {
        if (std::string(c.name) == "Knihovny.cz") continue;  // of no region
        bool sk = std::string(c.url).find(".sk") != std::string::npos && std::string(c.url).find("https://www.library.sk/arl-vy") != 0;
        CHECK_EQ(kn::catalogCzech(c.url), !sk);
        CHECK(!std::string(c.region).empty());
        const auto& own = sk ? regions : czech;
        CHECK_EQ(std::count(own.begin(), own.end(), std::string(c.region)), 1);
        slovak += sk;
    }
    CHECK_EQ(slovak, 39);
    CHECK_EQ(regions[0], std::string("Bratislavský kraj"));
    CHECK_EQ(kn::catalogRegion("https://zsk.tritius.sk/library/cadca"), std::string("Žilinský kraj"));
    CHECK_EQ(kn::catalogRegion("https://ttkjf.dawinci.sk"), std::string("Trnavský kraj"));
    CHECK_EQ(kn::catalogRegion("https://tklv.dawinci.sk"), std::string("Nitriansky kraj"));
    CHECK_EQ(kn::catalogRegion("https://nklc.dawinci.sk"), std::string("Banskobystrický kraj"));
    CHECK_EQ(kn::catalogRegion("https://levoca.dawinci.sk"), std::string("Prešovský kraj"));
    CHECK_EQ(kn::catalogRegion("https://most.tritius.cz"), std::string("Ústecký kraj"));
    CHECK_EQ(kn::catalogRegion("https://www.library.sk/arl-vy"), std::string("Jihomoravský kraj"));
    CHECK(!kn::catalogCzech("https://www.library.sk/arl-ruz"));
    CHECK_EQ(kn::catalogRegion(""), std::string(""));
}

TEST(web_search_address) {
    CHECK_EQ(kn::webSearchUrl("https://tritius.kmo.cz", "Babička a&b"),
             std::string("https://tritius.kmo.cz/search?field=0&q=Babi%C4%8Dka%20a%26b&area=-1&src=-6"));
    CHECK_EQ(kn::webSearchUrl("https://www.library.sk/arl-vy", "\"Kde je?\""),
             std::string("https://www.library.sk/arl-vy/cs/vysledky/?op=result&field=G&term=Kde%20je&limv_AVAIL=g"));
    CHECK_EQ(kn::webSearchUrl("https://katalog.knihmil.cz", "babička"),
             std::string("https://katalog.knihmil.cz/Search/Results?lookfor=babi%C4%8Dka&type=AllFields"));
    // nothing to look for, or a system whose addresses are not known: the catalogue itself
    CHECK_EQ(kn::webSearchUrl("https://tritius.kmo.cz", "  "), std::string("https://tritius.kmo.cz"));
    CHECK_EQ(kn::webSearchUrl("https://unknown.example.cz", "x"), std::string("https://unknown.example.cz"));
    // every library that is only on the web can be searched there
    for (const auto& c : kn::knownCatalogs())
        if (c.webOnly) CHECK(kn::webSearchUrl(c.url, "x") != c.url);
}

TEST(catalogs_behind_captcha_are_web_only) {
    int webOnly = 0;
    for (const auto& c : kn::knownCatalogs()) webOnly += c.webOnly;
    CHECK_EQ(webOnly, 13);
    CHECK(kn::catalogWebOnly("https://ruzomberok.tritius.sk"));
    CHECK(kn::catalogWebOnly("https://tritius.kmo.cz"));
    CHECK(kn::catalogWebOnly("https://kolin.tritius.cz"));
    CHECK(kn::catalogWebOnly("https://mkkv.tritius.cz"));
    CHECK(!kn::catalogWebOnly("https://www.library.sk/arl-ruz"));
    CHECK(!kn::catalogWebOnly("https://arl4.library.sk/arl-mal"));
    CHECK(kn::catalogWebOnly("https://neznasov.knihovnybudejovicka.cz/arl-reg"));
    CHECK(kn::catalogWebOnly("https://katalog.cbvk.cz/arl-cbvk"));
    CHECK(kn::catalogWebOnly("https://katalog.knihmil.cz"));
    CHECK(!kn::catalogWebOnly("https://katalog.kjm.cz/arl-kjm"));
    CHECK(kn::catalogWebOnly("https://trebic.tritius.cz"));
    CHECK(!kn::catalogWebOnly("https://katalog.knihovnakv.cz"));
    CHECK(!kn::catalogWebOnly("https://katalog.tsk.sk/library/vkmr"));
    CHECK(!kn::catalogWebOnly("https://example.tritius.cz"));
    CHECK(!kn::catalogWebOnly(""));
}

TEST(loan_limit_from_eborrow_page) {
    CHECK_EQ(kn::parseLoanLimit(fixture("katalog-tsk-eborrow.html")), 10);
    CHECK_EQ(kn::parseLoanLimit("<p>Je možné vypůjčit si maximálně 3 dokumenty najednou.</p>"), 3);
    CHECK_EQ(kn::parseLoanLimit("<p>Výpožičná doba je 31 dní.</p>"), -1);
}

TEST(active_eloans_counts_each_once) {
    std::vector<long long> works;
    CHECK_EQ(kn::parseActiveEloans(fixture("katalog-tsk-eborrowings.html"), &works), 1);  // 1 Požičané, 8 Vrátené
    CHECK_EQ(works.size(), static_cast<size_t>(1));
    CHECK_EQ(works[0], 1000LL);
}

TEST(active_eloans_empty_list) {
    CHECK_EQ(kn::parseActiveEloans("<a href=\"/library/vkmr/profile/borrowings/eborrowings\">E</a>"
                                   "<div class=\"alert alert-block alert-warning\">Neboli nájdené žiadne záznamy.</div>"),
             0);
}

TEST(active_eloans_unknown_on_other_page) {
    CHECK_EQ(kn::parseActiveEloans(fixture("katalog-tsk-home.html")), -1);
}

TEST(active_eloans_unknown_on_login_page) {
    // expired session: the login page with the list as target and a notice must not read as "0 borrowed"
    CHECK_EQ(kn::parseActiveEloans("<a href=\"/library/vkmr/profile/borrowings/eborrowings\">E</a>"
                                   "<div class=\"alert alert-danger\">Prihláste sa.</div>"
                                   "<form id=\"login-form\" action=\"/process-login\">"
                                   "<input name=\"target_url\" value=\"/library/vkmr/profile/borrowings/eborrowings\" />"
                                   "<input type=\"password\" name=\"password\" /></form>"),
             -1);
    // another page of a logged-in reader: the menu links to the list, some notice is shown
    CHECK_EQ(kn::parseActiveEloans("<a href=\"/library/vkmr/profile/borrowings/eborrowings\">E</a>"
                                   "<div class=\"alert alert-info\">Knižnica bude zatvorená.</div>"),
             -1);
}

TEST(active_eloans_unknown_when_list_is_not_complete) {
    std::string html = fixture("katalog-tsk-eborrowings.html");
    size_t at = html.find("z celkom 9");
    CHECK(at != std::string::npos);
    html.replace(at, 10, "z celkom 12");  // more loans than this page lists: an active one may be missing
    CHECK_EQ(kn::parseActiveEloans(html), -1);
}

TEST(catalog_label_for_main_screen) {
    CHECK_EQ(kn::catalogLabel("https://petrzalka.tritius.sk"), std::string("Knižnica Petržalka, Bratislava"));
    CHECK_EQ(kn::catalogLabel("https://katalog.tsk.sk/library/gmab"), std::string("katalog.tsk.sk/library/gmab"));
    CHECK_EQ(kn::catalogLabel(""), std::string(""));
}

TEST(cover_url) {
    CHECK_EQ(kn::coverUrl(123456), std::string("https://core.palmknihy.cz/api/books/123456/cover/400"));
    CHECK_EQ(kn::coverUrl(0), std::string(""));
}

TEST(cover_is_jpeg) {
    CHECK(kn::isJpeg(std::string("\xFF\xD8\xFF\xE0\x00\x10", 6)));
    CHECK(!kn::isJpeg("{\"error\":\"not found\"}"));
    CHECK(!kn::isJpeg(""));
}

TEST(book_page_url) {
    CHECK_EQ(kn::bookPageUrl(167841), std::string("https://www.palmknihy.cz/kniha/167841"));
    CHECK_EQ(kn::bookPageUrl(0), std::string(""));
}

TEST(description_from_json_ld) {
    std::string crumbs = "<script type=\"application/ld+json\">{\"@type\":\"BreadcrumbList\"}</script>";
    std::string book = "<script type=\"application/ld+json\">\n{\"@type\":[\"Product\",\"Book\"],"
                       "\"description\":\"Prv\\u00fd riadok.<br/>Druh\u00fd &amp; posledn\u00fd. <br/>\"}\n</script>";
    CHECK_EQ(kn::parseDescription("<head>" + crumbs + book + "</head>"),
             std::string("Prv\u00fd riadok. Druh\u00fd & posledn\u00fd."));
    CHECK_EQ(kn::parseDescription(crumbs), std::string(""));
    CHECK_EQ(kn::parseDescription("<script type=\"application/ld+json\">{broken</script>" + book).empty(), false);
    CHECK_EQ(kn::parseDescription("<script type=\"application/ld+json\">{\"description\":\"x\"}"), std::string(""));
    CHECK_EQ(kn::parseDescription(""), std::string(""));
}

TEST(jpeg_size) {
    int w = 0, h = 0;
    // SOI, an APP0 segment of 4 bytes, SOF0 with 500 x 322 (height first)
    std::string jpg("\xFF\xD8\xFF\xE0\x00\x04\x00\x00\xFF\xC0\x00\x11\x08\x01\xF4\x01\x42\x03", 18);
    CHECK(kn::jpegSize(jpg, w, h));
    CHECK_EQ(w, 322);
    CHECK_EQ(h, 500);
    CHECK(!kn::jpegSize(jpg.substr(0, 12), w, h));
    CHECK(!kn::jpegSize("", w, h));
}

TEST(fit_into_box) {
    int w = 322, h = 500;
    kn::fitInto(357, 535, w, h);  // narrower than the box
    CHECK_EQ(w, 344);
    CHECK_EQ(h, 535);
    w = 400;
    h = 400;
    kn::fitInto(357, 535, w, h);
    CHECK_EQ(w, 357);
    CHECK_EQ(h, 357);
}

TEST(formats_of_a_book_page) {
    auto page = [](const char* list) {
        return std::string("<p>epub</p><li data-cy=\"detail-formats\"><ul><li>") + list + "</li></ul></li><li>pdf</li>";
    };
    CHECK_EQ(kn::parseFormats(page("pdf, epub, mobi")), std::string("EPUB, PDF"));
    CHECK_EQ(kn::parseFormats(page("pdf")), std::string("PDF"));
    CHECK_EQ(kn::parseFormats(page("epub, mobi")), std::string("EPUB"));
    CHECK_EQ(kn::parseFormats(page("mobi")), std::string("MOBI"));
    CHECK_EQ(kn::parseFormats(page("mp3")), std::string(""));
    CHECK_EQ(kn::parseFormats("<li data-cy=\"detail-formats\"><ul></ul></li><li>pdf</li>"), std::string(""));
    CHECK_EQ(kn::parseFormats("<html>pdf</html>"), std::string(""));
}
