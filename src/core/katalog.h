// Tritius library catalogue (katalog.tsk.sk, tritius.knihovnatrinec.cz, ...): everything that needs no
// network, ported from knihovnicek.koplugin/nk_katalog.lua.
#pragma once
#include <string>
#include <utility>
#include <vector>

namespace kn {

const int KATALOG_PAGE_SIZE = 100;

struct CatalogUrl {
    std::string host;  // "https://katalog.tsk.sk" (always https, lower-case host, no trailing /)
    std::string path;  // "/library/vkmr" or "" (catalogue at the root)
    std::string code;  // "vkmr" or ""; posted as "wd" at login
    std::string text() const { return host + path; }
};

// Accepts what people type or paste: missing or http:// scheme, spaces, a trailing /, the rest of a page
// address after /library/<code>. false for anything that is not a catalogue address.
bool parseCatalogUrl(const std::string& input, CatalogUrl& out);
// Catalogue "area" holding only e-books where it is known (701 for VKMR Trenčín), otherwise -1 (all).
int ebookArea(const CatalogUrl& u);
std::string urlEncode(const std::string& s);  // unreserved characters kept, space -> %20
std::string formEncode(const std::vector<std::pair<std::string, std::string>>& fields);  // space -> +
std::string searchUrl(const CatalogUrl& u, const std::string& query, int page);
// _csrf token of a catalogue page (<input name="_csrf" value> or <meta name="_csrf" content>); "" when none.
std::string findCsrf(const std::string& html);
// A redirect to the anti-bot page (i-am-not-a-robot / i-am-a-robot).
bool isBotCheck(const std::string& location);
std::string stripQuery(const std::string& url);

enum class CatResult { Ok, BadLogin, NeedLogin, BotCheck, Unexpected };
// Answer of POST /process-login.
CatResult classifyLogin(long code, const std::string& location);
// Answer of POST <library>/request-eborrow.
CatResult classifyBorrow(long code, const std::string& location);

}  // namespace kn
