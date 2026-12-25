#include <vector>

#include "books.h"
#include "i18n.h"
#include "qr.h"
#include "test.h"
#include "view.h"

namespace {
const long long NOW = 1796119200LL;  // 2026-12-01T10:00:00Z
kn::Fs noFiles() {
    return kn::Fs{[](const std::string&) { return false; }, [](const std::string&) { return false; }};
}
kn::Fs allFiles() {
    return kn::Fs{[](const std::string&) { return true; }, [](const std::string&) { return true; }};
}
}  // namespace

TEST(pager_counts) {
    kn::Pager p(100, 1000, 100, 0);  // rows from y=100 to 1000, 100 px each -> 9 per page
    CHECK_EQ(p.perPage(), 9);
    p.setCount(20);
    CHECK_EQ(p.pageCount(), 3);
    p.setCount(0);
    CHECK_EQ(p.pageCount(), 1);
}

TEST(pager_row_at) {
    kn::Pager p(100, 1000, 100, 20);
    CHECK_EQ(p.itemAt(99), -1);
    CHECK_EQ(p.itemAt(100), 0);
    CHECK_EQ(p.itemAt(350), 2);
    p.next();
    CHECK_EQ(p.itemAt(150), 9);
    p.next();
    CHECK_EQ(p.itemAt(150), 18);
    CHECK_EQ(p.itemAt(250), 19);
    CHECK_EQ(p.itemAt(350), -1);  // past the last item on the last page
    p.next();                     // stays on the last page
    CHECK_EQ(p.page(), 2);
    p.prev();
    p.prev();
    p.prev();
    CHECK_EQ(p.page(), 0);
}

TEST(pager_says_whether_the_page_changed) {
    kn::Pager p(0, 900, 100, 20);  // 3 pages
    CHECK(!p.turn(-1));
    CHECK(p.turn(1));
    CHECK(p.turn(1));
    CHECK(!p.turn(1));
    CHECK_EQ(p.page(), 2);
    CHECK(p.turn(-1));
    CHECK_EQ(p.page(), 1);
    kn::Pager one(0, 900, 100, 3);
    CHECK(!one.turn(1));
}

TEST(pager_first_and_clamp) {
    kn::Pager p(0, 900, 100, 20);
    p.next();
    p.next();
    CHECK_EQ(p.first(), 18);
    p.setCount(5);  // the list shrank: page clamps
    CHECK_EQ(p.page(), 0);
    CHECK_EQ(p.first(), 0);
}

TEST(book_status_new) {
    kn::setLang("sk");
    kn::BookStore s(noFiles());
    kn::Book b;
    b.endTime = "2026-12-08T08:11:34Z";
    CHECK_EQ(kn::bookStatus(s, b, NOW), std::string("nestiahnuté · do 08.12.2026"));
}

TEST(book_status_downloaded) {
    kn::setLang("sk");
    kn::BookStore s(allFiles());
    kn::Book b;
    b.filename = "a.epub";
    b.dir = "/d";
    b.endTime = "2026-12-08T08:11:34Z";
    CHECK_EQ(kn::bookStatus(s, b, NOW), std::string("stiahnuté · do 08.12.2026 · EPUB"));
    kn::Fs sized = allFiles();
    sized.size = [](const std::string&) { return 1258291LL; };
    CHECK_EQ(kn::bookStatus(kn::BookStore(sized), b, NOW), std::string("stiahnuté · do 08.12.2026 · EPUB 1,2 MB"));
}

TEST(book_status_expired_no_date) {
    kn::setLang("en");
    kn::BookStore s(noFiles());
    kn::Book b;
    b.endTime = "2026-11-08T08:11:34Z";
    CHECK_EQ(kn::bookStatus(s, b, NOW), std::string("not downloaded · expired"));
    b.endTime = "";
    CHECK_EQ(kn::bookStatus(s, b, NOW), std::string("not downloaded"));
}

