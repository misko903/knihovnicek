#include "later.h"
#include "test.h"

namespace {

kn::Work work(long long id, const char* title) {
    kn::Work w;
    w.workId = id;
    w.title = title;
    return w;
}

}  // namespace

TEST(later_newest_first_and_once) {
    kn::LaterList l;
    CHECK(l.empty());
    CHECK(l.add("https://a", work(1, "A")));
    CHECK(l.add("https://a", work(2, "B")));
    CHECK(l.add("https://a", work(1, "A")));
    auto books = l.of("https://a");
    CHECK_EQ(books.size(), static_cast<size_t>(2));
    CHECK_EQ(books[0].workId, 1LL);
    CHECK_EQ(books[1].workId, 2LL);
}

TEST(later_libraries_are_separate) {
    kn::LaterList l;
    l.add("https://a", work(1, "A"));
    l.add("https://b", work(1, "B"));
    CHECK(l.has("https://a", 1));
    CHECK(!l.has("https://c", 1));
    CHECK(l.remove("https://a", 1));
    CHECK(!l.remove("https://a", 1));
    CHECK_EQ(l.of("https://a").size(), static_cast<size_t>(0));
    CHECK_EQ(l.of("https://b")[0].title, std::string("B"));
}

TEST(later_full_drops_nothing) {
    kn::LaterList l;
    for (size_t i = 1; i <= kn::LATER_SIZE; ++i) CHECK(l.add("https://a", work(static_cast<long long>(i), "X")));
    CHECK(!l.add("https://a", work(1000, "Y")));
    CHECK(l.add("https://a", work(1, "X")));  // already there: only moved
    CHECK_EQ(l.of("https://a").size(), kn::LATER_SIZE);
}

TEST(later_save_and_load) {
    kn::LaterList l, t;
    kn::Work w = work(1495838, "Môj \"rok\" 1985");
    w.palmId = 425770;
    w.authors = {"Silvia Vnenková", "Iný Autor"};
    w.publishInfo = "Bratislava, 2024";
    w.keywords = {"romány"};
    l.add("https://katalog.tsk.sk/library/vkmr", w);
    CHECK(t.load(l.save()));
    auto books = t.of("https://katalog.tsk.sk/library/vkmr");
    CHECK_EQ(books.size(), static_cast<size_t>(1));
    CHECK_EQ(books[0].workId, 1495838LL);
    CHECK_EQ(books[0].palmId, 425770LL);
    CHECK_EQ(books[0].title, w.title);
    CHECK_EQ(books[0].publishInfo, w.publishInfo);
    CHECK_EQ(books[0].authors.size(), static_cast<size_t>(2));
    CHECK_EQ(books[0].keywords[0], std::string("romány"));
    CHECK(books[0].ebook);
}

TEST(later_load_broken) {
    kn::LaterList l;
    l.add("https://a", work(1, "A"));
    CHECK(!l.load("[{\"catalog\":"));
    CHECK(l.empty());
    CHECK(l.load("[{\"catalog\":\"https://a\"},{\"work_id\":5},7,{\"catalog\":\"https://a\",\"work_id\":5}]"));
    CHECK_EQ(l.of("https://a").size(), static_cast<size_t>(1));
}
