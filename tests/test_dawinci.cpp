#include <cstdarg>
#include <cstdio>
#include <fstream>
#include <sstream>

#include "dawinci.h"
#include "fake_http.h"
#include "katalog_client.h"
#include "test.h"

namespace {

const char* const MKB = "https://opac.mestskakniznica.sk";
const char* const FOUND = "<script>window.location.assign(\"?fn=resultform&rankfield=true&prequelF=\");</script>";

std::string logged;  // what the client wrote to the log
void logLine(const char* fmt, ...) {
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    logged += buf;
    logged += '\n';
}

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

// The record's page: the button as the catalogues have it, with the library's notice or without.
std::string record(const std::string& notice) {
    std::string click = notice.empty() ? "ae(&#39;anRecordEbooks&#39;,&#39;imgRecordEbooksClickAjax&#39;);"
                                       : "createCustomAlertPosCallFnc(&#39;anRecordEbooks&#39;,&#39;" + notice +
                                             "&#39;,&#39;imgRecordEbooksClickAjax&#39;);var elmnt = 1;";
    return "<a  id=\"anRecordEbooks\" class=\"button-blue\" tabindex=\"0\" onclick=\"javascript:" + click +
           "\" >Požičať e-knihu</a><input name=\"fc\" id=\"fc\" type=\"hidden\" value=\"00000470\" />";
}

const char* const LOGIN_PAGE = "<input type=\"password\" id=\"editPassword\" name=\"editPassword\" value=\"\" />"
                               "<input name=\"fc\" id=\"fc\" type=\"hidden\" value=\"000002D3\" />";
const char* const LOGIN_REFUSED = "<script>window.location.assign(\"?fn=login_userPswd\");</script>";
const char* const LOGIN_DONE = "<script>window.location.assign(\"?fn=*borrows\");</script>";
const char* const LOGIN_WINDOW = "$('#divLogin').replaceWith('<div id=\"divLogin\" ><script>x();</script>Prihlásenie"
                                 "<input type=\"password\" name=\"fmRFframeDiv11__edPassword\" /></div>');centerWindow();";
const char* const LENT = "$('#w').replaceWith('<div class=\\\"m\\\"><script>x();</script>E-kniha bola úspešne požičaná.</div>');";

// The window of Mestská knižnica v Bratislave, seen 2026-12-20 (shortened): the terms, what the agreement adds,
// and the refusal after the order.
#define DW_WINDOW(INFO, CHECKED)                                                                                       \
    "$('#divRecordEbook').replaceWith('<div class=\"windowContainer\"><div class=\"divpopisEBK\">Objednávka knihy "      \
    "<label id=\"fmRFframeDiv51__lblInfo\" class=\"infoEmail\">" INFO "</label></div>"                                \
    "<textarea id=\"fmRFframeDiv51__txtAreaTerms\" name=\"fmRFframeDiv51__txtAreaTerms\" rows=\"15\">Súhlasím s "      \
    "podmienkami: https://example.cz/podminky</textarea><input type=\"checkbox\" name=\"fmRFframeDiv51__checkTerms\" "  \
    "id=\"fmRFframeDiv51__checkTerms0\" value=\"\"" CHECKED " onchange=\"javascript:ae(&#39;fmRFframeDiv51__checkTerms"   \
    "&#39;,&#39;checkTermsChangeAjax&#39;);\"> Súhlasím<span id=\"fmRFframeDiv51__btnSend\">&#160;</span></div>');"
const char* const TERMS = DW_WINDOW("", "");
const char* const REFUSED = DW_WINDOW("Ľutujeme, ale objednávku e-knihy nie je možné uskutočniť z dôvodu blokovania vašej karty.",
                                      " checked=\"checked\"");
const char* const AGREED = "$('#fmRFframeDiv51__btnSend').replaceWith('<input type=\"button\" id=\"fmRFframeDiv51__btnSend\" "
                           "value=\"Odoslať\" onclick=\"javascript:ae(&#39;fmRFframeDiv51__btnSend&#39;,"
                           "&#39;btnSendClickNFAjax&#39;);\"  />');";

}  // namespace

