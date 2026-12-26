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

TEST(borrowed_again_after_clean_is_new) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", EXPIRED)}, NOW);
    s.cleanExpired(NOW);
    s.merge({rent(1, "A", ACTIVE)}, NOW);
    CHECK_EQ(s.toDownload(NOW).size(), size_t(1));
    CHECK_EQ(s.deletedLoans(NOW).size(), size_t(0));
}

// the file of the ended loan is not the one of the new loan; the download replaces it
TEST(borrowed_again_with_old_file_is_new) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", EXPIRED)}, NOW);
    s.markDownloaded(1, "a.epub", "/d");
    f.files.insert("/d/a.epub");
    s.merge({rent(1, "A", EXPIRED)}, NOW);  // the same loan: nothing changes
    CHECK(s.fileExists(*s.find(1)));
    s.merge({rent(1, "A", ACTIVE)}, NOW);
    CHECK_EQ(s.toDownload(NOW).size(), size_t(1));
    CHECK_EQ(f.files.count("/d/a.epub"), size_t(1));  // merge itself deletes nothing
    s.markDownloaded(1, "a.epub", "/d");
    CHECK_EQ(s.toDownload(NOW).size(), size_t(0));
}

TEST(extended_loan_keeps_its_state) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE), rent(2, "B", ACTIVE)}, NOW);
    s.markDownloaded(1, "a.epub", "/d");
    f.files.insert("/d/a.epub");
    s.deleteBook(2, NOW);
    s.merge({rent(1, "A", "2026-12-30T00:00:00Z"), rent(2, "B", "2026-12-30T00:00:00Z")}, NOW);
    CHECK_EQ(s.toDownload(NOW).size(), size_t(0));
    CHECK(s.fileExists(*s.find(1)));
    CHECK_EQ(s.deletedLoans(NOW).size(), size_t(1));
}

TEST(visible_sorted_by_end_expired_last) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", EXPIRED), rent(2, "B", ""), rent(3, "C", "2026-12-24T00:00:00Z"),
             rent(4, "e", "2026-12-20T01:00:00+01:00"), rent(5, "D", ACTIVE), rent(6, "F", "2026-11-25T00:00:00Z")},
            NOW);
    std::string order;
    for (kn::Book* b : s.visible(NOW)) order += b->title;
    CHECK_EQ(order, std::string("DeCBFA"));  // D and e end together; no date after the dated ones
    order.clear();
    for (kn::Book* b : s.toDownload(NOW)) order += b->title;
    CHECK_EQ(order, std::string("DeCB"));
}

TEST(same_title) {
    CHECK(kn::sameTitle("Môj rok 1985", "môj rok 1985."));
    CHECK(!kn::sameTitle("Môj rok 1985", "Môj rok 1984"));
    CHECK(!kn::sameTitle("", "..."));
}

TEST(match_loan_by_title_or_the_only_new_one) {
    kn::PendingLoan p;
    p.title = "Nová";
    p.before = {{1, ACTIVE}};
    p.known = true;
    CHECK_EQ(kn::matchLoan({rent(1, "A", ACTIVE)}, p, NOW), 0LL);
    CHECK_EQ(kn::matchLoan({rent(1, "A", ACTIVE), rent(2, "Iný názov", ACTIVE)}, p, NOW), 2LL);
    CHECK_EQ(kn::matchLoan({rent(2, "X", ACTIVE), rent(3, "nová", ACTIVE)}, p, NOW), 3LL);
    CHECK_EQ(kn::matchLoan({rent(2, "X", ACTIVE), rent(3, "Y", ACTIVE)}, p, NOW), 0LL);  // not certain
    CHECK_EQ(kn::matchLoan({rent(2, "Nová", EXPIRED)}, p, NOW), 0LL);
}

TEST(match_loan_borrowed_again_has_a_new_end) {
    kn::PendingLoan p;
    p.title = "A";
    p.before = {{1, EXPIRED}, {2, EXPIRED}};
    p.known = true;
    CHECK_EQ(kn::matchLoan({rent(1, "A", EXPIRED)}, p, NOW), 0LL);
    CHECK_EQ(kn::matchLoan({rent(1, "A", ACTIVE)}, p, NOW), 1LL);
    CHECK_EQ(kn::matchLoan({rent(2, "B", ACTIVE)}, p, NOW), 0LL);  // a changed end of another book
}

TEST(match_loan_learns_the_state_before) {
    kn::PendingLoan p;
    p.title = "Nová";
    CHECK_EQ(kn::matchLoan({rent(1, "A", ACTIVE)}, p, NOW), 0LL);
    CHECK(p.known);
    CHECK_EQ(kn::matchLoan({rent(1, "A", ACTIVE), rent(2, "B", ACTIVE)}, p, NOW), 2LL);
}

