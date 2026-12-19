// Tritius library catalogue over the network: anti-bot token, login, search, e-loan
// (port of knihovnicek.koplugin/nk_katalog.lua). One object keeps its session (cookies) between tasks;
// it is used by one background task at a time.
#pragma once
#include <atomic>
#include <string>

#include "http.h"
#include "katalog.h"

namespace kn {

class KatalogClient {
public:
    using Log = void (*)(const char* fmt, ...);
    KatalogClient(CatalogUrl url, std::string user, std::string password, Log log);
    KatalogClient(const KatalogClient&) = delete;
    KatalogClient& operator=(const KatalogClient&) = delete;

    // Was this client made for these settings?
    bool sameAs(const std::string& urlText, const std::string& user, const std::string& password) const;
    void setCancel(const std::atomic<bool>* cancel) { http_.setCancel(cancel); }

    // Pages without e-books are passed over in the direction of step (1 or -1), at most MAX_SKIPPED_PAGES.
    // Errors: "cat_bot_check", "cat_captcha", "Katalog: HTTP <code>", curl errors, "cancelled".
    bool search(const std::string& query, int page, SearchResult& out, std::string& err, int step = 1);
    // posted becomes true once the loan request has been started (its result is unknown after a cancel).
    // Errors as search, plus "cat_bad_login", "cat_no_csrf", "cat_borrow".
    bool borrow(long long workId, bool& posted, std::string& err);
    // Active e-loans of the reader and, when knownLimit < 0, the library's limit (stays -1 when the e-loan
    // page does not state it). Errors as borrow, plus "cat_quota" when the list of e-loans cannot be read.
    bool loanQuota(int knownLimit, LoanQuota& out, std::string& err);

private:
    // GET that passes the anti-bot check once and follows redirects itself.
    bool get(const std::string& url, HttpResponse& r, std::string& err);
    bool post(const std::string& url, const std::string& body, HttpResponse& r, std::string& err);
    bool csrf(std::string& token, std::string& err);
    bool passBotCheck(std::string& err);
    bool login(std::string& err);
    // Catalogues of the DaWinci system (core/dawinci.h): searching only.
    bool searchDawinci(const std::string& query, int page, SearchResult& out, std::string& err);

    CatalogUrl url_;
    std::string user_, password_;
    Log log_;
    Http http_;
    bool loggedIn_ = false;
    long timeout_ = 60;  // seconds per request
};

}  // namespace kn
