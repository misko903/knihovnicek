// DaWinci library catalogues (about twenty Slovak libraries): everything that needs no network.
// Only searching is supported; e-books are borrowed on the catalogue's web page.
//
// One search is: POST the form -> POST the page size (and the page) -> GET the list. The answer to the form
// is a page with a script that opens the list, or the form again when nothing was found.
// The form has one field for all words; only Mestská knižnica v Bratislave has an older one with a list of fields.
#pragma once
#include <string>
#include <vector>

#include "katalog.h"

namespace kn {

bool isDawinci(const CatalogUrl& u);  // any *.dawinci.sk and the known ones with their own domain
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

}  // namespace kn
