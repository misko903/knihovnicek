#include "katalog_client.h"

#include <algorithm>
#include <utility>

#include "arl.h"
#include "portal.h"
#include "dawinci.h"

namespace kn {

namespace {

const long TIMEOUT = 60;
const long QUOTA_TIMEOUT = 15;  // the loans wait for the quota: a slow catalogue must not hold them up long
const int MAX_REDIRECTS = 5;

bool isRedirect(long code) { return code == 301 || code == 302 || code == 303 || code == 307 || code == 308; }

std::string httpError(long code) { return "Katalog: HTTP " + std::to_string(code); }

}  // namespace

KatalogClient::KatalogClient(CatalogUrl url, std::string user, std::string password, Log log)
    : url_(std::move(url)), user_(std::move(user)), password_(std::move(password)), log_(log) {
    http_.enableCookies();
    http_.setFollowRedirects(false);  // the loan result is in the redirect
}

bool KatalogClient::sameAs(const std::string& urlText, const std::string& user, const std::string& password) const {
    return url_.text() == urlText && user_ == user && password_ == password;
}

bool KatalogClient::passBotCheck(std::string& err) {
    HttpResponse r;
    if (!http_.request("GET", url_.host + "/jsapi/pow/token", {"Accept: application/json"}, "", timeout_, r, err))
        return false;
    std::string token = parseBotToken(r.body);
    if (r.code != 200 || token.empty()) {
        err = "cat_bot_check";
        return false;
    }
    http_.setCookie(url_.host.substr(8), "AuthToken", token);  // host without "https://"
    return true;
}

bool KatalogClient::get(const std::string& url, HttpResponse& r, std::string& err) {
    std::string next = url;
    bool botPassed = false;
    for (int i = 0; i <= MAX_REDIRECTS; ++i) {
        if (!http_.request("GET", next, {}, "", timeout_, r, err)) return false;
        if (isCountryBlock(r.code, r.body)) {
            err = "cat_country";
            return false;
        }
        if (!isRedirect(r.code)) return true;
        if (isBotCheck(r.location)) {
            if (botPassed) {
                err = "cat_bot_check";
                return false;
            }
            if (!passBotCheck(err)) return false;
            botPassed = true;
            next = url;  // the original page again
            continue;
        }
        if (isCaptcha(r.location)) {
            err = "cat_captcha";
            return false;
        }
        next = absoluteUrl(url_, r.location);
    }
    err = httpError(r.code);
    return false;
}

bool KatalogClient::post(const std::string& url, const std::string& body, HttpResponse& r, std::string& err) {
    if (!http_.request("POST", url, {"Content-Type: application/x-www-form-urlencoded"}, body, timeout_, r, err))
        return false;
    if (isCountryBlock(r.code, r.body)) {
        err = "cat_country";
        return false;
    }
    return true;
}

bool KatalogClient::csrf(std::string& token, std::string& err) {
    HttpResponse r;
    if (!get(url_.text() + "/", r, err)) return false;
    if (r.code >= 300) {
        err = httpError(r.code);
        return false;
    }
    token = findCsrf(r.body);
    if (token.empty()) {
        err = "cat_no_csrf";
        return false;
    }
    return true;
}

bool KatalogClient::login(std::string& err) {
    if (isArl(url_) || isPortal(url_)) {  // not known how: the password must not go to a page made up for Tritius
        err = "cat_borrow";
        return false;
    }
    if (isDawinci(url_)) return loginDawinci(err);
    std::string token;
    if (!csrf(token, err)) return false;
    // the form posts to /process-login at the site root, the library goes in "wd"
    HttpResponse r;
    if (!post(url_.host + "/process-login",
              formEncode({{"wd", url_.code}, {"target_url", ""}, {"username", user_}, {"password", password_},
                          {"_csrf", token}}),
              r, err))
        return false;
    if (log_) log_("catalog login: HTTP %ld -> %s", r.code, stripQuery(r.location).c_str());
    switch (classifyLogin(r.code, r.location)) {
        case CatResult::Ok:
            loggedIn_ = true;
            return true;
        case CatResult::BadLogin:
            err = "cat_bad_login";
            return false;
        case CatResult::BotCheck:
            err = "cat_bot_check";
            return false;
        case CatResult::Captcha:
            err = "cat_captcha";
            return false;
        default:
            err = httpError(r.code);
            return false;
    }
}

bool KatalogClient::detect(CatalogSystem& system, std::string& err) {
    HttpResponse r;
    system = CatalogSystem::Unknown;
    if (!get(url_.text() + "/", r, err)) return false;
    if (r.code != 200) {
        err = httpError(r.code);
        return false;
    }
    system = classifyCatalog(r.body);
    if (log_)
        log_("catalog system of %s: %s", url_.text().c_str(),
             system == CatalogSystem::Dawinci ? "DaWinci" : system == CatalogSystem::Tritius ? "Tritius" : "unknown");
    return true;
}

bool KatalogClient::search(const std::string& query, int page, SearchResult& out, std::string& err,
                           int step) {
    if (isPortal(url_)) return searchPortal(query, page, out, err);
    if (isArl(url_)) return searchArl(query, page, out, err, step);
    if (isDawinci(url_)) return searchDawinci(query, page, out, err);
    const int start = page;
    for (int skipped = 0;; ++skipped, page += step) {
        HttpResponse r;
        if (!get(searchUrl(url_, query, page), r, err)) return false;
        if (r.code >= 300) {
            err = httpError(r.code);
            return false;
        }
        out = filterBorrowable(parseSearch(r.body), query, page);
        out.first = std::min(start, page);
        out.last = std::max(start, page);
        bool more = step < 0 ? page > 1 : page < out.pages;
        if (!out.works.empty() || !more || skipped >= MAX_SKIPPED_PAGES) return true;
    }
}

bool KatalogClient::searchPortal(const std::string& query, int page, SearchResult& out, std::string& err) {
    HttpResponse r;
    if (!get(portalSearchUrl(url_, query, page), r, err)) return false;
    if (r.code != 200) {
        err = httpError(r.code);
        return false;
    }
    SearchPage found = parsePortalSearch(r.body);
    if (found.total < 0) {
        err = "Katalog: unexpected answer";
        return false;
    }
    out = filterBorrowable(found, query, page);
    return true;
}

bool KatalogClient::searchArl(const std::string& query, int page, SearchResult& out, std::string& err, int step) {
    const int start = page;
    std::string url = arlSearchUrl(url_, query), set;
    int shown = 1;  // the search itself always answers with the first page
    for (int skipped = 0;;) {
        HttpResponse r;
        if (!get(url, r, err)) return false;
        if (r.code != 200) {
            err = httpError(r.code);
            return false;
        }
        SearchPage found = parseArlSearch(r.body);
        if (found.total < 0) {
            err = "Katalog: unexpected answer";
            return false;
        }
        if (set.empty()) set = parseArlSet(r.body);
        out = filterBorrowable(found, query, shown);
        if (shown == page || set.empty() || page > out.pages) {
            out.first = std::min(start, shown);
            out.last = std::max(start, shown);
            bool more = step < 0 ? page > 1 : page < out.pages;
            if (!out.works.empty() || !more || set.empty() || skipped >= MAX_SKIPPED_PAGES) return true;
            page += step;
            ++skipped;
        }
        shown = page;
        url = arlPageUrl(url_, set, page);
    }
}

bool KatalogClient::searchDawinci(const std::string& query, int page, SearchResult& out, std::string& err) {
    std::vector<SearchPage> found;
    for (const std::string& form : dwSearchBodies(url_, query)) {
        HttpResponse r;
        // the answers to the page size and the page only redraw the web page: the list is read with a GET
        std::vector<std::pair<std::string, std::string>> posts = {{dwFormUrl(url_), form},
                                                                  {dwListUrl(url_), dwPageSizeBody()}};
        if (page > 1) posts.push_back({dwListUrl(url_), dwPageBody(page)});
        DwAnswer answer = DwAnswer::Found;
        for (size_t p = 0; p < posts.size() && answer == DwAnswer::Found; ++p) {
            if (!post(posts[p].first, posts[p].second, r, err)) return false;
            if (r.code != 200) {
                err = httpError(r.code);
                return false;
            }
            if (p == 0) answer = classifyDwSearch(r.body);
        }
        if (answer == DwAnswer::Nothing) continue;
        if (answer == DwAnswer::Found) {
            if (!get(dwListUrl(url_), r, err)) return false;
            if (r.code != 200) {
                err = httpError(r.code);
                return false;
            }
            found.push_back(parseDwSearch(r.body));
        }
        if (answer == DwAnswer::Unexpected || found.back().total < 0) {
            err = "Katalog: unexpected answer";
            return false;
        }
    }
    out = mergeDwPages(found, query, page);
    return true;
}

bool KatalogClient::loginDawinci(std::string& err) {
    HttpResponse r;
    if (!get(dwLoginPageUrl(url_), r, err)) return false;
    if (r.code != 200 || !isDwLoginPage(r.body)) {
        err = r.code != 200 ? httpError(r.code) : "Katalog: no login form";
        return false;
    }
    if (!post(dwLoginUrl(url_), dwLoginBody(r.body, user_, password_), r, err)) return false;
    bool refused = dwLoginRefused(r.body);
    if (log_) log_("catalog login: HTTP %ld%s", r.code, refused ? ", refused" : "");
    if (refused) {
        err = "cat_bad_login";
        return false;
    }
    if (r.code != 200 && !isRedirect(r.code)) {
        err = httpError(r.code);
        return false;
    }
    loggedIn_ = true;  // the answer to a loan shows the login window when this is wrong
    return true;
}

bool KatalogClient::dawinciRecord(long long workId, std::string& html, std::string& notice, std::string& err) {
    HttpResponse r;
    if (!get(dwRecordUrl(url_, workId), r, err)) return false;
    if (r.code != 200) {
        err = httpError(r.code);
        return false;
    }
    DwLoanButton button = parseDwLoanButton(r.body);
    if (!button.found) {
        if (log_) log_("catalog record %lld: no loan button", workId);
        err = "cat_borrow";
        return false;
    }
    html = r.body;
    notice = button.notice;
    return true;
}

bool KatalogClient::dawinciNotice(long long workId, std::string& notice, std::string& err) {
    std::string html;
    return (loggedIn_ || login(err)) && dawinciRecord(workId, html, notice, err);
}

DwLoan KatalogClient::dawinciAnswer(long long workId, const HttpResponse& r, std::string& message) {
    message.clear();
    DwLoan result = r.code == 200 ? classifyDwLoan(r.body, message) : DwLoan::Unknown;
    const char* name = result == DwLoan::Ok ? "ok" : result == DwLoan::NeedLogin ? "login"
                       : result == DwLoan::Refused ? "refused"
                       : r.code == 200 && parseDwTerms(r.body).found ? "terms" : "unknown";
    if (log_)
        log_("catalog borrow %lld: HTTP %ld, %d bytes, %s: %s", workId, r.code, static_cast<int>(r.body.size()), name,
             message.c_str());
    return result;
}

bool KatalogClient::acceptDawinciTerms(long long workId, bool& posted, std::string& message, std::string& err) {
    posted = false;
    message.clear();
    const OpenTerms open = terms_;
    terms_ = OpenTerms();  // an agreement is good for one order
    if (!loggedIn_ || !open.terms.found || open.workId != workId) {
        err = "cat_session";
        return false;
    }
    HttpResponse r;
    if (!post(dwLoanUrl(url_), dwAgreeBody(open.record, open.terms), r, err)) return false;
    if (r.code != 200) {
        err = httpError(r.code);
        return false;
    }
    DwLoan result;
    if (dwCanSend(r.body, open.terms)) {
        posted = true;
        if (!post(dwLoanUrl(url_), dwSendBody(open.record, open.terms), r, err)) return false;
        result = dawinciAnswer(workId, r, message);
    } else {
        result = dawinciAnswer(workId, r, message);
        if (result != DwLoan::NeedLogin) result = DwLoan::Refused;  // not ordered, whatever it says
    }
    if (result == DwLoan::Ok) return true;
    if (result == DwLoan::Unknown) {
        err = "cat_answer";
        return false;
    }
    posted = false;
    if (result == DwLoan::NeedLogin) loggedIn_ = false;
    err = result == DwLoan::NeedLogin ? "cat_session" : "cat_refused";
    return false;
}

bool KatalogClient::borrowDawinci(long long workId, const std::string& agreed, bool& posted, std::string& message,
                                  std::string& err) {
    posted = false;
    message.clear();
    terms_ = OpenTerms();
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!loggedIn_ && !login(err)) return false;
        std::string html, notice;
        if (!dawinciRecord(workId, html, notice, err)) return false;
        if (notice != agreed) {
            err = "cat_notice";
            return false;
        }
        HttpResponse r;
        posted = true;
        if (!post(dwLoanUrl(url_), dwLoanBody(html), r, err)) return false;
        DwLoan result = dawinciAnswer(workId, r, message);
        DwTerms terms = r.code == 200 ? parseDwTerms(r.body) : DwTerms();
        if (terms.found && result != DwLoan::NeedLogin && result != DwLoan::Refused) {
            posted = false;  // the click has only opened the window
            message = terms.text;
            terms_.workId = workId;
            terms_.record = html;
            terms_.terms = terms;
            err = "cat_terms";
            return false;
        }
        if (result == DwLoan::Ok) return true;
        if (result == DwLoan::Refused) {
            posted = false;
            err = "cat_refused";
            return false;
        }
        if (result == DwLoan::Unknown) {
            err = "cat_answer";
            return false;
        }
        loggedIn_ = false;  // not logged in, so nothing was borrowed: log in once more and try again
        posted = false;
    }
    err = "cat_bad_login";
    return false;
}