TEST(dawinci_address) {
    CHECK(kn::isDawinci(mkb()));
    CHECK(!kn::dwLoanUntested(mkb()));  // borrowed there on a reader already
    kn::CatalogUrl other;
    CHECK(kn::parseCatalogUrl("https://ttkjf.dawinci.sk", other));
    CHECK(kn::dwLoanUntested(other));
    CHECK(kn::parseCatalogUrl("https://petrzalka.tritius.sk", other));
    CHECK(!kn::dwLoanUntested(other));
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
    CHECK_EQ(count, 26);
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

TEST(dawinci_loan_button) {
    CHECK(!kn::parseDwLoanButton("<a id=\"anRecord\">x</a>").found);
    kn::DwLoanButton b = kn::parseDwLoanButton(record(""));
    CHECK(b.found);
    CHECK_EQ(b.notice, std::string());
    b = kn::parseDwLoanButton(record("\n\t Suma <b>1,50€</b>.<br/> Potvrdením súhlasíte. "));
    CHECK(b.found);
    CHECK_EQ(b.notice, std::string("Suma 1,50€ . Potvrdením súhlasíte."));
    CHECK_EQ(kn::parseDwLoanButton(record("Suma &lt;b&gt;1,50€&lt;/b&gt;")).notice, std::string("Suma 1,50€"));
    // another action than the known one is not clicked
    CHECK(!kn::parseDwLoanButton("<a id=\"anRecordEbooks\" onclick=\"javascript:ae(&#39;a&#39;,&#39;b&#39;);\">x</a>").found);
}

TEST(dawinci_loan_answer) {
    std::string m;
    CHECK(kn::classifyDwLoan(LOGIN_WINDOW, m) == kn::DwLoan::NeedLogin);
    CHECK(kn::classifyDwLoan(LENT, m) == kn::DwLoan::Ok);
    CHECK_EQ(m, std::string("E-kniha bola úspešne požičaná."));
    CHECK(kn::classifyDwLoan("createCustomAlert('Nepodarilo sa vykonať objednávku cez vzdialenú službu');", m) ==
          kn::DwLoan::Unknown);
    CHECK_EQ(m, std::string("Nepodarilo sa vykonať objednávku cez vzdialenú službu"));
    CHECK(kn::classifyDwLoan("alert(\"Požičanie bolo neúspešné\");", m) == kn::DwLoan::Unknown);
    // what Mestská knižnica v Bratislave really answers (from the log of a reader)
    CHECK(kn::classifyDwLoan("$('#w').replaceWith('<div>Objednávka prebehla úspešne. V prípade, že v službe Palmknihy "
                             "nemáte registrované používateľské konto, vytvorte si ho.</div>');", m) == kn::DwLoan::Ok);
    CHECK(kn::classifyDwLoan("$('#w').replaceWith('<div>Palmknihy.cz Objednávka knihy prostredníctvom služby "
                             "Palmknihy.cz Tento titul už máte vypožičaný</div>');", m) == kn::DwLoan::Refused);
    CHECK_EQ(m, std::string("Tento titul už máte vypožičaný"));
    CHECK(kn::classifyDwLoan("alert(\"Objednávka prebehla neúspešne.\");", m) == kn::DwLoan::Unknown);
    CHECK(kn::classifyDwLoan("", m) == kn::DwLoan::Unknown);
    CHECK_EQ(m, std::string());
}

TEST(client_dawinci_borrow) {
    auto& n = kt::resetNet();
    n.page(LOGIN_PAGE);
    n.page(LOGIN_DONE);
    n.page(record("Poplatok 1 €"));
    kn::KatalogClient k(mkb(), "12345", "tajné&", nullptr);
    std::string notice, message, err;
    bool posted = true;
    CHECK(k.dawinciNotice(77, notice, err));
    CHECK_EQ(notice, std::string("Poplatok 1 €"));
    CHECK_EQ(n.count("POST", "recview"), 0);  // nothing is borrowed before the reader agrees
    CHECK(n.calls.size() == 3 && n.calls[1].url == std::string(MKB) + "/?fn=login_userPswd");
    CHECK(n.calls[1].body.find("editID=12345&editPassword=tajn%C3%A9%26&") == 0);
    CHECK(n.calls[1].body.find("fc=000002D3") != std::string::npos);
    CHECK(n.calls[2].url.find("uid=77&") != std::string::npos);
    n.page(record("Poplatok 1 €"));
    n.page(LENT);
    CHECK(k.borrowDawinci(77, notice, posted, message, err));
    CHECK(posted);
    CHECK_EQ(n.count("POST", "recview"), 1);
    CHECK(n.calls.back().body.find("fo=anRecordEbooks&fc=00000470&") != std::string::npos);
    CHECK_EQ(n.count("POST", "login_userPswd"), 1);
}

TEST(dawinci_terms) {
    kn::DwTerms t = kn::parseDwTerms(TERMS);
    CHECK(t.found);
    CHECK_EQ(t.prefix, std::string("fmRFframeDiv51__"));
    CHECK_EQ(t.text, std::string("Súhlasím s podmienkami: https://example.cz/podminky"));
    CHECK(!kn::dwCanSend(TERMS, t));  // only after the agreement
    CHECK(kn::dwCanSend(AGREED, t));
    CHECK(!kn::dwCanSend("$('#a').replaceWith('<input id=\"fmRFframeDiv51__btnSend\" onclick=\"ae(&#39;fmRFframeDiv51__btnSend"
                         "&#39;,&#39;other&#39;);\">');", t));
    CHECK(!kn::parseDwTerms(LOGIN_WINDOW).found);
    CHECK(!kn::parseDwTerms(LENT).found);
    CHECK(!kn::parseDwTerms("").found);
    std::string m;
    CHECK(kn::classifyDwLoan(REFUSED, m) == kn::DwLoan::Refused);
    CHECK_EQ(m, std::string("Ľutujeme, ale objednávku e-knihy nie je možné uskutočniť z dôvodu blokovania vašej karty."));
    // words of the terms are not an answer
    CHECK(kn::classifyDwLoan("$('#a').replaceWith('<textarea>Po úspešnom vypožičaní</textarea>');", m) ==
          kn::DwLoan::Unknown);
}

TEST(client_dawinci_terms) {
    // what the last request answers: lent, refused, HTTP 504, a lost connection, the login window, nothing known
    const char* const errors[] = {"", "cat_refused", "cat_answer", "curl 28: timeout", "cat_session", "cat_answer"};
    for (int i = 0; i < 6; ++i) {
        auto& n = kt::resetNet();
        n.page(LOGIN_PAGE);
        n.page(LOGIN_DONE);
        n.page(record(""));
        n.page(TERMS);
        kn::KatalogClient k(mkb(), "12345", "x", nullptr);
        std::string message, err;
        bool posted = true;
        CHECK(!k.borrowDawinci(77, "", posted, message, err));
        CHECK_EQ(err, std::string("cat_terms"));
        CHECK(!posted);
        CHECK_EQ(message, std::string("Súhlasím s podmienkami: https://example.cz/podminky"));
        CHECK_EQ(n.count("POST", "recview"), 1);  // the reader has not agreed yet
        n.page(AGREED);
        if (i == 0) n.page(LENT);
        else if (i == 1) n.page(REFUSED);
        else if (i == 2) n.status(504);
        else if (i == 3) n.fail("curl 28: timeout");
        else if (i == 4) n.page(LOGIN_WINDOW);
        else n.page("");
        err.clear();
        CHECK_EQ(k.acceptDawinciTerms(77, posted, message, err), i == 0);
        CHECK_EQ(err, std::string(errors[i]));
        CHECK_EQ(posted, i != 1 && i != 4);
        CHECK_EQ(n.count("POST", "recview"), 3);
        const std::string& tick = n.calls[n.calls.size() - 2].body;
        CHECK(tick.find("fo=fmRFframeDiv51__checkTerms&fc=00000470&") != std::string::npos);
        CHECK(tick.find("aa=checkTermsChangeAjax&") != std::string::npos);
        const std::string& send = n.calls.back().body;
        CHECK(send.find("fo=fmRFframeDiv51__btnSend&fc=00000470&") != std::string::npos);
        CHECK(send.find("aa=btnSendClickNFAjax&") != std::string::npos);
        CHECK(send.find("&fmRFframeDiv51__checkTerms=&") != std::string::npos);
        // an agreement is good for one order
        CHECK(!k.acceptDawinciTerms(77, posted, message, err));
        CHECK(!posted);
        CHECK_EQ(n.count("POST", "recview"), 3);
    }
}

TEST(client_dawinci_terms_logged) {
    auto& n = kt::resetNet();
    n.page(LOGIN_PAGE);
    n.page(LOGIN_DONE);
    n.page(record(""));
    n.page(TERMS);
    logged.clear();
    kn::KatalogClient k(mkb(), "12345", "x", logLine);
    std::string message, err;
    bool posted = true;
    CHECK(!k.borrowDawinci(77, "", posted, message, err));
    CHECK_EQ(err, std::string("cat_terms"));
    CHECK(logged.find("catalog borrow 77: HTTP 200, ") != std::string::npos);
    CHECK(logged.find(" bytes, terms: ") != std::string::npos);
    CHECK(logged.find("unknown") == std::string::npos);
}

TEST(client_dawinci_terms_without_send) {
    for (int i = 0; i < 4; ++i) {
        auto& n = kt::resetNet();
        n.page(LOGIN_PAGE);
        n.page(LOGIN_DONE);
        n.page(record(""));
        n.page(TERMS);
        kn::KatalogClient k(mkb(), "12345", "x", nullptr);
        std::string message, err;
        bool posted = false;
        CHECK(!k.borrowDawinci(77, "", posted, message, err));
        CHECK(!k.acceptDawinciTerms(78, posted, message, err));  // another book
        CHECK_EQ(n.count("POST", "recview"), 1);
        CHECK(!k.borrowDawinci(77, "", posted, message, err) && err != "cat_terms");  // no more answers
        n.answers.clear();
        n.page(record(""));
        n.page(TERMS);
        CHECK(!k.borrowDawinci(77, "", posted, message, err));
        CHECK_EQ(err, std::string("cat_terms"));
        const int before = n.count("POST", "recview");
        if (i == 0) n.page("alert('Zadajte e-mail');");
        else if (i == 1) n.status(504);
        else if (i == 2) n.fail("curl 28: timeout");
        else n.page(LOGIN_WINDOW);
        CHECK(!k.acceptDawinciTerms(77, posted, message, err));
        CHECK(!posted);
        CHECK_EQ(n.count("POST", "recview"), before + 1);  // agreed, not ordered
        const char* const errors[] = {"cat_refused", "Katalog: HTTP 504", "curl 28: timeout", "cat_session"};
        CHECK_EQ(err, std::string(errors[i]));
        if (i == 0) CHECK_EQ(message, std::string("Zadajte e-mail"));
    }
}

TEST(client_dawinci_borrow_only_as_agreed) {
    auto& n = kt::resetNet();
    n.page(LOGIN_PAGE);
    n.page(LOGIN_DONE);
    n.page(record("Poplatok 2 €"));
    kn::KatalogClient k(mkb(), "12345", "x", nullptr);
    std::string message, err;
    bool posted = true;
    CHECK(!k.borrowDawinci(77, "Poplatok 1 €", posted, message, err));
    CHECK_EQ(err, std::string("cat_notice"));
    CHECK(!posted);
    CHECK_EQ(n.count("POST", "recview"), 0);
}

TEST(client_dawinci_unclear_answer_is_not_repeated) {
    for (int i = 0; i < 3; ++i) {
        auto& n = kt::resetNet();
        n.page(LOGIN_PAGE);
        n.page(LOGIN_DONE);
        n.page(record(""));
        if (i == 0) n.page("alert('Limit');");
        else if (i == 1) n.status(500);
        else n.fail("curl 28: timeout");
        kn::KatalogClient k(mkb(), "12345", "x", nullptr);
        std::string message, err;
        bool posted = false;
        CHECK(!k.borrowDawinci(77, "", posted, message, err));
        CHECK(posted);
        CHECK_EQ(n.count("POST", "recview"), 1);
        CHECK_EQ(err, std::string(i == 2 ? "curl 28: timeout" : "cat_answer"));
        CHECK_EQ(message, std::string(i == 0 ? "Limit" : ""));
    }
}

TEST(client_dawinci_bad_login) {
    auto& n = kt::resetNet();
    n.page(LOGIN_PAGE);
    n.page(LOGIN_REFUSED);
    kn::KatalogClient k(mkb(), "12345", "x", nullptr);
    std::string notice, message, err;
    bool posted = true;
    CHECK(!k.dawinciNotice(77, notice, err));
    CHECK_EQ(err, std::string("cat_bad_login"));
    CHECK_EQ(n.calls.size(), size_t(2));
    // the session has expired: one new login, then the same book again
    kt::resetNet();
    n.page(LOGIN_PAGE);
    n.page(LOGIN_DONE);
    n.page(record(""));
    n.page(LOGIN_WINDOW);
    n.page(LOGIN_PAGE);
    n.page(LOGIN_REFUSED);
    CHECK(!k.borrowDawinci(77, "", posted, message, err));
    CHECK_EQ(err, std::string("cat_bad_login"));
    CHECK(!posted);
}

namespace {
// Tabs of the account in Mestská knižnica v Bratislave, structure seen 2026-12-22.
std::string account(const std::string& eloans) {
    return "<ul class=\"notebook_pod\"><li><label id=\"page1_link\" class=\"notebook_active\">Požičané / Upomienky (3 / 0)"
           "</label></li><li><a id=\"page8_link\" class=\"notebook_inactive\" href=\"#\">" + eloans +
           "</a></li><li><a id=\"page3_link\" class=\"notebook_inactive\" href=\"#\">História (7)</a></li></ul>";
}
}  // namespace

TEST(dawinci_eloans) {
    CHECK_EQ(kn::parseDwEloans(account("Výpožičky e-kníh (1)")), 1);
    CHECK_EQ(kn::parseDwEloans(account("\n V&#253;po&#382;i&#269;ky e-kníh&#160;( 12 ) \n")), 12);
    CHECK_EQ(kn::parseDwEloans(account("Výpožičky e-kníh (0)")), 0);
    for (const char* other : {"Výpožičky e-kníh", "Výpožičky (1 / 0)", "Výpožičky ()", "Výpožičky (x)", "Výpožičky (1",
                              "Kredit (5)", ""})
        CHECK_EQ(kn::parseDwEloans(account(other)), -1);
    CHECK_EQ(kn::parseDwEloans("<html>Výpožičky (1)</html>"), -1);
    CHECK_EQ(kn::parseDwEloans("<a id=\"page8_link\""), -1);
}

TEST(client_dawinci_quota) {
    auto& n = kt::resetNet();
    kn::KatalogClient k(mkb(), "12345", "secret", nullptr);
    std::string err;
    kn::LoanQuota q;
    n.page(LOGIN_PAGE);
    n.page(LOGIN_DONE);
    n.page(account("Výpožičky e-kníh (2)"));
    CHECK(k.loanQuota(3, q, err));  // the limit from the list of libraries
    CHECK(q.active == 2 && q.limit == 3 && q.works.empty());
    CHECK_EQ(n.calls.back().url, std::string(MKB) + "/?fn=*borrows");
    CHECK(n.calls.size() == 3);

    n.page(LOGIN_PAGE);  // the session has expired: one new login
    n.page(LOGIN_PAGE);
    n.page(LOGIN_DONE);
    n.page(account("Výpožičky e-kníh (1)"));
    CHECK(k.loanQuota(-1, q, err));
    CHECK(q.active == 1 && q.limit == -1);  // not known, and not looked for in the catalogue
    CHECK_EQ(n.count("POST", "login_userPswd"), 2);

    n.page("<html>iný katalóg</html>");  // no tab: no other login
    CHECK(!k.loanQuota(-1, q, err));
    CHECK_EQ(err, std::string("cat_quota"));
    CHECK_EQ(n.count("POST", "login_userPswd"), 2);
}

// Without the reader's agreement nothing is sent.
TEST(client_dawinci_plain_borrow_is_refused) {
    auto& n = kt::resetNet();
    kn::KatalogClient k(mkb(), "12345", "secret", nullptr);
    bool posted = true;
    std::string err;
    CHECK(!k.borrow(1, posted, err));
    CHECK(!posted);
    CHECK_EQ(err, std::string("cat_borrow"));
    CHECK(n.calls.empty());
}

TEST(client_detects_the_system) {
    const std::string dawinci = "<script src=\"/docs/dwjava/window.js?v=3\"></script>";
    const std::string tritius = "<title>Katalog Tritius</title><input type=\"hidden\" name=\"_csrf\" value=\"abc\"/>";
    const std::string website = "<a href=\"https://x.tritius.sk\">Katalóg</a>";  // only links to a catalogue
    kn::CatalogUrl u;
    CHECK(kn::parseCatalogUrl("katalog.example.sk", u));
    struct Case { std::string page; kn::CatalogSystem system; } cases[] = {
        {dawinci, kn::CatalogSystem::Dawinci}, {tritius, kn::CatalogSystem::Tritius},
        {website, kn::CatalogSystem::Unknown}, {"", kn::CatalogSystem::Unknown}};
    std::string err;
    kn::CatalogSystem system;
    for (const Case& c : cases) {
        auto& n = kt::resetNet();
        n.page(c.page);
        kn::KatalogClient k(u, "", "", nullptr);
        CHECK(k.detect(system, err));
        CHECK(system == c.system);
        CHECK_EQ(n.calls[0].url, std::string("https://katalog.example.sk/"));
    }
    auto& n = kt::resetNet();
    n.status(404);
    n.redirect("/challenge");
    kn::KatalogClient k(u, "", "", nullptr);
    CHECK(!k.detect(system, err));
    CHECK_EQ(err, std::string("Katalog: HTTP 404"));
    CHECK(!k.detect(system, err));
    CHECK_EQ(err, std::string("cat_captcha"));
}

TEST(client_searches_a_detected_dawinci) {
    auto& n = kt::resetNet();
    kn::CatalogUrl u;
    CHECK(kn::parseCatalogUrl("katalog.example.sk", u));
    u.dawinci = true;
    n.page(page("mkb-empty.html"));
    kn::KatalogClient k(u, "", "", nullptr);
    kn::SearchResult r;
    std::string err;
    CHECK(k.search("x", 1, r, err));
    CHECK(n.calls.size() == 1 && n.calls[0].url == "https://katalog.example.sk/?fn=searchform");
}
