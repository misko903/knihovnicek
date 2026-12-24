// Tritius library catalogue over the network: anti-bot token, login, search, e-loan
// (port of knihovnicek.koplugin/nk_katalog.lua). One object keeps its session (cookies) between tasks;
// it is used by one background task at a time.
#pragma once
#include <atomic>
#include <string>

#include "dawinci.h"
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

    // What runs at the address, from its home page. Errors as search; "cat_captcha" is a Tritius one.
    bool detect(CatalogSystem& system, std::string& err);
    // Pages without e-books are passed over in the direction of step (1 or -1), at most MAX_SKIPPED_PAGES.
    // Errors: "cat_bot_check", "cat_captcha", "cat_country", "Katalog: HTTP <code>", curl errors, "cancelled".
    bool search(const std::string& query, int page, SearchResult& out, std::string& err, int step = 1);
    // posted becomes true once the loan request has been started (its result is unknown after a cancel).
    // Errors as search, plus "cat_bad_login", "cat_no_csrf", "cat_borrow".
    bool borrow(long long workId, bool& posted, std::string& err);
    // DaWinci only, borrow() is not for them. Logs in and reads what the reader agrees with by borrowing the book.
    // Errors as borrow.
    bool dawinciNotice(long long workId, std::string& notice, std::string& err);
    // agreed is the notice the reader has confirmed; "cat_notice" when the library shows another one now.
    // "cat_answer" when the request was sent and the answer does not say that the book is lent: message is
    // the library's text ("" if none) and the book may be lent. "cat_refused": it is not lent, message says why.
    // "cat_terms": nothing is lent yet, the reader has to agree with message first: acceptDawinciTerms.
    bool borrowDawinci(long long workId, const std::string& agreed, bool& posted, std::string& message,
                       std::string& err);
    // The reader agrees with the terms that borrowDawinci has just returned for the book: orders it, once.
    // posted and the errors as borrowDawinci, plus "cat_session" when nothing was ordered and the reader has to
    // start again.
    bool acceptDawinciTerms(long long workId, bool& posted, std::string& message, std::string& err);
    // Active e-loans of the reader and, when knownLimit < 0, the library's limit (stays -1 when the e-loan
    // page does not state it; DaWinci never does). Errors as borrow, plus "cat_quota" when the list of e-loans
    // cannot be read.
    bool loanQuota(int knownLimit, LoanQuota& out, std::string& err);

private:
    // GET that passes the anti-bot check once and follows redirects itself.
    bool get(const std::string& url, HttpResponse& r, std::string& err);
    bool post(const std::string& url, const std::string& body, HttpResponse& r, std::string& err);
    bool csrf(std::string& token, std::string& err);
    bool passBotCheck(std::string& err);
    bool login(std::string& err);
    // Catalogues of the DaWinci system (core/dawinci.h).
    bool loginDawinci(std::string& err);
    bool dawinciRecord(long long workId, std::string& html, std::string& notice, std::string& err);
    DwLoan dawinciAnswer(long long workId, const HttpResponse& r, std::string& message);  // also logs it
    bool searchDawinci(const std::string& query, int page, SearchResult& out, std::string& err);
    // The portal Knihovny.cz (core/portal.h), only searching.
    bool searchPortal(const std::string& query, int page, SearchResult& out, std::string& err);
    // Catalogues of the ARL system (core/arl.h), only searching.
    bool searchArl(const std::string& query, int page, SearchResult& out, std::string& err, int step);

    CatalogUrl url_;
    std::string user_, password_;
    Log log_;
    Http http_;
    bool loggedIn_ = false;
    // The open window with the library's terms, for acceptDawinciTerms.
    struct OpenTerms {
        long long workId = 0;
        std::string record;  // the page of the book
        DwTerms terms;
    } terms_;
    long timeout_ = 60;  // seconds per request
};

}  // namespace kn
