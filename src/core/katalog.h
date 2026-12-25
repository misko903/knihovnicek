// Tritius library catalogue (katalog.tsk.sk, tritius.knihovnatrinec.cz, ...; the DaWinci one is in dawinci.h):
// everything that needs no network, ported from knihovnicek.koplugin/nk_katalog.lua.
#pragma once
#include <string>
#include <utility>
#include <vector>

namespace kn {

const int KATALOG_PAGE_SIZE = 100;
const int MAX_SKIPPED_PAGES = 5;  // pages without e-books one search passes over

struct CatalogUrl {
    std::string host;  // "https://katalog.tsk.sk" (always https, lower-case host, no trailing /)
    std::string path;  // "/library/vkmr" or "" (catalogue at the root)
    std::string code;  // "vkmr" or ""; posted as "wd" at login
    bool dawinci = false;  // found to be a DaWinci catalogue although its address does not say so (isDawinci)
    std::string text() const { return host + path; }
};

// Accepts what people type or paste: missing or http:// scheme, spaces, a trailing /, the rest of a page
// address after /library/<code>. false for anything that is not a catalogue address.
bool parseCatalogUrl(const std::string& input, CatalogUrl& out);
// A library offered in Settings (any other address can be typed). The list is assets/kniznice.json, see libraries.h.
struct KnownCatalog {
    std::string name;
    std::string url;       // as CatalogUrl::text()
    bool webOnly = false;  // behind a CAPTCHA or the like: books are borrowed on its web page, the app only downloads them
    std::string region;    // "Trnavský kraj", "Ústecký kraj"; a region's libraries are together, Slovak regions first;
                           // "" for the portal of all Czech libraries
    bool czech = false;
    std::string system;    // "tritius", "arl", "vufind", ... as in the list
    bool dawinci = false;  // the system DaWinci, also where the address does not say so
    std::string town;      // where the name has it inflected, shortened or not at all; else ""
    int eloanLimit = -1;   // e-books a reader may have at once, from the library's web page; -1 when not known
};
// The built-in list until setKnownCatalogs gives a newer one. Only for the main thread.
const std::vector<KnownCatalog>& knownCatalogs();
void setKnownCatalogs(std::vector<KnownCatalog> list);
// Name of a known catalogue, "" for any other address.
std::string catalogName(const std::string& url);
// A known catalogue that the app must not search or log in to (KnownCatalog::webOnly).
bool catalogWebOnly(const std::string& url);
// A known Czech catalogue, or another address in the .cz domain.
bool catalogCzech(const std::string& url);
// A known catalogue with the system DaWinci.
bool catalogDawinci(const std::string& url);
// KnownCatalog::eloanLimit of a known catalogue; -1 for any other address.
int catalogEloanLimit(const std::string& url);
// Regions of the known Slovak or Czech catalogues, in the order of the list.
std::vector<std::string> catalogRegions(bool czech);
// Region of a known catalogue; "" for any other address.
std::string catalogRegion(const std::string& url);
// For the main screen: the name, or the address without https:// when it is not a known one; "" when unset.
std::string catalogLabel(const std::string& url);
// Catalogue "area" holding only e-books where it is known (701 for VKMR Trenčín), otherwise -1 (all).
int ebookArea(const CatalogUrl& u);
std::string urlEncode(const std::string& s);  // unreserved characters kept, space -> %20
// A query without quotes, brackets and the like: ARL would look for them as well, for the portal they are operators.
std::string searchWords(const std::string& query);
std::string formEncode(const std::vector<std::pair<std::string, std::string>>& fields);  // space -> +
std::string searchUrl(const CatalogUrl& u, const std::string& query, int page);
// The results of a search (of e-books where the filter is known) on the web page of a known catalogue, for a web browser (KnownCatalog::webOnly). The
// catalogue itself when the query is empty or the addresses of its system are not known.
std::string webSearchUrl(const std::string& url, const std::string& query);
// _csrf token of a catalogue page (<input name="_csrf" value> or <meta name="_csrf" content>); "" when none.
std::string findCsrf(const std::string& html);
// A redirect to the anti-bot page (i-am-not-a-robot / i-am-a-robot).
bool isBotCheck(const std::string& location);
// A redirect to the CAPTCHA page (/challenge), which only a person in a web browser can pass.
enum class CatalogSystem { Tritius, Dawinci, Unknown };
CatalogSystem classifyCatalog(const std::string& homePage);
bool isCaptcha(const std::string& location);
// The refusal of a catalogue that accepts connections only from some countries.
bool isCountryBlock(long code, const std::string& page);
std::string stripQuery(const std::string& url);  // also drops ";jsessionid=..." (logs never hold the session)
// Location of a redirect as an absolute URL ("/x" -> "<host>/x").
std::string absoluteUrl(const CatalogUrl& u, const std::string& location);
// Token from the answer of /jsapi/pow/token ({"token": "<uuid>"}); "" when it is not there.
std::string parseBotToken(const std::string& json);

enum class CatResult { Ok, BadLogin, NeedLogin, BotCheck, Captcha, Unexpected };
// Answer of POST /process-login.
CatResult classifyLogin(long code, const std::string& location);
// Answer of POST <library>/request-eborrow.
CatResult classifyBorrow(long code, const std::string& location);

// HTML fragment -> text: tags become spaces, entities decoded, whitespace collapsed, trimmed.
std::string htmlText(const std::string& fragment);

struct Work {
    long long workId = 0, palmId = 0;  // palmId 0 = unknown
    std::string title, publishInfo, workType;
    std::vector<std::string> authors, keywords;  // no duplicates, page order
    bool ebook = false, audiobook = false;      // ebook: the record links to .../eborrow/...
};
struct SearchPage {
    int total = 0;  // records of the whole search (all pages)
    std::vector<Work> works;
};
SearchPage parseSearch(const std::string& html);

struct SearchResult {
    std::string query;
    int page = 1, pages = 1, total = 0;
    int first = 1, last = 1;  // pages read for this result; all but page are without e-books
    std::vector<Work> works;  // only e-books that can be borrowed
};
// Keeps borrowable e-books (no audiobooks). With one page total counts what is shown, otherwise it is the
// catalogue's count of all records.
SearchResult filterBorrowable(const SearchPage& p, const std::string& query, int page);

// Public cover image (JPEG) of a Palmknihy book; "" for an unknown book (palmId 0).
std::string coverUrl(long long palmId);
// Public page of the book on palmknihy.cz; "" for an unknown book.
std::string bookPageUrl(long long palmId);
// Description from that page (its JSON-LD data) as plain text; "" when it has none.
std::string parseDescription(const std::string& html);
// The title on that page; "" when not found.
std::string parsePageTitle(const std::string& html);
// "EPUB, PDF" from that page. MOBI only when there is nothing else: loans do not come in it. "" when not found.
std::string parseFormats(const std::string& html);
// Do the bytes start like a JPEG? (The server answers errors with JSON.)
bool isJpeg(const std::string& data);
// Size of the picture from the JPEG header; false when it is not there.
bool jpegSize(const std::string& data, int& width, int& height);
// Largest size with the proportions of width x height that fits into boxW x boxH.
void fitInto(int boxW, int boxH, int& width, int& height);

// How many e-books the reader may still borrow: limit at once (-1 unknown) and active e-loans (-1 unknown).
struct LoanQuota {
    int limit = -1;
    int active = -1;
    std::vector<long long> works;  // catalogue records (Work::workId) of the active e-loans
    bool known() const { return active >= 0; }
};
// Limit from the e-loan page <library>/eborrow/<workId> ("... maximálne 10 dokumentov naraz."); -1 when the
// page does not state it.
int parseLoanLimit(const std::string& html);
// Active e-loans on <library>/profile/borrowings/eborrowings (state "Požičané" / "Vypůjčeno" / "Borrowed");
// -1 when the html is not that list (e.g. the login page after the session expired) or when it does not list
// all loans (more pages).
// works (when given) gets their catalogue records.
int parseActiveEloans(const std::string& html, std::vector<long long>* works = nullptr);

}  // namespace kn
