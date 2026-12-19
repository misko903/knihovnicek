// The last Palmknihy login, kept in memory only, so that a download right after the list of
// loans does not log in again.
#pragma once
#include <string>

namespace kn {

const long long PALM_SESSION_S = 600;

class PalmSession {
public:
    // The token of a login of the same account not older than PALM_SESSION_S, else "".
    std::string token(const std::string& email, const std::string& password, long long now) const;
    void set(const std::string& email, const std::string& password, const std::string& token, long long now);
    void clear() { *this = PalmSession(); }

private:
    std::string email_, password_, token_;
    long long time_ = 0;
};

}  // namespace kn
