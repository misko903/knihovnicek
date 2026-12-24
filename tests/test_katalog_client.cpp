#include <fstream>
#include <sstream>

#include "fake_http.h"
#include "katalog_client.h"
#include "test.h"

namespace {

const char* const LIB = "https://katalog.tsk.sk/library/vkmr";
const char* const FORM = "<input type=\"hidden\" name=\"_csrf\" value=\"tok\">";
const char* const ROBOT = "/i-am-not-a-robot?target=x";

struct Client {
    kn::KatalogClient k;
    static kn::CatalogUrl url() {
        kn::CatalogUrl u;
        kn::parseCatalogUrl(LIB, u);
        return u;
    }
    Client() : k(url(), "me@x.sk", "a&b", nullptr) {}
};

void queueLogin(kt::FakeNet& n) {
    n.page(FORM);
    n.redirect("/library/vkmr/");
}

void queueBorrow(kt::FakeNet& n, const char* result) {
    n.page(FORM);
    n.redirect(result);
}

// A page of search results; total is the count of all records of the search.
std::string results(int total, const std::vector<int>& ebooks) {
    std::string html = "<div class=\"pagination-info\">1 - 100 celkom " + std::to_string(total) + "</div>" +
                       "<div class=\"result\" data-work-id=\"999\">printed</div>";
    for (int id : ebooks)
        html += "<div class=\"result\" data-work-id=\"" + std::to_string(id) + "\"><a href=\"/library/vkmr/eborrow/" +
                std::to_string(id) + "\">x</a></div>";
    return html;
}

std::string loansPage() {
    std::ifstream in("tests/fixtures/katalog-tsk-eborrowings.html", std::ios::binary);
    std::ostringstream os;
    os << in.rdbuf();
    return os.str();
}

}  // namespace

TEST(client_borrow_logs_in_first) {
    auto& n = kt::resetNet();
    queueLogin(n);
    queueBorrow(n, "/library/vkmr/eborrow-success");
    Client c;
    bool posted = false;
    std::string err;
    CHECK(c.k.borrow(42, posted, err));
    CHECK(posted);
    CHECK_EQ(n.calls.size(), size_t(4));
    if (n.calls.size() != 4) return;
    CHECK_EQ(n.calls[1].url, std::string("https://katalog.tsk.sk/process-login"));
    CHECK_EQ(n.calls[1].body, std::string("wd=vkmr&target_url=&username=me%40x.sk&password=a%26b&_csrf=tok"));
    CHECK_EQ(n.calls[3].url, std::string(LIB) + "/request-eborrow");
    CHECK_EQ(n.calls[3].body, std::string("workId=42&providerId=-1&agree=on&_csrf=tok"));
}

TEST(client_borrow_after_session_expired) {
    auto& n = kt::resetNet();
    queueLogin(n);
    queueBorrow(n, "/library/vkmr/eborrow-success");
    queueBorrow(n, "/library/vkmr/login");  // the second loan: logged out meanwhile
    queueLogin(n);
    queueBorrow(n, "/library/vkmr/eborrow-success");
    Client c;
    bool posted = false;
    std::string err;
    CHECK(c.k.borrow(1, posted, err));
    CHECK(c.k.borrow(2, posted, err));
    CHECK(posted);
    CHECK_EQ(n.count("POST", "process-login"), 2);
    CHECK(n.answers.empty());
}

// An e-loan cannot be returned: after a lost answer the request must not be sent again.
TEST(client_borrow_lost_answer_is_not_repeated) {
    auto& n = kt::resetNet();
    queueLogin(n);
    n.page(FORM);
    n.fail("curl 28: timeout");
    queueBorrow(n, "/library/vkmr/eborrow-success");  // never asked for
    Client c;
    bool posted = false;
    std::string err;
    CHECK(!c.k.borrow(42, posted, err));
    CHECK(posted);
    CHECK_EQ(err, std::string("curl 28: timeout"));
    CHECK_EQ(n.count("POST", "request-eborrow"), 1);
}

TEST(client_borrow_refused_is_not_repeated) {
    auto& n = kt::resetNet();
    queueLogin(n);
    queueBorrow(n, "/library/vkmr/eborrow/42?error=limit");
    Client c;
    bool posted = false;
    std::string err;
    CHECK(!c.k.borrow(42, posted, err));
    CHECK_EQ(err, std::string("cat_borrow"));
    CHECK_EQ(n.count("POST", "request-eborrow"), 1);
}

