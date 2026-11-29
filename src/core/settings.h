// Application settings, stored as plain "key=value" lines (values escape \\, \n and \r).
#pragma once
#include <string>

namespace kn {

extern const char* const DEFAULT_DIR;     // "/mnt/ext1/Knihovnicek"
extern const char* const SETTINGS_PATH;   // "/mnt/ext1/system/config/knihovnicek.cfg"
extern const char* const BOOKS_PATH;      // "/mnt/ext1/system/config/knihovnicek-books.json"

struct Settings {
    std::string email, password, dir = DEFAULT_DIR;
    bool hasLogin() const { return !email.empty() && !password.empty(); }
    bool parse(const std::string& text);
    std::string serialize() const;
};

}  // namespace kn
