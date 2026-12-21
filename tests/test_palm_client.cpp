#include <ctime>

#include "fake_http.h"
#include "palm_client.h"
#include "test.h"

namespace {

const char* const RENTS = "{\"results\": [{\"palm_id\": 7, \"title\": \"A\", \"end_time\": \"2026-12-20T00:00:00Z\"}]}";

struct Palm {
    kn::Http http;
    std::shared_ptr<kn::PalmSession> session = std::make_shared<kn::PalmSession>();
    kn::PalmClient client{http, "me@x.sk", "pw", session};
    void remember(const char* token) { session->set("me@x.sk", "pw", token, std::time(nullptr)); }
};

}  // namespace

TEST(palm_login_and_loans) {
    auto& n = kt::resetNet();
    n.page("{\"token\": \"t1\"}");
    n.page(RENTS);
    Palm p;
    std::string err;
    std::vector<kn::Rent> rents;
    CHECK(p.client.login(err) && p.client.rents(rents, err));
    CHECK_EQ(rents.size(), size_t(1));
    CHECK(n.calls.back().headers.find("Authorization: Bearer t1\n") != std::string::npos);

    kn::PalmClient next(p.http, "me@x.sk", "pw", p.session);  // the login is kept for the next client
    n.calls.clear();
    CHECK(next.login(err));
    CHECK(n.calls.empty());
}

TEST(palm_refused_session_logs_in_again_once) {
    auto& n = kt::resetNet();
    Palm p;
    p.remember("old");
    n.status(401);
    n.page("{\"token\": \"new\"}");
    n.page(RENTS);
    std::string err;
    std::vector<kn::Rent> rents;
    CHECK(p.client.login(err) && p.client.rents(rents, err));
    CHECK_EQ(n.calls.size(), size_t(3));
    CHECK(n.calls.back().headers.find("Bearer new\n") != std::string::npos);

    kt::resetNet();
    n.status(401);  // a fresh login refused as well: an error, no endless logins
    CHECK(!p.client.rents(rents, err));
    CHECK_EQ(n.calls.size(), size_t(1));
}

TEST(palm_bad_login) {
    auto& n = kt::resetNet();
    n.status(401);
    Palm p;
    std::string err;
    CHECK(!p.client.login(err));
    CHECK_EQ(err, std::string("bad_login"));

    kt::resetNet();
    n.status(503);  // the server's trouble is not a bad password
    CHECK(!p.client.login(err));
    CHECK_EQ(err, std::string("Palmknihy: HTTP 503"));
}

TEST(palm_download) {
    auto& n = kt::resetNet();
    Palm p;
    p.remember("t");
    kn::Book b;
    b.palmId = 7;
    b.variantPalmId = 3;
    std::string err, name;
    CHECK(p.client.login(err));
    n.page("{\"status\": false}");
    CHECK(!p.client.download(b, "/d", name, err));
    CHECK_EQ(err, std::string("pending"));
    CHECK_EQ(n.count("DOWNLOAD", ""), 0);

    n.page("{\"status\": true, \"file\": \"https://x.cz/f?filename=kniha&url=https%3A%2F%2Fcdn.palmknihy.cz%2Fk\"}");
    n.page("");
    CHECK(p.client.download(b, "/d", name, err));
    CHECK(n.calls.front().url.find("/v3/books/file/7/3/") != std::string::npos);
    CHECK_EQ(n.calls.back().url, std::string("https://cdn.palmknihy.cz/k"));
    CHECK_EQ(n.calls.back().body, std::string("/d/kniha"));
    CHECK_EQ(name, std::string("kniha.epub"));
}

namespace {
const char* const PAGE =
    "<script type=\"application/ld+json\">{\"@type\": \"BreadcrumbList\"}</script>"
    "<script type=\"application/ld+json\">{\"name\": \"Pat a Mat\", \"description\": \"D\"}</script>"
    "<li data-cy=\"detail-formats\">\n<p>Form\xC3\xA1t</p>\n<ul class=\"x\">\n<li>pdf, epub, mobi</li>\n</ul></li>";
}  // namespace

