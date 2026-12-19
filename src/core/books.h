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

struct Book {
    long long palmId = 0, variantPalmId = 1;
    std::string title, authors, endTime, filename, dir;
    Status status = Status::New;
};

struct Fs {
    std::function<bool(const std::string&)> exists;
    std::function<bool(const std::string&)> remove;
};

class BookStore {
public:
    explicit BookStore(Fs fs);
    // Replaces the state; broken JSON -> empty state and false.
    bool load(const std::string& json);
    std::string save() const;
    // Adds new loans and refreshes title, authors and end time of known ones. A deleted loan that
    // has expired (at now) and is no longer in the answer is forgotten.
    void merge(const std::vector<Rent>& rents, long long now = 0);
    // Not deleted, sorted by title (case-insensitive). Pointers stay valid until the next load/delete.
    std::vector<Book*> visible();
    // Visible, not expired, file not on disk.
    std::vector<Book*> toDownload(long long now);
    // Deleted by the user but still on loan, sorted by title: they can be downloaded again
    // (markDownloaded brings them back to the list).
    std::vector<Book*> deletedLoans(long long now);
    // A missing or unparsable end time never counts as expired.
    bool isExpired(const Book& b, long long now) const;
    bool fileExists(const Book& b) const;
    std::string filePath(const Book& b) const;
    Book* find(long long palmId);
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
