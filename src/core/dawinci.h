// DaWinci library catalogues (about twenty Slovak libraries): everything that needs no network.
//
// A loan is: log in (card number and password) -> GET the record -> POST the click on its button. The click
// borrows the book at once and the library may charge for it, so the reader must agree with the library's
// notice first and the click is never repeated unless the catalogue answered it with the login window.
//
// One search is: POST the form -> POST the page size (and the page) -> GET the list. The answer to the form
// is a page with a script that opens the list, or the form again when nothing was found.
// The form has one field for all words; only Mestská knižnica v Bratislave has an older one with a list of fields.
#pragma once
#include <string>
#include <vector>

#include "katalog.h"

namespace kn {

bool isDawinci(const CatalogUrl& u);  // any *.dawinci.sk, the known ones with their own domain, or u.dawinci
bool isDawinci(const std::string& url);  // CatalogUrl::text()

std::string dwFormUrl(const CatalogUrl& u);
std::string dwListUrl(const CatalogUrl& u);
// Forms to send to find e-books with the words of query; the results of all of them belong together.
// Bratislava needs two, for authors and for titles: "title OR author AND e-book" also finds printed books.
std::vector<std::string> dwSearchBodies(const CatalogUrl& u, const std::string& query);
std::string dwPageSizeBody();          // KATALOG_PAGE_SIZE records on a page
std::string dwPageBody(int page);      // go to the page

enum class DwAnswer { Found, Nothing, Unexpected };
DwAnswer classifyDwSearch(const std::string& html);  // answer to one of dwSearchBodies

// total is -1 when the html is not a list of results.
SearchPage parseDwSearch(const std::string& html);
// The same page of every search as one result, every book once.
SearchResult mergeDwPages(const std::vector<SearchPage>& found, const std::string& query, int page);

// The record's own page; only there is the link to Palmknihy (Work::palmId).
std::string dwRecordUrl(const CatalogUrl& u, long long workId);
long long parseDwPalmId(const std::string& html);  // 0 when it is not there

std::string dwLoginPageUrl(const CatalogUrl& u);
std::string dwLoginUrl(const CatalogUrl& u);
bool isDwLoginPage(const std::string& html);
std::string dwLoginBody(const std::string& loginPage, const std::string& card, const std::string& password);
bool dwLoginRefused(const std::string& html);  // answer to dwLoginBody: back to the form

// The reader's account; it opens on the printed books, but the names of its tabs have the counts.
std::string dwAccountUrl(const CatalogUrl& u);
int parseDwEloans(const std::string& html);  // from the tab of e-loans "Výpožičky ... (1)"; -1 when it is not there

// The button "borrow the e-book" on the record's page.
struct DwLoanButton {
    bool found = false;
    std::string notice;  // what the reader agrees with (a fee, a limit), "" when the library says nothing
};
DwLoanButton parseDwLoanButton(const std::string& html);
std::string dwLoanUrl(const CatalogUrl& u);
std::string dwLoanBody(const std::string& recordPage);

// Mestská knižnica v Bratislave does not lend by the click: it opens a window with the terms of Palmknihy. Ticking
// the agreement adds the button that orders the book. Recognized by its contents, so any library may have it.
struct DwTerms {
    bool found = false;
    std::string prefix;  // of the names of its fields, "fmRFframeDiv51__"
    std::string text;
};
DwTerms parseDwTerms(const std::string& answer);  // answer to dwLoanBody
std::string dwAgreeBody(const std::string& recordPage, const DwTerms& t);
bool dwCanSend(const std::string& answer, const DwTerms& t);  // answer to dwAgreeBody: the known button is there
std::string dwSendBody(const std::string& recordPage, const DwTerms& t);  // orders the book, never repeated

enum class DwLoan { Ok, NeedLogin, Refused, Unknown };
// Answer to dwLoanBody or dwSendBody. Only words about success are Ok and only the known refusal is Refused; message is the text for the reader, "" if none.
DwLoan classifyDwLoan(const std::string& body, std::string& message);

// A DaWinci library where nobody has confirmed yet that borrowing in the application works.
bool dwLoanUntested(const CatalogUrl& u);

}  // namespace kn
