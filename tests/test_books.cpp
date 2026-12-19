#include <set>

#include "books.h"
#include "test.h"

namespace {

const long long NOW = 1796119200LL;  // 2026-12-01T10:00:00Z

struct FakeFs {
    std::set<std::string> files;
    kn::Fs fs() {
        return kn::Fs{[this](const std::string& p) { return files.count(p) > 0; },
                      [this](const std::string& p) { return files.erase(p) > 0; }};
    }
};

kn::Rent rent(long long id, const char* title, const char* end) {
    kn::Rent r;
    r.palmId = id;
    r.title = title;
    r.endTime = end;
    return r;
}

const char* ACTIVE = "2026-12-20T00:00:00Z";
const char* EXPIRED = "2026-11-20T00:00:00Z";

}  // namespace

TEST(merge_adds_new) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "B", ACTIVE), rent(2, "a", ACTIVE)});
    auto v = s.visible();
    CHECK_EQ(v.size(), size_t(2));
    CHECK_EQ(v[0]->title, std::string("a"));  // sorted case-insensitively
    CHECK(v[0]->status == kn::Status::New);
}

TEST(merge_keeps_download_state) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "Old", ACTIVE)});
    s.markDownloaded(1, "x.epub", "/d");
    s.merge({rent(1, "New title", "2026-12-24T00:00:00Z")});
    auto v = s.visible();
    CHECK_EQ(v.size(), size_t(1));
    CHECK_EQ(v[0]->title, std::string("New title"));
    CHECK_EQ(v[0]->endTime, std::string("2026-12-24T00:00:00Z"));
    CHECK_EQ(v[0]->filename, std::string("x.epub"));
    CHECK_EQ(v[0]->dir, std::string("/d"));
    CHECK(v[0]->status == kn::Status::Ok);
}

TEST(merge_keeps_end_time_when_missing) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE)});
    s.merge({rent(1, "A", "")});
    CHECK_EQ(s.visible()[0]->endTime, std::string(ACTIVE));
}

TEST(merge_keeps_loans_missing_from_answer) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE), rent(2, "B", ACTIVE)});
    s.merge({rent(1, "A", ACTIVE)});
    CHECK_EQ(s.visible().size(), size_t(2));
}

TEST(to_download_skips_existing_and_expired) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE), rent(2, "B", ACTIVE), rent(3, "C", EXPIRED)});
    s.markDownloaded(1, "a.epub", "/d");
    f.files.insert("/d/a.epub");
    auto d = s.toDownload(NOW);
    CHECK_EQ(d.size(), size_t(1));
    CHECK_EQ(d[0]->palmId, 2LL);
}

TEST(to_download_redownloads_missing_file) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE)});
    s.markDownloaded(1, "a.epub", "/d");  // file not on disk
    CHECK_EQ(s.toDownload(NOW).size(), size_t(1));
}

TEST(delete_active_hides_until_expiry) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE)});
    s.markDownloaded(1, "a.epub", "/d");
    f.files.insert("/d/a.epub");
    s.deleteBook(1, NOW);
    CHECK(f.files.empty());
    CHECK_EQ(s.visible().size(), size_t(0));
    CHECK_EQ(s.toDownload(NOW).size(), size_t(0));
    s.merge({rent(1, "A", ACTIVE)});  // still in the answer: stays deleted
    CHECK_EQ(s.toDownload(NOW).size(), size_t(0));
}

TEST(delete_expired_forgets) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", EXPIRED)});
    s.deleteBook(1, NOW);
    s.merge({}, NOW);  // no longer in the answer: forgotten
    CHECK_EQ(s.save().find("\"1\""), std::string::npos);
    CHECK_EQ(s.visible().size(), size_t(0));
}

// Palmknihy keeps listing a loan for a while after it expires: a deleted one must not come back
TEST(delete_expired_stays_deleted_while_listed) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", EXPIRED)});
    s.deleteBook(1, NOW);
    s.merge({rent(1, "A", EXPIRED)}, NOW);
    CHECK_EQ(s.visible().size(), size_t(0));
}

