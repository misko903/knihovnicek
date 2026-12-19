#include "palm_session.h"

namespace kn {

std::string PalmSession::token(const std::string& email, const std::string& password, long long now) const {
    // the clock of the reader may be set back meanwhile
    bool fresh = now >= time_ && now - time_ <= PALM_SESSION_S;
    return fresh && email == email_ && password == password_ ? token_ : std::string();
}

void PalmSession::set(const std::string& email, const std::string& password, const std::string& token, long long now) {
    email_ = email;
    password_ = password;
    token_ = token;
    time_ = now;
}

}  // namespace kn