TEST(palm_formats_from_the_book_page) {
    kn::Rent r;
    r.palmId = 408153;
    r.title = "Pat a Mat";
    kn::Http http;
    std::string formats, err;
    auto& n = kt::resetNet();
    n.page(PAGE);
    CHECK(kn::fetchFormats(http, r, formats, err));
    CHECK_EQ(formats, std::string("EPUB, PDF"));
    CHECK_EQ(n.calls.back().url, std::string("https://www.palmknihy.cz/kniha/408153"));
    CHECK_EQ(n.calls.back().headers, std::string(""));  // never the login

    r.title = "Another book";  // the number may mean something else there
    n.page(PAGE);
    CHECK(kn::fetchFormats(http, r, formats, err));
    CHECK_EQ(formats, std::string(kn::NO_FORMATS));
    n.status(404);
    CHECK(kn::fetchFormats(http, r, formats, err));
    CHECK_EQ(formats, std::string(kn::NO_FORMATS));
    n.status(503);  // asked again next time
    CHECK(!kn::fetchFormats(http, r, formats, err));
    n.fail("curl 28: Timeout");
    CHECK(!kn::fetchFormats(http, r, formats, err));
}

TEST(palm_formats_of_a_catalogue_book) {
    const std::string record = "https://kniznica.sk/zaznam/5";
    kn::Http http;
    std::string formats, err;
    auto& n = kt::resetNet();
    n.page(PAGE);
    CHECK(kn::fetchFormats(http, 408153, "", formats, err));
    CHECK_EQ(formats, std::string("EPUB, PDF"));
    CHECK_EQ(n.calls.back().url, std::string("https://www.palmknihy.cz/kniha/408153"));
    CHECK_EQ(n.calls.back().headers, std::string(""));

    n.page("<a href=\"https://www.palmknihy.cz/kniha/77\">x</a>");  // the number from the record
    n.page(PAGE);
    CHECK(kn::fetchFormats(http, 0, record, formats, err));
    CHECK_EQ(formats, std::string("EPUB, PDF"));
    CHECK_EQ(n.calls.back().url, std::string("https://www.palmknihy.cz/kniha/77"));

    n.page("<html></html>");  // a record without it: no more is asked
    CHECK(kn::fetchFormats(http, 0, record, formats, err));
    CHECK_EQ(formats, std::string(kn::NO_FORMATS));
    CHECK_EQ(n.calls.back().url, record);
    n.status(404);
    CHECK(kn::fetchFormats(http, 5, "", formats, err));
    CHECK_EQ(formats, std::string(kn::NO_FORMATS));
    n.status(503);
    CHECK(!kn::fetchFormats(http, 5, "", formats, err));
}

TEST(palm_download_again_after_a_lost_connection) {
    const char* const info = "{\"status\": true, \"file\": \"https://x.cz/f?filename=k&url=https%3A%2F%2Fcdn.palmknihy.cz%2Fk\"}";
    kn::Book b;
    b.palmId = 7;
    std::string name, err;
    int pauses = 0;
    bool go = true;
    auto pause = [&] { ++pauses; return go; };
    auto& n = kt::resetNet();
    Palm p;
    p.remember("t");
    CHECK(p.client.login(err));

    n.page(info);
    n.fail("curl 56: Recv failure");
    n.page(info);
    n.page("");
    CHECK(p.client.downloadAgain(b, "/d", pause, name, err));
    CHECK_EQ(name, std::string("k.epub"));
    CHECK_EQ(pauses, 1);

    n.fail("curl 6: x");  // twice is enough
    n.fail("curl 7: y");
    CHECK(!p.client.downloadAgain(b, "/d", pause, name, err));
    CHECK_EQ(err, std::string("curl 7: y"));
    CHECK_EQ(pauses, 2);

    n.page("{\"status\": false}");  // not a matter of the connection
    CHECK(!p.client.downloadAgain(b, "/d", pause, name, err));
    CHECK_EQ(err, std::string("pending"));
    CHECK_EQ(pauses, 2);

    go = false;  // cancelled in the pause
    n.calls.clear();
    n.fail("curl 6: x");
    CHECK(!p.client.downloadAgain(b, "/d", pause, name, err));
    CHECK_EQ(n.calls.size(), size_t(1));
}
