#include "books.h"
#include "i18n.h"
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
    CHECK_EQ(kn::bookStatus(s, b, NOW), std::string("stiahnuté · do 08.12.2026"));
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
