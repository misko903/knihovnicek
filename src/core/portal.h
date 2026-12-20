// Knihovny.cz, the common portal of Czech libraries: searching only, without a network.
//
// It is asked through its public API (https://www.knihovny.cz/api), not through its web pages, which are behind
// a robot check. Its records of e-books carry the number of the book at Palmknihy. The book is borrowed from the
// reader's own library, so the app neither logs in nor borrows here.
#pragma once
#include <string>

#include "katalog.h"

namespace kn {

extern const char* const PORTAL_URL;  // its address in knownCatalogs()
bool isPortal(const CatalogUrl& u);

// E-books of Palmknihy that some library lends, KATALOG_PAGE_SIZE on a page.
std::string portalSearchUrl(const CatalogUrl& u, const std::string& query, int page);
// total is -1 when the answer is not a list of results.
SearchPage parsePortalSearch(const std::string& json);
// Web page of the book, where the reader chooses the library.
std::string portalRecordUrl(const CatalogUrl& u, long long palmId);

}  // namespace kn