TEST(loans_updated_text) {
    kn::setLang("sk");
    CHECK_EQ(kn::loansUpdatedText(0), std::string(""));  // not known: no date from 1970
    std::string text = kn::loansUpdatedText(NOW);
    // the day and the hour depend on the time zone
    CHECK(text.find("naposledy ") == 0);
    CHECK(text.find(".12.2026 ") != std::string::npos || text.find(".11.2026 ") != std::string::npos);
    CHECK_EQ(text.size(), std::string("naposledy 01.12.2026 10:00").size());
}

TEST(elapsed_text) {
    CHECK_EQ(kn::elapsedText(0), std::string("0:00"));
    CHECK_EQ(kn::elapsedText(23), std::string("0:23"));
    CHECK_EQ(kn::elapsedText(125), std::string("2:05"));
}

TEST(busy_percent_known_size) {
    CHECK_EQ(kn::busyPercent(50, 200, 3), 25);
    CHECK_EQ(kn::busyPercent(200, 200, 3), 100);
}

TEST(busy_percent_unknown_size_moves_but_never_finishes) {
    int a = kn::busyPercent(0, 0, 0), b = kn::busyPercent(0, 0, 10), c = kn::busyPercent(0, 0, 60),
        d = kn::busyPercent(0, 0, 3600);
    CHECK_EQ(a, 0);
    CHECK(b > a);
    CHECK(c > b);
    CHECK(d < 100);
    CHECK(d >= 90);
}

TEST(expiring_soon_counts_active_loans_ending_within_days) {
    kn::BookStore s(noFiles());
    std::vector<kn::Rent> rents(4);
    rents[0].palmId = 1;
    rents[0].endTime = "2026-12-02T09:00:00Z";  // in 23 h
    rents[1].palmId = 2;
    rents[1].endTime = "2026-12-04T09:00:00Z";  // in ~3 days
    rents[2].palmId = 3;
    rents[2].endTime = "2026-12-20T09:00:00Z";  // later
    rents[3].palmId = 4;
    rents[3].endTime = "2026-11-30T09:00:00Z";  // already expired
    s.merge(rents);
    CHECK_EQ(kn::expiringSoon(s, NOW, 3), 2);
    CHECK_EQ(kn::expiringSoon(s, NOW, 1), 1);
    s.deleteBook(1, NOW);  // deleted by the user: not counted
    CHECK_EQ(kn::expiringSoon(s, NOW, 1), 0);
}

TEST(expiring_text_names_the_first_loan) {
    kn::setLang("sk");
    kn::BookStore s(noFiles());
    CHECK_EQ(kn::expiringText(s, NOW, 3), std::string(""));
    std::vector<kn::Rent> rents(4);
    rents[0].palmId = 1;
    rents[0].title = "A neskôr";
    rents[0].endTime = "2026-12-04T09:00:00Z";
    rents[1].palmId = 2;
    rents[1].title = "Z skôr";
    rents[1].endTime = "2026-12-02T09:00:00Z";
    rents[2].palmId = 3;
    rents[2].title = "Prepadnutá";
    rents[2].endTime = "2026-11-30T09:00:00Z";
    rents[3].palmId = 4;
    rents[3].title = "Bez dátumu";
    s.merge(rents);
    CHECK_EQ(kn::expiringText(s, NOW, 3), std::string("Končí 02.12. (+1): Z skôr"));
    CHECK_EQ(kn::expiringText(s, NOW, 1), std::string("Končí 02.12.: Z skôr"));
    s.deleteBook(2, NOW);
    CHECK_EQ(kn::expiringText(s, NOW, 1), std::string(""));
    CHECK_EQ(kn::expiringText(s, NOW, 3), std::string("Končí 04.12.: A neskôr"));
}