TEST(book_for_library_record) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE), rent(2, "B", ACTIVE), rent(3, "B", ACTIVE), rent(4, "C", EXPIRED)});
    s.link(2, 900, "https://k");
    kn::BookStore t(f.fs());
    CHECK(t.load(s.save()));  // the link is stored
    CHECK_EQ(t.forWork(900, "https://k", "iný", NOW)->palmId, 2LL);
    CHECK(t.forWork(900, "https://other", "iný", NOW) == nullptr);
    CHECK_EQ(t.forWork(901, "https://k", "a", NOW)->palmId, 1LL);
    CHECK_EQ(t.forWork(902, "https://k", "B", NOW)->palmId, 3LL);  // 2 belongs to another record
    CHECK(t.forWork(903, "https://k", "C", NOW) == nullptr);       // expired
    t.merge({rent(5, "A", ACTIVE)});
    CHECK(t.forWork(901, "https://k", "A", NOW) == nullptr);  // two such titles: not certain
}

TEST(formats_are_kept) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE), rent(2, "B", ACTIVE), rent(3, "C", ACTIVE)}, NOW);
    s.setFormats(1, "EPUB");
    s.setFormats(2, kn::NO_FORMATS);
    s.markDownloaded(3, "c.pdf", "/d");
    f.files.insert("/d/c.pdf");
    kn::BookStore t(f.fs());
    CHECK(t.load(s.save()));
    CHECK_EQ(t.formatsKnown().size(), size_t(3));
    t.setFormats(1, "");
    t.setFormats(1, kn::NO_FORMATS);
    t.merge({rent(1, "A", ACTIVE)}, NOW);
    CHECK_EQ(t.find(1)->formats, std::string("EPUB"));
    t.setFormats(2, "PDF");  // known from elsewhere after all
    CHECK_EQ(t.find(2)->formats, std::string("PDF"));
}

TEST(format_and_size_of_the_loan_win) {
    FakeFs f;
    kn::BookStore s(f.fs());
    kn::Rent r;
    r.palmId = 1;
    r.title = "A";
    s.merge({r});
    s.setFormats(1, "EPUB, PDF");  // from the page of the book
    r.formats = "PDF";
    r.size = 20294828;
    s.merge({r});
    s.setFormats(1, "EPUB, PDF");
    r.formats.clear();
    r.size = 0;
    s.merge({r});  // an answer without them keeps them
    kn::BookStore t(f.fs());
    CHECK(t.load(s.save()));
    CHECK_EQ(t.find(1)->formats, std::string("PDF"));
    CHECK_EQ(t.find(1)->size, 20294828LL);
}

TEST(loans_of_two_accounts) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE), rent(2, "B", EXPIRED)}, NOW);  // stored before accounts were
    s.renameAccount("", "a@b.sk");
    CHECK(!s.manyAccounts());
    s.deleteBook(2, NOW);
    s.merge({rent(3, "C", ACTIVE)}, NOW, "b@b.sk");
    CHECK(s.manyAccounts());
    CHECK(s.find(2) != nullptr);  // the first account may still list it
    kn::BookStore t(f.fs());
    CHECK(t.load(s.save()));
    CHECK_EQ(t.find(1)->account, std::string("a@b.sk"));
    CHECK_EQ(t.find(3)->account, std::string("b@b.sk"));
    CHECK_EQ(t.endTimes("b@b.sk").size(), size_t(1));
    t.merge({rent(1, "A", ACTIVE)}, NOW, "a@b.sk");
    CHECK(t.find(2) == nullptr);
    CHECK(t.find(3) != nullptr);
}

TEST(a_book_on_loan_in_two_accounts) {
    FakeFs f;
    kn::BookStore s(f.fs());
    s.merge({rent(1, "A", ACTIVE)}, NOW, "a@b.sk");
    s.merge({rent(1, "A", EXPIRED)}, NOW, "b@b.sk");
    CHECK_EQ(s.find(1)->account, std::string("a@b.sk"));
    CHECK_EQ(s.find(1)->endTime, std::string(ACTIVE));
    kn::BookStore t(f.fs());
    t.merge({rent(1, "A", EXPIRED)}, NOW, "a@b.sk");
    t.merge({rent(1, "A", ACTIVE)}, NOW, "b@b.sk");
    CHECK_EQ(t.find(1)->account, std::string("b@b.sk"));
    CHECK_EQ(t.toDownload(NOW).size(), size_t(1));
}