TEST(clean_expired_stays_gone_while_listed) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", EXPIRED), rent(2, "B", ACTIVE)});
    s.cleanExpired(NOW);
    s.merge({rent(1, "A", EXPIRED), rent(2, "B", ACTIVE)}, NOW);
    CHECK_EQ(s.visible().size(), size_t(1));
    s.merge({rent(2, "B", ACTIVE)}, NOW);
    CHECK_EQ(s.save().find("\"1\""), std::string::npos);
}

TEST(clean_expired_removes_files) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", EXPIRED), rent(2, "B", ACTIVE), rent(3, "C", EXPIRED)});
    s.markDownloaded(1, "a.epub", "/d");
    s.markDownloaded(2, "b.epub", "/d");
    f.files.insert("/d/a.epub");
    f.files.insert("/d/b.epub");
    CHECK_EQ(s.cleanExpired(NOW), 1);
    CHECK_EQ(f.files.count("/d/a.epub"), size_t(0));
    CHECK_EQ(f.files.count("/d/b.epub"), size_t(1));
    CHECK_EQ(s.visible().size(), size_t(1));
}

TEST(is_expired_rules) {
    FakeFs f;
    kn::BookStore s(f.fs());
    kn::Book b;
    b.endTime = "";
    CHECK(!s.isExpired(b, NOW));
    b.endTime = "garbage";
    CHECK(!s.isExpired(b, NOW));
    b.endTime = EXPIRED;
    CHECK(s.isExpired(b, NOW));
    b.endTime = ACTIVE;
    CHECK(!s.isExpired(b, NOW));
}

TEST(file_exists_needs_filename) {
    FakeFs f;
    kn::BookStore s(f.fs());
    kn::Book b;
    b.dir = "/d";
    f.files.insert("/d/");
    CHECK(!s.fileExists(b));
}

TEST(load_garbage_is_empty) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE)});
    CHECK(!s.load("{garbage"));
    CHECK_EQ(s.visible().size(), size_t(0));
    CHECK(!s.load(""));
}

TEST(save_load_roundtrip) {
    FakeFs f;
    kn::BookStore s(f.fs());
    kn::Rent r = rent(5, "Žltý kôň \"x\"", ACTIVE);
    r.variantPalmId = 3;
    r.authors = "Jana Nová";
    s.merge({r, rent(6, "Zmazaná", ACTIVE)});
    s.markDownloaded(5, "k.epub", "/mnt/ext1/Knihovnicek");
    f.files.insert("/mnt/ext1/Knihovnicek/k.epub");
    s.deleteBook(6, NOW);
    kn::BookStore t(f.fs());
    CHECK(t.load(s.save()));
    auto v = t.visible();
    CHECK_EQ(v.size(), size_t(1));
    CHECK_EQ(v[0]->palmId, 5LL);
    CHECK_EQ(v[0]->variantPalmId, 3LL);
    CHECK_EQ(v[0]->title, std::string("Žltý kôň \"x\""));
    CHECK_EQ(v[0]->authors, std::string("Jana Nová"));
    CHECK_EQ(v[0]->endTime, std::string(ACTIVE));
    CHECK_EQ(v[0]->filename, std::string("k.epub"));
    CHECK_EQ(v[0]->dir, std::string("/mnt/ext1/Knihovnicek"));
    CHECK(v[0]->status == kn::Status::Ok);
    t.merge({rent(6, "Zmazaná", ACTIVE)});
    CHECK_EQ(t.toDownload(NOW).size(), size_t(0));  // "deleted" survived the round trip
}

TEST(deleted_loans_can_be_downloaded_again) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "b", ACTIVE), rent(2, "A", ACTIVE), rent(3, "C", EXPIRED), rent(4, "D", ACTIVE)});
    for (long long id : {1, 2, 3}) s.deleteBook(id, NOW);
    auto d = s.deletedLoans(NOW);  // not the expired one, not the one still listed
    CHECK_EQ(d.size(), size_t(2));
    CHECK_EQ(d.front()->title, std::string("A"));
    CHECK_EQ(s.toDownload(NOW).size(), size_t(1));  // never downloaded without asking
    s.markDownloaded(1, "b.epub", "/d");
    CHECK_EQ(s.deletedLoans(NOW).size(), size_t(1));
    CHECK_EQ(s.visible().size(), size_t(2));
}
