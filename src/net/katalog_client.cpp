#include "katalog_client.h"

#include <algorithm>
#include <utility>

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
    return http_.request("POST", url, {"Content-Type: application/x-www-form-urlencoded"}, body, timeout_, r, err);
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
    if (isDawinci(url_)) {  // the password never goes there
        err = "cat_borrow";
        return false;
    }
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

bool KatalogClient::search(const std::string& query, int page, SearchResult& out, std::string& err,
                           int step) {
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

bool KatalogClient::searchDawinci(const std::string& query, int page, SearchResult& out, std::string& err) {
    SearchPage found[2];
    const DwField fields[2] = {DwField::Author, DwField::Title};
    for (int i = 0; i < 2; ++i) {
        HttpResponse r;
        // the answers to the page size and the page only redraw the web page: the list is read with a GET
        std::vector<std::pair<std::string, std::string>> posts = {{dwFormUrl(url_), dwSearchBody(fields[i], query)},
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
            found[i] = parseDwSearch(r.body);
        }
        if (answer == DwAnswer::Unexpected || found[i].total < 0) {
            err = "Katalog: unexpected answer";
            return false;
        }
    }
    out = mergeDwPages(found[0], found[1], query, page);
    return true;
}

bool KatalogClient::borrow(long long workId, bool& posted, std::string& err) {
    posted = false;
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
    for (int attempt = 0; attempt < 2 && out.active < 0; ++attempt) {
        if (!loggedIn_ && !login(err)) return false;
        HttpResponse r;
        if (!get(url_.text() + "/profile/borrowings/eborrowings?s=timeStart&sd=DESC&pageSize=100", r, err)) return false;
        if (r.code >= 300) {
            err = httpError(r.code);
            return false;
        }
        out.active = parseActiveEloans(r.body, &out.works);
        if (out.active < 0) loggedIn_ = false;  // probably the login page: the session has expired
    }
    if (out.active < 0) {
        err = "cat_quota";
        return false;
    }
    out.limit = knownLimit;
    if (out.limit < 0) {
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
