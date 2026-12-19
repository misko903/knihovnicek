// DaWinci library catalogue of Mestská knižnica v Bratislave: everything that needs no network.
// Only searching is supported; e-books are borrowed on the catalogue's web page.
//
// One search is: POST the form -> POST the page size (and the page) -> GET the list. The answer to the form
// is a page with a script that opens the list, or the form again when nothing was found.
#pragma once
#include <string>

#include "katalog.h"

namespace kn {

bool isDawinci(const CatalogUrl& u);
bool isDawinci(const std::string& url);  // CatalogUrl::text()

enum class DwField { Author = 3, Title = 4 };  // values of the form's field list
std::string dwFormUrl(const CatalogUrl& u);
std::string dwListUrl(const CatalogUrl& u);
// E-books whose author or title contains the words of query. The form cannot ask for both at once:
// "title OR author AND e-book" also finds printed books.
std::string dwSearchBody(DwField field, const std::string& query);
std::string dwPageSizeBody();          // KATALOG_PAGE_SIZE records on a page
std::string dwPageBody(int page);      // go to the page

enum class DwAnswer { Found, Nothing, Unexpected };
DwAnswer classifyDwSearch(const std::string& html);  // answer to dwSearchBody

// total is -1 when the html is not a list of results.
SearchPage parseDwSearch(const std::string& html);
// The same page of the author and of the title search as one result, every book once.
SearchResult mergeDwPages(const SearchPage& authors, const SearchPage& titles, const std::string& query, int page);

// The record's own page; only there is the link to Palmknihy (Work::palmId).
std::string dwRecordUrl(const CatalogUrl& u, long long workId);
long long parseDwPalmId(const std::string& html);  // 0 when it is not there

}  // namespace kn
