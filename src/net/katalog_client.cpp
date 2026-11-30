#include "katalog_client.h"

#include <utility>

namespace kn {

namespace {

const long TIMEOUT = 60;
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
    if (!http_.request("GET", url_.host + "/jsapi/pow/token", {"Accept: application/json"}, "", TIMEOUT, r, err))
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
        if (!http_.request("GET", next, {}, "", TIMEOUT, r, err)) return false;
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
        next = absoluteUrl(url_, r.location);
    }
    err = httpError(r.code);
    return false;
}

bool KatalogClient::post(const std::string& url, const std::string& body, HttpResponse& r, std::string& err) {
    return http_.request("POST", url, {"Content-Type: application/x-www-form-urlencoded"}, body, TIMEOUT, r, err);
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
        default:
            err = httpError(r.code);
            return false;
    }
}

bool KatalogClient::search(const std::string& query, int page, SearchResult& out, std::string& err) {
    HttpResponse r;
    if (!get(searchUrl(url_, query, page), r, err)) return false;
    if (r.code >= 300) {
        err = httpError(r.code);
        return false;
    }
    out = filterBorrowable(parseSearch(r.body), query, page);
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
            default:
                err = "cat_borrow";
                return false;
        }
    }
    err = "cat_bad_login";
    return false;
}

}  // namespace kn
