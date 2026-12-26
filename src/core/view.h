// Screen-independent pieces of the interface: paging of a list and texts of a loan row.
#pragma once
#include <functional>
#include <string>
#include <vector>

#include "books.h"
#include "katalog.h"

namespace kn {

// A list drawn as rows of equal height between top and bottom, page by page.
class Pager {
public:
    Pager(int top, int bottom, int rowHeight, int count);
    void setCount(int count);  // keeps the page when possible
    int perPage() const { return perPage_; }
    int pageCount() const;
    int page() const { return page_; }
    int first() const { return page_ * perPage_; }  // index of the first item on the page
    void next();
    void prev();
    bool turn(int step);  // next() or prev() by the sign of step; false on the last or first page
    // Item index under screen y, or -1.
    int itemAt(int y) const;

private:
    int top_, rowHeight_, perPage_, count_, page_ = 0;
};

// Bottom of the list area: the whole screen when all count rows fit on it, otherwise without the
// paging footer (footerHeight) that is then drawn below the list.
int pagerBottom(int top, int screenBottom, int footerHeight, int rowHeight, int count);

// "2:05"
std::string elapsedText(int seconds);
// Percent for a progress bar: received/total when the size is known, else a bar that keeps
// moving with the elapsed time but never reaches 100 (so it never looks stuck or finished).
int busyPercent(long long now, long long total, int elapsedSeconds);

// "850 kB", "12,3 MB"; "" when not known (0).
std::string sizeText(long long bytes);
// "kniha.epub" -> "EPUB"
std::string fileFormat(const std::string& filename);
// Format and size of the downloaded file, else of the loan ("EPUB 1,2 MB"), else what the book is offered in
// ("EPUB, PDF"), "" = not known.
std::string bookFormat(const BookStore& store, const Book& b);
// "2× EPUB, 1× PDF"
std::string formatCounts(const std::vector<std::string>& filenames);
// "Kniha (PDF)"; the title alone when the formats are not known.
std::string withFormats(const std::string& title, const std::string& formats);

// Under the title of a book of the library: "borrowed · EPUB, PDF · Author"; long author lists get cut, so they are last.
std::string workSubtitle(bool borrowed, const std::string& formats, const std::string& authors);

// "downloaded · until 08.12.2026 · EPUB 1.2 MB", "not downloaded · expired"...
std::string bookStatus(const BookStore& store, const Book& b, long long now);

// "naposledy 20.12.2026 10:05" (local time); "" when the time is not known (0).
std::string loansUpdatedText(long long updated);

// Visible loans that are not expired yet but end within the given number of days.
int expiringSoon(BookStore& store, long long now, int days);
// "Končí 24.12. (+1): Názov": the first of them and how many more there are; "" when there is none. The title
// is last, a narrow screen cuts only that.
std::string expiringText(BookStore& store, long long now, int days);

// Text for the user instead of a technical error ("curl 6: ...", "HTTP 502", "bad_login"...).
std::string errorText(const std::string& err);
// Was the connection lost or not made (Wi-Fi, server out of reach), so that trying again may help?
bool isConnectionError(const std::string& err);
// Errors of the library catalogue (KatalogClient); falls back to errorText.
std::string catalogErrorText(const std::string& err);
// After a failed borrow: was the loan request sent and then cut off (cancel, network), so that the loan
// may exist anyway?
bool borrowOutcomeUnknown(bool posted, const std::string& err);

// Splits text between words into pages; fits tells whether a piece fits on one page.
std::vector<std::string> splitPages(const std::string& text, const std::function<bool(const std::string&)>& fits);

// "a, b, c" (empty items skipped).
std::string joinList(const std::vector<std::string>& items);

enum class Feedback { Bug, Works, Idea };  // forms chyba.yml, funguje.yml, napad.yml in .github/ISSUE_TEMPLATE
// Address of a new GitHub issue with the reader's details filled in; empty values are left out, and so is
// everything that would not fit in a QR code.
std::string feedbackUrl(Feedback kind, const std::string& model, const std::string& firmware,
                        const std::string& version, const std::string& library = "");

// "1 kniha", "3 knihy", "5 kníh".
std::string bookCount(int n);

// "požičané 1 z 10", "požičané: 1" without a known limit, "" when nothing is known.
std::string quotaText(const LoanQuota& q);
// Line for the borrow question ("Môžete si požičať ešte 9 z 10."); "" without a known limit.
std::string quotaQuestion(const LoanQuota& q);
// "Moje výpožičky · požičané 1 z 10"; the title alone when nothing is known.
std::string withQuota(const std::string& title, const LoanQuota& q);

}  // namespace kn