TEST(error_text_is_friendly) {
    kn::setLang("en");
    CHECK_EQ(kn::errorText("bad_login"), std::string(kn::T("bad_login")));
    CHECK_EQ(kn::errorText("curl 28: Timeout was reached"), std::string(kn::T("timeout")));
    CHECK_EQ(kn::errorText("curl 6: Couldn't resolve host name"), std::string(kn::T("err_no_server")));
    CHECK_EQ(kn::errorText("curl 7: Couldn't connect to server"), std::string(kn::T("err_no_server")));
    CHECK_EQ(kn::errorText("curl 60: SSL peer certificate (CA: system)"), std::string(kn::T("err_tls")));
    CHECK_EQ(kn::errorText("curl 23: Failed writing received data"), std::string(kn::T("err_storage")));
    CHECK_EQ(kn::errorText("cannot write /x.part: No space left"), std::string(kn::T("err_storage")));
    CHECK_EQ(kn::errorText("Palmknihy: HTTP 502"), std::string(kn::T("err_server")));
    CHECK_EQ(kn::errorText("HTTP 503 <html>"), std::string(kn::T("err_server")));
    CHECK_EQ(kn::errorText("Palmknihy: invalid answer"), std::string(kn::T("err_server")));
    CHECK_EQ(kn::errorText("pending"), std::string(kn::T("pending")));
    CHECK_EQ(kn::errorText("something odd"), std::string("Error: something odd"));
}

TEST(catalog_error_text) {
    kn::setLang("sk");
    CHECK_EQ(kn::catalogErrorText("cat_bad_login"), std::string(kn::T("bad_cat_login")));
    CHECK_EQ(kn::catalogErrorText("cat_bot_check"), std::string(kn::T("err_bot_check")));
    CHECK_EQ(kn::catalogErrorText("cat_captcha"), std::string(kn::T("err_captcha")));
    CHECK_EQ(kn::catalogErrorText("cat_country"), std::string(kn::T("err_country")));
    CHECK_EQ(kn::catalogErrorText("cat_borrow"), std::string(kn::T("err_borrow")));
    CHECK_EQ(kn::catalogErrorText("cat_no_csrf"), std::string(kn::T("err_catalog")));
    CHECK_EQ(kn::catalogErrorText("Katalog: HTTP 500"), std::string(kn::T("err_catalog")));
    CHECK_EQ(kn::catalogErrorText("curl 6: Could not resolve host"), std::string(kn::T("err_no_catalog")));
    CHECK_EQ(kn::catalogErrorText("curl 28: Timeout"), std::string(kn::T("timeout")));
    CHECK(kn::T("err_catalog") != std::string("err_catalog"));
}

TEST(borrow_outcome_unknown) {
    CHECK(kn::borrowOutcomeUnknown(true, "cancelled"));
    CHECK(kn::borrowOutcomeUnknown(true, "curl 28: Timeout was reached"));
    CHECK(kn::borrowOutcomeUnknown(true, "curl 56: Recv failure"));
    CHECK(!kn::borrowOutcomeUnknown(false, "cancelled"));
    CHECK(!kn::borrowOutcomeUnknown(false, "curl 6: Could not resolve host"));
    CHECK(!kn::borrowOutcomeUnknown(true, "cat_borrow"));
    CHECK(!kn::borrowOutcomeUnknown(true, "cat_bad_login"));
}

TEST(pager_bottom_skips_footer_when_all_rows_fit) {
    // rows from y=100, 125 px each; screen ends at 1000; the paging footer is 90 px
    CHECK_EQ(kn::pagerBottom(100, 1000, 90, 125, 7), 1000);  // 7 rows fit in 900 px: no footer
    CHECK_EQ(kn::pagerBottom(100, 1000, 90, 125, 8), 910);   // 8 rows: pages, footer reserved
    CHECK_EQ(kn::pagerBottom(100, 1000, 90, 125, 0), 1000);
    kn::Pager p(100, kn::pagerBottom(100, 1000, 90, 125, 7), 125, 7);
    CHECK_EQ(p.pageCount(), 1);
}

TEST(quota_text) {
    kn::setLang("sk");
    kn::LoanQuota q;
    CHECK_EQ(kn::quotaText(q), std::string(""));
    q.active = 1;
    CHECK_EQ(kn::quotaText(q), std::string("požičané: 1"));
    CHECK_EQ(kn::quotaQuestion(q), std::string(""));
    q.limit = 10;
    CHECK_EQ(kn::quotaText(q), std::string("požičané 1 z 10"));
    CHECK_EQ(kn::quotaQuestion(q), std::string("Môžete si požičať ešte 9 z 10."));
}