bool KatalogClient::borrow(long long workId, bool& posted, std::string& err) {
    posted = false;
    if (isDawinci(url_)) {  // the reader has to agree with the library's notice: borrowDawinci
        err = "cat_borrow";
        return false;
    }
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!loggedIn_ && !login(err)) return false;
        std::string token;
        if (!csrf(token, err)) return false;
        HttpResponse r;
        posted = true;
        if (!post(url_.text() + "/request-eborrow",
                  formEncode({{"workId", std::to_string(workId)}, {"providerId", "-1"}, {"agree", "on"},
                              {"_csrf", token}}),
                  r, err))
            return false;
        if (log_) log_("catalog borrow %lld: HTTP %ld -> %s", workId, r.code, stripQuery(r.location).c_str());
        switch (classifyBorrow(r.code, r.location)) {
            case CatResult::Ok:
                return true;
            case CatResult::NeedLogin:
                loggedIn_ = false;  // the session has expired: log in once more and try again
                posted = false;
                continue;
            case CatResult::BotCheck:
                err = "cat_bot_check";
                return false;
            case CatResult::Captcha:
                err = "cat_captcha";
                return false;
            default:
                err = "cat_borrow";
                return false;
        }
    }
    err = "cat_bad_login";
    return false;
}

bool KatalogClient::loanQuota(int knownLimit, LoanQuota& out, std::string& err) {
    struct ShortTimeout {
        long& t;
        explicit ShortTimeout(long& v) : t(v) { t = QUOTA_TIMEOUT; }
        ~ShortTimeout() { t = TIMEOUT; }
    } shortTimeout(timeout_);
    out = LoanQuota();
    const bool dawinci = isDawinci(url_);  // its account states only the count
    for (int attempt = 0; attempt < 2 && out.active < 0; ++attempt) {
        if (!loggedIn_ && !login(err)) return false;
        HttpResponse r;
        if (!get(dawinci ? dwAccountUrl(url_)
                         : url_.text() + "/profile/borrowings/eborrowings?s=timeStart&sd=DESC&pageSize=100", r, err))
            return false;
        if (r.code >= 300) {
            err = httpError(r.code);
            return false;
        }
        out.active = dawinci ? parseDwEloans(r.body) : parseActiveEloans(r.body, &out.works);
        if (dawinci && out.active < 0 && !isDwLoginPage(r.body)) break;  // no such tab: a new login would not help
        if (out.active < 0) loggedIn_ = false;  // probably the login page: the session has expired
    }
    if (out.active < 0) {
        err = "cat_quota";
        return false;
    }
    out.limit = knownLimit;
    if (out.limit < 0 && !dawinci) {
        // the limit is written on the e-loan page of any e-book
        HttpResponse r;
        if (!get(searchUrl(url_, "*", 1), r, err)) return false;
        long long workId = 0;
        for (const Work& w : parseSearch(r.body).works)
            if (w.ebook && !workId) workId = w.workId;
        if (workId && get(url_.text() + "/eborrow/" + std::to_string(workId), r, err) && r.code < 300)
            out.limit = parseLoanLimit(r.body);
    }
    if (log_) log_("catalog quota: active %d, limit %d", out.active, out.limit);
    return true;
}

}  // namespace kn
