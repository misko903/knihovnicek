// Palmknihy API calls (port of knihovnicek.koplugin/nk_palmknihy.lua).
#pragma once
#include <string>
#include <vector>

#include "books.h"
#include "http.h"
#include "palm.h"

namespace kn {

class PalmClient {
public:
    PalmClient(Http& http, std::string email, std::string password);
    // err "bad_login" when Palmknihy refuses the e-mail/password.
    bool login(std::string& err);
    bool rents(std::vector<Rent>& out, std::string& err);
    // Downloads the loan into dir; filename is the created file's name. err "pending" when not ready yet.
    bool download(const Book& b, const std::string& dir, std::string& filename, std::string& err);

private:
    std::vector<std::string> headers() const;
    Http& http_;
    std::string email_, password_, token_;
};

}  // namespace kn
