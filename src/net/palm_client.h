// Palmknihy API calls (port of knihovnicek.koplugin/nk_palmknihy.lua).
#pragma once
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "books.h"
#include "http.h"
#include "palm.h"
#include "palm_session.h"

namespace kn {

class PalmClient {
public:
    using Log = void (*)(const char* fmt, ...);
    // session (optional) keeps the login for the next client; log (optional) gets the times of the requests.
    PalmClient(Http& http, std::string email, std::string password, std::shared_ptr<PalmSession> session = nullptr,
               Log log = nullptr);
    // Takes the login from the session when there is one; should Palmknihy refuse it later, the
    // request logs in and is repeated once.
    // err "bad_login" when Palmknihy refuses the e-mail/password.
    bool login(std::string& err);
    bool rents(std::vector<Rent>& out, std::string& err);
    // Downloads the loan into dir; filename is the created file's name. err "pending" when not ready yet.
    bool download(const Book& b, const std::string& dir, std::string& filename, std::string& err);
    // The same, tried once more when the connection is lost; pause comes in between, false from it = give up.
    bool downloadAgain(const Book& b, const std::string& dir, const std::function<bool()>& pause,
                       std::string& filename, std::string& err);

private:
    bool newLogin(std::string& err);
    bool get(const std::string& url, long timeoutSec, HttpResponse& r, std::string& err);
    std::vector<std::string> headers() const;
    Http& http_;
    std::string email_, password_, token_;
    std::shared_ptr<PalmSession> session_;
    Log log_;
    bool reused_ = false;  // token_ comes from the session
};

// Formats the loan is offered in, from the public page of the book (no login is sent). NO_FORMATS when there is
// no such page, it is about another book, or does not say; false when the answer did not come.
bool fetchFormats(Http& http, const Rent& r, std::string& formats, std::string& err);
// The same for a book of a library catalogue. recordUrl: where its Palmknihy number is found when palmId is 0
// (DaWinci).
bool fetchFormats(Http& http, long long palmId, const std::string& recordUrl, std::string& formats, std::string& err);

}  // namespace kn
