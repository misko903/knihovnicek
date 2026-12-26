// Application settings, stored as plain "key=value" lines (values escape \\, \n and \r).
#pragma once
#include <string>
#include <vector>

#include "arl.h"
#include "portal.h"
#include "dawinci.h"

namespace kn {

const size_t SEARCH_HISTORY_SIZE = 8;
const size_t SAVED_LIBRARIES_SIZE = 8;
const size_t FEEDBACK_ASKED_SIZE = 20;

extern const char* const DEFAULT_DIR;     // "/mnt/ext1/Knihovnicek"
extern const char* const SETTINGS_PATH;   // "/mnt/ext1/system/config/knihovnicek.cfg"
extern const char* const BOOKS_PATH;      // "/mnt/ext1/system/config/knihovnicek-books.json"

// A reader's account in Palmknihy; the e-mail tells accounts apart.
struct PalmLogin {
    std::string email, password;
    bool complete() const { return !email.empty() && !password.empty(); }
};

// An account in a library used before the chosen one: the login that belongs only to it, and the Palmknihy account
// its loans go to. One library may be there more times, with accounts of different readers.
struct SavedLibrary {
    std::string url, card, password;
    bool dawinci = false;
    PalmLogin palm;
    std::string login() const { return card.empty() ? palm.email : card; }  // what tells it from another one there
};
bool sameAccount(const SavedLibrary& a, const SavedLibrary& b);

struct Settings {
    std::string email, password, dir = DEFAULT_DIR;
    bool autoUpdate = true;         // check for a new version once a day
    long long updateChecked = 0;    // time of the last automatic check
    long long librariesChecked = 0;  // the same for the list of libraries, only when it succeeded
    long long loansUpdated = 0;      // when Palmknihy last answered with the loans; 0 = not known
    std::string updateSkip;         // version that did not start: not offered automatically
    bool desktopSort = true;        // the icon has not been put into its group of the menu yet (desktop.h)
    bool autoDownload = false;      // download new loans when the application starts
    bool autoClean = false;         // delete files of expired loans when the application starts
    std::string catUrl, catPassword;  // library catalogue; Tritius logs in with the same e-mail,
    std::string catCard;              // DaWinci with the number of the library card
    bool catDawinci = false;          // catUrl is a DaWinci one: by the list of libraries or by its page
    bool catWebOnly = false;          // KnownCatalog::webOnly of catUrl, also after it left the list
    int catLimit = -1;                // e-loans allowed at once, read from catalogue catLimitUrl; -1 unknown
    std::string catLimitUrl;
    std::vector<SavedLibrary> savedLibraries;  // without the chosen one, the last used first
    std::vector<std::string> searchHistory;  // searches in the library, the newest first
    std::vector<std::string> feedbackAsked;  // catalogues where the reader was asked whether borrowing works
    bool hasLogin() const { return !email.empty() && !password.empty(); }
    std::string catLogin() const;
    // Another catalogue: the card number and the password (often the birth number) belong to the former library
    // and must not be sent to this one. They are saved for a return, and those saved for this one come back.
    void setCatalog(const std::string& url, bool dawinci = false);
    SavedLibrary chosen() const;                 // the chosen library with its login
    void choose(SavedLibrary account);           // a saved one, or a new account; the chosen one is saved
    bool hasAccount(const SavedLibrary& account) const;  // chosen or saved
    // The chosen one or a saved one, with its login. After the chosen one another account in that library is chosen.
    void forgetLibrary(SavedLibrary account);
    // Changes the login of the Palmknihy account in use, also in the saved libraries that share it.
    void setPalmLogin(const std::string& newEmail, const std::string& newPassword);
    std::vector<PalmLogin> palmLogins() const;  // complete ones, each once, the one in use first
    // The one of that account, else the one in use (a loan of an account that is not here any more).
    PalmLogin palmLogin(const std::string& account) const;
    void forgetLogins();  // Palmknihy and all the libraries; what is chosen stays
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
    // True only the first time for this catalogue.
    bool askFeedback(const std::string& url);
    bool parse(const std::string& text);
    std::string serialize() const;
};

}  // namespace kn