TEST(quota_text_never_negative) {
    kn::setLang("sk");
    kn::LoanQuota q;
    q.limit = 2;
    q.active = 3;
    CHECK_EQ(kn::quotaText(q), std::string("požičané 3 z 2"));
    CHECK_EQ(kn::quotaQuestion(q), std::string("Môžete si požičať ešte 0 z 2."));
}

TEST(title_with_quota) {
    kn::setLang("sk");
    kn::LoanQuota q;
    CHECK_EQ(kn::withQuota("Moje výpožičky", q), std::string("Moje výpožičky"));
    q.limit = 10;
    q.active = 1;
    CHECK_EQ(kn::withQuota("Moje výpožičky", q), std::string("Moje výpožičky · požičané 1 z 10"));
}

TEST(join_list) {
    CHECK_EQ(kn::joinList({"romány", "", "e-knihy"}), std::string("romány, e-knihy"));
    CHECK_EQ(kn::joinList({}), std::string(""));
}

TEST(split_pages) {
    auto fits = [](const std::string& s) { return s.size() <= 9; };
    auto p = kn::splitPages("jeden dva tri styri", fits);
    CHECK_EQ(kn::joinList(p), std::string("jeden dva, tri styri"));
    CHECK_EQ(kn::splitPages("kratky", fits).size(), static_cast<size_t>(1));
    CHECK_EQ(kn::splitPages("", fits).size(), static_cast<size_t>(0));
    // a word longer than a page still gets its own page
    CHECK_EQ(kn::splitPages("a neskutocnedlhe b", fits).size(), static_cast<size_t>(3));
}

TEST(book_count) {
    kn::setLang("sk");
    CHECK_EQ(kn::bookCount(1), std::string("1 kniha"));
    CHECK_EQ(kn::bookCount(4), std::string("4 knihy"));
    CHECK_EQ(kn::bookCount(5), std::string("5 kníh"));
    CHECK_EQ(kn::bookCount(22), std::string("22 kníh"));
    kn::setLang("en");
    CHECK_EQ(kn::bookCount(2), std::string("2 books"));
    kn::setLang("sk");
}

TEST(error_text_libraries) {  // not the text about an update of the application
    kn::setLang("sk");
    CHECK_EQ(kn::errorText("bad libraries"), std::string(kn::T("err_libraries")));
    CHECK(kn::errorText("bad libraries") != "err_libraries");
}

TEST(book_format_before_and_after_download) {
    kn::setLang("sk");
    kn::Book b;
    b.formats = "EPUB, PDF";
    CHECK_EQ(kn::bookFormat(kn::BookStore(noFiles()), b), std::string("EPUB, PDF"));
    b.filename = "a.b.pdf";
    b.dir = "/d";
    CHECK_EQ(kn::bookFormat(kn::BookStore(allFiles()), b), std::string("PDF"));  // the file tells
    b.formats = kn::NO_FORMATS;
    CHECK_EQ(kn::bookFormat(kn::BookStore(noFiles()), b), std::string(""));
    CHECK_EQ(kn::withFormats("A", b.formats), std::string("A"));
    CHECK_EQ(kn::withFormats("A", "PDF"), std::string("A (PDF)"));
    CHECK_EQ(kn::formatCounts({"a.pdf", "b.epub", "c.epub"}), std::string("2× EPUB, 1× PDF"));
}

TEST(size_text) {
    kn::setLang("sk");
    CHECK_EQ(kn::sizeText(0), std::string(""));
    CHECK_EQ(kn::sizeText(1), std::string("1 kB"));
    CHECK_EQ(kn::sizeText(850 * 1024), std::string("850 kB"));
    CHECK_EQ(kn::sizeText(1024 * 1024), std::string("1,0 MB"));
    CHECK_EQ(kn::sizeText(12897485), std::string("12,3 MB"));
    kn::setLang("en");
    CHECK_EQ(kn::sizeText(12897485), std::string("12.3 MB"));
    kn::setLang("sk");
}

