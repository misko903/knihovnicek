#include "palm_client.h"

#include <chrono>
#include <ctime>
#include <utility>

#include "dawinci.h"
#include "katalog.h"
#include "view.h"

namespace kn {

namespace {

bool checkCode(const HttpResponse& r, std::string& err) {
    if (r.code >= 500) {
        err = "Palmknihy: HTTP " + std::to_string(r.code);
        return false;
    }
    if (r.code >= 300) {
        err = "HTTP " + std::to_string(r.code) + " " + r.body.substr(0, 200);
        return false;
    }
    return true;
}

double secondsSince(std::chrono::steady_clock::time_point start) {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

}  // namespace

PalmClient::PalmClient(Http& http, std::string email, std::string password,
                       std::shared_ptr<PalmSession> session, Log log)
    : http_(http), email_(std::move(email)), password_(std::move(password)), session_(std::move(session)), log_(log) {}

std::vector<std::string> PalmClient::headers() const {
    return {"Content-Type: application/json", "Accept: application/json", "Authorization: Bearer " + token_};
}

bool PalmClient::login(std::string& err) {
    token_ = session_ ? session_->token(email_, password_, std::time(nullptr)) : std::string();
    reused_ = !token_.empty();
    if (reused_ && log_) log_("palm login: reused");
    return reused_ || newLogin(err);
}

bool PalmClient::newLogin(std::string& err) {
    reused_ = false;
    if (session_) session_->clear();
    auto start = std::chrono::steady_clock::now();
    HttpResponse r;
    if (!http_.request("POST", std::string(PALM_BASE) + "/users/login/",
                       {"Content-Type: application/json", "Accept: application/json"}, loginBody(email_, password_),
                       120, r, err))
        return false;
    if (r.code == 400 || r.code == 401 || r.code == 403) {
        err = "bad_login";
        return false;
    }
    if (!checkCode(r, err) || !parseLogin(r.body, token_, err)) return false;
    if (session_) session_->set(email_, password_, token_, std::time(nullptr));
    if (log_) log_("palm login: %.1f s", secondsSince(start));
    return true;
}

bool PalmClient::get(const std::string& url, long timeoutSec, HttpResponse& r, std::string& err) {
    if (!http_.request("GET", url, headers(), "", timeoutSec, r, err)) return false;
    if (!reused_ || (r.code != 401 && r.code != 403)) return true;
    if (log_) log_("palm login refused: HTTP %ld, again", r.code);
    if (!newLogin(err)) return false;
    r = HttpResponse();
    return http_.request("GET", url, headers(), "", timeoutSec, r, err);
}

bool PalmClient::rents(std::vector<Rent>& out, std::string& err) {
    auto start = std::chrono::steady_clock::now();
    HttpResponse r;
    // the server refreshes the loans from the libraries first, which can take a while
    if (!get(std::string(PALM_BASE) + "/rents/?refresh", 300, r, err)) return false;
    if (log_) log_("palm loans: %.1f s", secondsSince(start));
    return checkCode(r, err) && parseRents(r.body, out, err);
}

bool PalmClient::download(const Book& b, const std::string& dir, std::string& filename, std::string& err) {
    auto start = std::chrono::steady_clock::now();
    HttpResponse r;
    std::string url = std::string(PALM_BASE) + "/v3/books/file/" + std::to_string(b.palmId) + "/" +
                      std::to_string(b.variantPalmId > 0 ? b.variantPalmId : 1) + "/";
    if (!get(url, 60, r, err) || !checkCode(r, err)) return false;
    FileInfo fi;
    if (!parseFileInfo(r.body, b.palmId, fi, err)) return false;
    if (!fi.ready) {
        err = "pending";
        return false;
    }
    std::string ext;
    double info = secondsSince(start);
    if (!http_.download(fi.url, dir + "/" + fi.baseName, 600, ext, err)) return false;
    filename = fi.baseName + ext;
    if (log_) log_("palm file %lld: %.1f s, of it info %.1f s", b.palmId, secondsSince(start), info);
    return true;
}

bool PalmClient::downloadAgain(const Book& b, const std::string& dir, const std::function<bool()>& pause,
                               std::string& filename, std::string& err) {
    if (download(b, dir, filename, err)) return true;
    if (!isConnectionError(err)) return false;
    if (log_) log_("palm file %lld: %s, again", b.palmId, err.c_str());
    return pause() && download(b, dir, filename, err);
}

namespace {
// A public page; a missing one (404) is an answer too.
bool publicPage(Http& http, const std::string& url, HttpResponse& r, std::string& err) {
    if (!http.request("GET", url, {}, "", 10, r, err)) return false;
    if (r.code == 200 || r.code == 404) return true;
    err = "HTTP " + std::to_string(r.code);
    return false;
}
}  // namespace

bool fetchFormats(Http& http, long long palmId, const std::string& recordUrl, std::string& formats, std::string& err) {
    formats = NO_FORMATS;
    HttpResponse r;
    if (palmId <= 0 && !recordUrl.empty()) {
        if (!publicPage(http, recordUrl, r, err)) return false;
        if (r.code == 200) palmId = parseDwPalmId(r.body);
    }
    if (palmId <= 0) return true;
    if (!publicPage(http, bookPageUrl(palmId), r, err)) return false;
    const std::string found = r.code == 200 ? parseFormats(r.body) : "";
    if (!found.empty()) formats = found;
    return true;
}

bool fetchFormats(Http& http, const Rent& rent, std::string& formats, std::string& err) {
    HttpResponse r;
    if (!publicPage(http, bookPageUrl(rent.palmId), r, err)) return false;
    formats = r.code == 200 && sameTitle(parsePageTitle(r.body), rent.title) ? parseFormats(r.body) : "";
    if (formats.empty()) formats = NO_FORMATS;
    return true;
}

}  // namespace kn
