// Application settings, stored as plain "key=value" lines (values escape \\, \n and \r).
#pragma once
#include <string>
#include <vector>

#include "arl.h"
#include "portal.h"
#include "dawinci.h"

namespace kn {

const size_t SEARCH_HISTORY_SIZE = 8;

extern const char* const DEFAULT_DIR;     // "/mnt/ext1/Knihovnicek"
extern const char* const SETTINGS_PATH;   // "/mnt/ext1/system/config/knihovnicek.cfg"
extern const char* const BOOKS_PATH;      // "/mnt/ext1/system/config/knihovnicek-books.json"

struct Settings {
    std::string email, password, dir = DEFAULT_DIR;
    bool autoUpdate = true;         // check for a new version once a day
    long long updateChecked = 0;    // time of the last automatic check
    long long librariesChecked = 0;  // the same for the list of libraries, only when it succeeded
    long long loansUpdated = 0;      // when Palmknihy last answered with the loans; 0 = not known
    std::string updateSkip;         // version that did not start: not offered automatically
    bool autoDownload = false;      // download new loans when the application starts
    bool autoClean = false;         // delete files of expired loans when the application starts
    std::string catUrl, catPassword;  // library catalogue; Tritius logs in with the same e-mail,
    std::string catCard;              // DaWinci with the number of the library card
    bool catDawinci = false;          // catUrl is a DaWinci one: by the list of libraries or by its page
    bool catWebOnly = false;          // KnownCatalog::webOnly of catUrl, also after it left the list
    int catLimit = -1;                // e-loans allowed at once, read from catalogue catLimitUrl; -1 unknown
    std::string catLimitUrl;
    std::vector<std::string> searchHistory;  // searches in the library, the newest first
    bool hasLogin() const { return !email.empty() && !password.empty(); }
    std::string catLogin() const;
    // Another catalogue: the card number belongs to the former library and must not be sent to this one.
    void setCatalog(const std::string& url, bool dawinci = false);
    // Takes over what a new list of libraries says about the chosen one; true when something changed.
    bool syncCatalog();
    bool dawinci() const { return isDawinci(catalog()); }
    bool portal() const { return isPortal(catalog()); }
    // The app searches there, but cannot log in or borrow.
    bool searchOnly() const { return isArl(catalog()) || portal(); }
    CatalogUrl catalog() const;  // catUrl with what is known about it
    bool hasCatLogin() const { return !catLogin().empty() && !catPassword.empty(); }
    // Puts the query first (once, whatever its case) and drops the oldest ones.
    void rememberSearch(const std::string& query);
    bool parse(const std::string& text);
    std::string serialize() const;
};

}  // namespace kn
