// ARL library catalogues (Ružinov, Malacky, Brno, Liberec, Kladno): searching only, without a network.
//
// One search is a GET; the catalogue keeps the found set in the session and gives its other pages by the
// number of the set. Borrowing in the application is not known yet: it needs a reader's login.
#pragma once
#include <string>

#include "katalog.h"

namespace kn {

bool isArl(const CatalogUrl& u);  // the address has /arl-<library>
bool isArl(const std::string& url);  // CatalogUrl::text()

// First page (KATALOG_PAGE_SIZE records) of the records with an e-loan that have all words of query.
std::string arlSearchUrl(const CatalogUrl& u, const std::string& query);
// Number of the found set, "" when the page has no links to other pages.
std::string parseArlSet(const std::string& html);
std::string arlPageUrl(const CatalogUrl& u, const std::string& set, int page);

// The page where the reader logs in and borrows the e-book, the same one as its link in the catalogue; the
// catalogue itself when the numbering of its records is not known (a custom address).
std::string arlLoanUrl(const CatalogUrl& u, long long workId);

// total is -1 when the html is not a list of results.
SearchPage parseArlSearch(const std::string& html);

}  // namespace kn
