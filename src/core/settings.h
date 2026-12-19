// Application settings, stored as plain "key=value" lines (values escape \\, \n and \r).
#pragma once
#include <string>

namespace kn {

extern const char* const DEFAULT_DIR;     // "/mnt/ext1/Knihovnicek"
extern const char* const SETTINGS_PATH;   // "/mnt/ext1/system/config/knihovnicek.cfg"
extern const char* const BOOKS_PATH;      // "/mnt/ext1/system/config/knihovnicek-books.json"

struct Settings {
    std::string email, password, dir = DEFAULT_DIR;
    bool autoUpdate = true;         // check for a new version once a day
    long long updateChecked = 0;    // time of the last automatic check
    std::string updateSkip;         // version that did not start: not offered automatically
    bool autoDownload = false;      // download new loans when the application starts
    bool autoClean = false;         // delete files of expired loans when the application starts
    std::string catUrl, catPassword;  // library catalogue (Tritius); it logs in with the same e-mail
    int catLimit = -1;                // e-loans allowed at once, read from catalogue catLimitUrl; -1 unknown
    std::string catLimitUrl;
    bool hasLogin() const { return !email.empty() && !password.empty(); }
    std::string catLogin() const { return email; }
    bool hasCatLogin() const { return !catLogin().empty() && !catPassword.empty(); }
    bool parse(const std::string& text);
    std::string serialize() const;
};

}  // namespace kn