TEST(connection_errors) {
    kn::setLang("sk");
    for (const char* e : {"curl 6: x", "curl 7: x", "curl 18: x", "curl 28: x", "curl 35: x", "curl 52: x", "curl 55: x", "curl 56: x"})
        CHECK(kn::isConnectionError(e));
    // trying again would not help: full storage, certificates, the server's answers, the reader's wish
    for (const char* e : {"curl 23: x", "curl 60: x", "cannot write /x", "pending", "cancelled", "bad_login", "HTTP 404", ""})
        CHECK(!kn::isConnectionError(e));
    CHECK_EQ(kn::errorText("curl 18: x"), std::string(kn::T("err_no_server")));
    CHECK_EQ(kn::errorText("curl 35: x"), std::string(kn::T("err_tls")));
}

TEST(work_subtitle) {
    kn::setLang("sk");
    CHECK_EQ(kn::workSubtitle(false, "", ""), std::string(""));
    CHECK_EQ(kn::workSubtitle(false, "", "A. Autor"), std::string("A. Autor"));
    CHECK_EQ(kn::workSubtitle(false, kn::NO_FORMATS, "A. Autor"), std::string("A. Autor"));
    CHECK_EQ(kn::workSubtitle(false, "EPUB, PDF", "A. Autor"), std::string("EPUB, PDF · A. Autor"));
    CHECK_EQ(kn::workSubtitle(false, "PDF", ""), std::string("PDF"));
    CHECK_EQ(kn::workSubtitle(true, "PDF", "A. Autor"), kn::T("borrowed_mark") + std::string(" · PDF · A. Autor"));
}

TEST(book_format_with_the_size_of_the_loan) {
    kn::setLang("sk");
    kn::Book b;
    b.formats = "PDF";
    b.size = 20294828;
    CHECK_EQ(kn::bookFormat(kn::BookStore(noFiles()), b), std::string("PDF 19,4 MB"));
}

TEST(feedback_url) {
    const std::string issues = "https://github.com/misko903/knihovnicek/issues/new?template=";
    CHECK_EQ(kn::feedbackUrl(kn::Feedback::Bug, "PB634", "U634.6.10.3425", "dev-f5fc8ea"),
             issues + "chyba.yml&model=PB634&firmware=U634.6.10.3425&version=dev-f5fc8ea");
    CHECK_EQ(kn::feedbackUrl(kn::Feedback::Idea, "PB634", "U634.6.10.3425", "1.2"),
             issues + "napad.yml&model=PB634&version=1.2");
    CHECK_EQ(kn::feedbackUrl(kn::Feedback::Works, "PB634", "U634.6.10.3425", "1.2"),
             issues + "funguje.yml&model=PB634&firmware=U634.6.10.3425&version=1.2");
    CHECK_EQ(kn::feedbackUrl(kn::Feedback::Works, "PB634", "U634.6.10.3425", "1.2", "Kni\u017enica"),
             issues + "funguje.yml&model=PB634&firmware=U634.6.10.3425&version=1.2&library=Kni%C5%BEnica");
    // the library is worth more than the firmware when both do not fit
    const std::string name(100, 'k');
    CHECK_EQ(kn::feedbackUrl(kn::Feedback::Works, "PB634", "U634.6.10.3425", "1.2", name),
             issues + "funguje.yml&model=PB634&version=1.2&library=" + name);
    // odd characters are encoded, unknown values left out
    CHECK_EQ(kn::feedbackUrl(kn::Feedback::Bug, "Verse Pro & co", "", "1.2"),
             issues + "chyba.yml&model=Verse%20Pro%20%26%20co&version=1.2");
    // never longer than a QR code holds: the reader's details give way to the form itself
    const std::string longer(300, 'x');
    CHECK_EQ(kn::feedbackUrl(kn::Feedback::Bug, longer, longer, "1.2"), issues + "chyba.yml");
    CHECK(kn::feedbackUrl(kn::Feedback::Bug, "PB634", longer.substr(0, 60), "dev-f5fc8ea").size() <= kn::QR_MAX_BYTES);
}
