#include "palm_client.h"

#include <utility>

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

}  // namespace

PalmClient::PalmClient(Http& http, std::string email, std::string password)
    : http_(http), email_(std::move(email)), password_(std::move(password)) {}

std::vector<std::string> PalmClient::headers() const {
    return {"Content-Type: application/json", "Accept: application/json", "Authorization: Bearer " + token_};
}

bool PalmClient::login(std::string& err) {
    HttpResponse r;
    if (!http_.request("POST", std::string(PALM_BASE) + "/users/login/",
                       {"Content-Type: application/json", "Accept: application/json"}, loginBody(email_, password_),
                       120, r, err))
        return false;
    if (r.code == 400 || r.code == 401 || r.code == 403) {
        err = "bad_login";
        return false;
    }
    return checkCode(r, err) && parseLogin(r.body, token_, err);
}

bool PalmClient::rents(std::vector<Rent>& out, std::string& err) {
    HttpResponse r;
    // the server refreshes the loans from the libraries first, which can take a while
    if (!http_.request("GET", std::string(PALM_BASE) + "/rents/?refresh", headers(), "", 300, r, err)) return false;
    return checkCode(r, err) && parseRents(r.body, out, err);
}

bool PalmClient::download(const Book& b, const std::string& dir, std::string& filename, std::string& err) {
    HttpResponse r;
    std::string url = std::string(PALM_BASE) + "/v3/books/file/" + std::to_string(b.palmId) + "/" +
                      std::to_string(b.variantPalmId > 0 ? b.variantPalmId : 1) + "/";
    if (!http_.request("GET", url, headers(), "", 60, r, err) || !checkCode(r, err)) return false;
    FileInfo fi;
    if (!parseFileInfo(r.body, b.palmId, fi, err)) return false;
    if (!fi.ready) {
        err = "pending";
        return false;
    }
    std::string ext;
    if (!http_.download(fi.url, dir + "/" + fi.baseName, 600, ext, err)) return false;
    filename = fi.baseName + ext;
    return true;
}

}  // namespace kn
