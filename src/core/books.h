// Loans known to the application (port of the "books" setting in knihovnicek.koplugin/main.lua).
#pragma once
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "palm.h"

namespace kn {

// New: not downloaded; Ok: downloaded; Deleted: removed by the user, hidden until it expires.
enum class Status { New, Ok, Deleted };

extern const char* const NO_FORMATS;  // "?"

struct Book {
    long long palmId = 0, variantPalmId = 1;
    std::string title, authors, endTime, filename, dir;
    Status status = Status::New;
    // The library record it was borrowed as (Palmknihy numbers loans differently): 0 = not known.
    long long workId = 0;
    std::string catalog;  // address of that library catalogue
    // What the loan says it is in, else what the page of the book offers: "EPUB, PDF"; "" = not asked yet,
    // NO_FORMATS = neither says.
    std::string formats;
    long long size = 0;  // bytes of the file to download, 0 = not known
    std::string account;  // e-mail of the Palmknihy account that has the loan
};

// Titles equal but for ASCII case, spaces and punctuation; an empty title equals nothing.
bool sameTitle(const std::string& a, const std::string& b);

// A book just borrowed in the catalogue that Palmknihy does not list yet.
struct PendingLoan {
    long long workId = 0;
    std::string title;
    std::map<long long, std::string> before;  // loans listed before: palmId -> end time
    bool known = false;                       // before is filled
    std::string formats;                      // see Book, from the detail of the book
};
// The palmId of the pending loan among the listed ones, 0 when it is not there (or not certain) yet.
// With an unknown "before" the first answer without the loan becomes it.
long long matchLoan(const std::vector<Rent>& rents, PendingLoan& p, long long now);

struct Fs {
    std::function<bool(const std::string&)> exists;
    std::function<bool(const std::string&)> remove;
    std::function<long long(const std::string&)> size = nullptr;  // bytes, 0 = not known
};

class BookStore {
public:
    explicit BookStore(Fs fs);
    // Replaces the state; broken JSON -> empty state and false.
    bool load(const std::string& json);
    std::string save() const;
    // Adds new loans and refreshes title, authors and end time of known ones. A deleted loan that
    // has expired (at now) and is no longer in the answer is forgotten. An expired loan with a new
    // end time was borrowed again: it becomes New, whether it was deleted or downloaded.
    // The answer is about one Palmknihy account, loans of the others stay. A book that two accounts have
    // is one loan here, the one that ends later.
    void merge(const std::vector<Rent>& rents, long long now = 0, const std::string& account = "");
    // The account has another e-mail from now on; from "" = loans stored before accounts were.
    void renameAccount(const std::string& from, const std::string& to);
    bool manyAccounts() const;  // visible loans belong to more than one
    // Not deleted; the loan that ends first is first, expired ones (at now) are last, the same end is
    // sorted by title (case-insensitive). Pointers stay valid until the next load/delete.
    std::vector<Book*> visible(long long now = 0);
    // Visible, not expired, file not on disk.
    std::vector<Book*> toDownload(long long now);
    // Deleted by the user but still on loan, sorted by title: they can be downloaded again
    // (markDownloaded brings them back to the list).
    std::vector<Book*> deletedLoans(long long now);
    // A missing or unparsable end time never counts as expired.
    bool isExpired(const Book& b, long long now) const;
    bool fileExists(const Book& b) const;
    std::string filePath(const Book& b) const;
    long long fileSize(const Book& b) const;  // 0 without a file
    // Loans whose formats need no question: answered already, or the downloaded file tells.
    std::vector<long long> formatsKnown() const;
    void setFormats(long long palmId, const std::string& formats);  // for a loan that has none yet
    Book* find(long long palmId);
    // Remembers which library record the loan belongs to.
    void link(long long palmId, long long workId, const std::string& catalog);
    // The active loan of a library record: the linked one, else the only unlinked one with that title.
    Book* forWork(long long workId, const std::string& catalog, const std::string& title, long long now);
    std::map<long long, std::string> endTimes(const std::string& account) const;  // its loans: palmId -> end time
    void markDownloaded(long long palmId, const std::string& filename, const std::string& dir);
    // Removes the file and hides the loan (Deleted) until merge forgets it.
    void deleteBook(long long palmId, long long now);
    // Removes files of expired loans and hides them; returns the number of removed files.
    int cleanExpired(long long now);

private:
    void removeFile(Book& b);
    Fs fs_;
    std::map<long long, Book> books_;
};

}  // namespace kn