TEST(client_borrow_failure_before_the_request) {
    auto& n = kt::resetNet();
    n.page(FORM);
    n.redirect("/library/vkmr/login?error=true");
    Client c;
    bool posted = true;
    std::string err;
    CHECK(!c.k.borrow(42, posted, err));
    CHECK(!posted);
    CHECK_EQ(err, std::string("cat_bad_login"));
    CHECK_EQ(n.count("POST", "request-eborrow"), 0);
}

TEST(client_borrow_gives_up_when_login_does_not_last) {
    auto& n = kt::resetNet();
    for (int i = 0; i < 2; ++i) {
        queueLogin(n);
        queueBorrow(n, "/library/vkmr/login");
    }
    Client c;
    bool posted = true;
    std::string err;
    CHECK(!c.k.borrow(42, posted, err));
    CHECK(!posted);
    CHECK_EQ(err, std::string("cat_bad_login"));
    CHECK(n.answers.empty());
}

TEST(client_page_without_csrf) {
    auto& n = kt::resetNet();
    n.page("<html></html>");
    Client c;
    bool posted = false;
    std::string err;
    CHECK(!c.k.borrow(42, posted, err));
    CHECK_EQ(err, std::string("cat_no_csrf"));
}

TEST(client_bot_check_once) {
    auto& n = kt::resetNet();
    n.redirect(ROBOT);
    n.page("{\"token\": \"abc\"}");
    n.page(results(1, {5}));
    Client c;
    kn::SearchResult r;
    std::string err;
    CHECK(c.k.search("x", 1, r, err));
    CHECK_EQ(r.works.size(), size_t(1));
    CHECK_EQ(n.cookies.size(), size_t(1));
    if (!n.cookies.empty()) CHECK_EQ(n.cookies[0], std::string("katalog.tsk.sk AuthToken=abc"));
    if (n.calls.size() == 3) CHECK_EQ(n.calls[2].url, n.calls[0].url);

    kt::resetNet();
    n.redirect(ROBOT);
    n.page("{\"token\": \"abc\"}");
    n.redirect(ROBOT);  // not accepted
    CHECK(!c.k.search("x", 1, r, err));
    CHECK_EQ(err, std::string("cat_bot_check"));
}

// The CAPTCHA page must not look like a search that found nothing.
TEST(client_captcha_is_reported) {
    auto& n = kt::resetNet();
    n.redirect("/challenge?rd=%2Fsearch");
    Client c;
    kn::SearchResult r;
    std::string err;
    CHECK(!c.k.search("x", 1, r, err));
    CHECK_EQ(err, std::string("cat_captcha"));
    CHECK_EQ(n.calls.size(), size_t(1));  // the page is not opened

    kt::resetNet();
    n.page(FORM);
    n.redirect("/challenge?rd=%2Fprocess-login");
    bool posted = true;
    CHECK(!c.k.borrow(42, posted, err));
    CHECK(!posted);
    CHECK_EQ(err, std::string("cat_captcha"));

    kt::resetNet();
    queueLogin(n);
    queueBorrow(n, "/challenge?rd=%2Frequest-eborrow");
    CHECK(!c.k.borrow(42, posted, err));
    CHECK_EQ(err, std::string("cat_captcha"));
    CHECK_EQ(n.count("POST", "request-eborrow"), 1);
}

TEST(client_redirects) {
    auto& n = kt::resetNet();
    n.redirect("/elsewhere");
    n.page(results(1, {5}));
    Client c;
    kn::SearchResult r;
    std::string err;
    CHECK(c.k.search("x", 1, r, err));
    if (n.calls.size() == 2) CHECK_EQ(n.calls[1].url, std::string("https://katalog.tsk.sk/elsewhere"));

    kt::resetNet();
    for (int i = 0; i < 20; ++i) n.redirect("/loop");
    CHECK(!c.k.search("x", 1, r, err));
    CHECK_EQ(err, std::string("Katalog: HTTP 302"));
    CHECK_EQ(n.calls.size(), size_t(6));
}

TEST(client_search_skips_pages_without_ebooks) {
    auto& n = kt::resetNet();
    n.page(results(450, {}));
    n.page(results(450, {}));
    n.page(results(450, {7}));
    Client c;
    kn::SearchResult r;
    std::string err;
    CHECK(c.k.search("x", 1, r, err));
    CHECK_EQ(r.page, 3);
    CHECK_EQ(r.first, 1);  // nothing to go back to
    CHECK_EQ(r.last, 3);
    CHECK_EQ(r.pages, 5);
    CHECK_EQ(r.works.size(), size_t(1));
}

TEST(client_search_skips_backwards) {
    auto& n = kt::resetNet();
    n.page(results(450, {}));
    n.page(results(450, {7}));
    Client c;
    kn::SearchResult r;
    std::string err;
    CHECK(c.k.search("x", 3, r, err, -1));
    CHECK_EQ(r.page, 2);
    CHECK_EQ(r.first, 2);
    CHECK_EQ(r.last, 3);  // the next page is 4, not the empty 3
}

TEST(client_search_stops_skipping) {
    auto& n = kt::resetNet();
    for (int i = 0; i < 3; ++i) n.page(results(250, {}));
    Client c;
    kn::SearchResult r;
    std::string err;
    CHECK(c.k.search("x", 1, r, err));  // at the last page
    CHECK(r.works.empty());
    CHECK_EQ(r.first, 1);
    CHECK_EQ(r.last, 3);

    kt::resetNet();
    for (int i = 0; i < 100; ++i) n.page(results(100000, {}));
    CHECK(c.k.search("x", 1, r, err));  // the library is not asked for page after page forever
    CHECK_EQ(n.calls.size(), size_t(1 + kn::MAX_SKIPPED_PAGES));
    CHECK_EQ(r.last, 1 + kn::MAX_SKIPPED_PAGES);

    kt::resetNet();
    n.page(results(450, {}));
    n.fail("cancelled");
    CHECK(!c.k.search("x", 1, r, err));
    CHECK_EQ(err, std::string("cancelled"));
}

TEST(client_quota) {
    auto& n = kt::resetNet();
    queueLogin(n);
    n.page(loansPage());
    Client c;
    kn::LoanQuota q;
    std::string err;
    CHECK(c.k.loanQuota(10, q, err));
    CHECK_EQ(q.active, 1);
    CHECK_EQ(q.limit, 10);

    kt::resetNet();
    n.page("<form class=\"login-form\">");  // the session has expired
    queueLogin(n);
    n.page(loansPage());
    CHECK(c.k.loanQuota(10, q, err));
    CHECK_EQ(q.active, 1);

    kt::resetNet();
    n.page("?");
    queueLogin(n);
    n.page("?");
    CHECK(!c.k.loanQuota(10, q, err));
    CHECK_EQ(err, std::string("cat_quota"));
    CHECK(n.answers.empty());
}

TEST(client_blocked_by_country) {
    const std::string blocked = "<title>P\xC5\x99\xC3\xADstup z va\xC5\xA1\xC3\xAD zem\xC4\x9B je blokov\xC3\xA1n / Access blocked</title>"
                                "<h1>Access from your country is blocked</h1>";
    kn::SearchResult found;
    kn::CatalogSystem system;
    bool posted = false;
    std::string err;
    {
        auto& n = kt::resetNet();
        n.answers.push_back({403, blocked, "", ""});
        Client c;
        CHECK(!c.k.search("x", 1, found, err));
        CHECK_EQ(err, std::string("cat_country"));
    }
    {
        auto& n = kt::resetNet();
        n.answers.push_back({403, blocked, "", ""});
        Client c;
        CHECK(!c.k.detect(system, err));
        CHECK_EQ(err, std::string("cat_country"));
    }
    {
        auto& n = kt::resetNet();
        n.answers.push_back({403, blocked, "", ""});
        Client c;
        CHECK(!c.k.borrow(42, posted, err));
        CHECK(!posted);
        CHECK_EQ(err, std::string("cat_country"));
        CHECK_EQ(n.count("POST", ""), 0);  // the password is not sent
    }
    {
        auto& n = kt::resetNet();  // the connection has changed between the form and the login
        n.page(FORM);
        n.answers.push_back({403, blocked, "", ""});
        Client c;
        CHECK(!c.k.borrow(42, posted, err));
        CHECK_EQ(err, std::string("cat_country"));
    }
    {
        auto& n = kt::resetNet();  // any other refusal
        n.answers.push_back({403, "<h1>Forbidden</h1>", "", ""});
        Client c;
        CHECK(!c.k.search("x", 1, found, err));
        CHECK_EQ(err, std::string("Katalog: HTTP 403"));
    }
}
