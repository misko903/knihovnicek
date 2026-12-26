#include "settings.h"

#include <algorithm>
#include <cstdlib>
#include <sstream>

#include "util.h"

namespace kn {

const char* const DEFAULT_DIR = "/mnt/ext1/Knihovnicek";
const char* const SETTINGS_PATH = "/mnt/ext1/system/config/knihovnicek.cfg";
const char* const BOOKS_PATH = "/mnt/ext1/system/config/knihovnicek-books.json";

namespace {

std::string escape(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else out += c;
    }
    return out;
}

std::string unescape(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '\\' && i + 1 < s.size()) {
            char n = s[++i];
            out += n == 'n' ? '\n' : n == 'r' ? '\r' : n;
        } else {
            out += s[i];
        }
    }
    return out;
}

}  // namespace

bool sameAccount(const SavedLibrary& a, const SavedLibrary& b) {
    return a.url == b.url && a.card == b.card && toLower(a.palm.email) == toLower(b.palm.email);
}

std::string Settings::catLogin() const { return dawinci() ? catCard : email; }

CatalogUrl Settings::catalog() const {
    CatalogUrl u;
    parseCatalogUrl(catUrl, u);
    u.dawinci = catDawinci;
    return u;
}

void Settings::setCatalog(const std::string& url, bool dawinci) {
    if (url != catUrl) {
        // one chosen by mistake, without a login, is not worth keeping
        const bool keep = !catUrl.empty() && (!catCard.empty() || !catPassword.empty() || searchOnly() || catWebOnly);
        const SavedLibrary former = chosen();
        SavedLibrary next;
        auto& list = savedLibraries;
        const auto saved = std::find_if(list.begin(), list.end(), [&url](const SavedLibrary& l) { return l.url == url; });
        if (saved != list.end()) {  // with more accounts there the last used one
            next = *saved;
            list.erase(saved);
        }
        if (keep) list.insert(list.begin(), former);
        if (list.size() > SAVED_LIBRARIES_SIZE) list.resize(SAVED_LIBRARIES_SIZE);
        catCard = next.card;
        catPassword = next.password;
        if (!next.palm.email.empty()) {
            email = next.palm.email;
            password = next.palm.password;
        }
    }
    catUrl = url;
    catDawinci = dawinci;
    catWebOnly = catalogWebOnly(url);
}

SavedLibrary Settings::chosen() const { return {catUrl, catCard, catPassword, catDawinci, {email, password}}; }

bool Settings::hasAccount(const SavedLibrary& account) const {
    return sameAccount(chosen(), account) ||
           std::any_of(savedLibraries.begin(), savedLibraries.end(),
                       [&account](const SavedLibrary& l) { return sameAccount(l, account); });
}

void Settings::choose(SavedLibrary account) {
    if (sameAccount(chosen(), account)) return;
    auto& list = savedLibraries;
    // first in the list, so setCatalog() takes this one of the accounts in the library
    list.erase(std::remove_if(list.begin(), list.end(),
                              [&account](const SavedLibrary& l) { return sameAccount(l, account); }),
               list.end());
    list.insert(list.begin(), account);
    if (account.url == catUrl) {
        list.insert(list.begin() + 1, chosen());
        catUrl.clear();
    }
    setCatalog(account.url, account.dawinci);
}

void Settings::forgetLibrary(SavedLibrary account) {
    auto& list = savedLibraries;
    if (!sameAccount(chosen(), account)) {
        list.erase(std::remove_if(list.begin(), list.end(),
                                  [&account](const SavedLibrary& l) { return sameAccount(l, account); }),
                   list.end());
        return;
    }
    const std::string url = catUrl;
    const bool dawinciThere = catDawinci;
    catUrl.clear();
    catCard.clear();
    catPassword.clear();
    catDawinci = catWebOnly = false;
    if (std::any_of(list.begin(), list.end(), [&url](const SavedLibrary& l) { return l.url == url; }))
        setCatalog(url, dawinciThere);
}

void Settings::setPalmLogin(const std::string& newEmail, const std::string& newPassword) {
    for (SavedLibrary& l : savedLibraries)
        if (toLower(l.palm.email) == toLower(email)) l.palm = {newEmail, newPassword};
    email = newEmail;
    password = newPassword;
}

std::vector<PalmLogin> Settings::palmLogins() const {
    std::vector<PalmLogin> out;
    auto add = [&out](const PalmLogin& p) {
        for (const PalmLogin& o : out)
            if (toLower(o.email) == toLower(p.email)) return;
        if (p.complete()) out.push_back(p);
    };
    add({email, password});
    for (const SavedLibrary& l : savedLibraries) add(l.palm);
    return out;
}

PalmLogin Settings::palmLogin(const std::string& account) const {
    for (const PalmLogin& p : palmLogins())
        if (toLower(p.email) == toLower(account)) return p;
    return {email, password};
}

void Settings::forgetLogins() {
    email.clear();
    password.clear();
    catCard.clear();
    catPassword.clear();
    savedLibraries.clear();
    feedbackAsked.clear();
}

bool Settings::syncCatalog() {
    if (catalogName(catUrl).empty()) return false;
    const bool nowDawinci = catalogDawinci(catUrl), nowWebOnly = catalogWebOnly(catUrl);
    if (nowDawinci == catDawinci && nowWebOnly == catWebOnly) return false;
    catDawinci = nowDawinci;
    catWebOnly = nowWebOnly;
    return true;
}

void Settings::rememberSearch(const std::string& query) {
    std::string q = trim(query), key = toLower(q);
    if (q.empty()) return;
    auto& h = searchHistory;
    h.erase(std::remove_if(h.begin(), h.end(), [&key](const std::string& s) { return toLower(s) == key; }), h.end());
    h.insert(h.begin(), q);
    if (h.size() > SEARCH_HISTORY_SIZE) h.resize(SEARCH_HISTORY_SIZE);
}

bool Settings::askFeedback(const std::string& url) {
    auto& asked = feedbackAsked;
    if (url.empty() || std::find(asked.begin(), asked.end(), url) != asked.end()) return false;
    asked.insert(asked.begin(), url);
    if (asked.size() > FEEDBACK_ASKED_SIZE) asked.resize(FEEDBACK_ASKED_SIZE);
    return true;
}

bool Settings::parse(const std::string& text) {
    *this = Settings();
    std::istringstream in(text);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq), value = unescape(line.substr(eq + 1));
        if (key == "email") email = value;
        else if (key == "password") password = value;
        else if (key == "dir" && !value.empty()) dir = value;
        else if (key == "auto_update") autoUpdate = value != "0";
        else if (key == "desktop_sort") desktopSort = value != "0";
        else if (key == "auto_download") autoDownload = value != "0";
        else if (key == "auto_clean") autoClean = value != "0";
        else if (key == "cat_url") catUrl = value;
        else if (key == "cat_pass") catPassword = value;
        else if (key == "cat_card") catCard = value;
        else if (key == "cat_dawinci") catDawinci = value == "1";
        else if (key == "cat_web_only") catWebOnly = value == "1";
        else if (key == "cat_limit") catLimit = static_cast<int>(std::strtol(value.c_str(), nullptr, 10));
        else if (key == "cat_limit_url") catLimitUrl = value;
        else if (key == "saved_library") {  // one line for each: the fields, escaped, on lines of their own
            std::istringstream fields(value);
            std::string f[6];  // the last two since 0.8.1
            for (std::string& field : f) std::getline(fields, field);
            SavedLibrary l{unescape(f[0]), unescape(f[1]), unescape(f[2]), f[3] == "1", {unescape(f[4]), unescape(f[5])}};
            if (!l.url.empty() && savedLibraries.size() < SAVED_LIBRARIES_SIZE) savedLibraries.push_back(l);
        }
        else if (key == "feedback_asked") {
            if (!value.empty() && feedbackAsked.size() < FEEDBACK_ASKED_SIZE) feedbackAsked.push_back(value);
        }
        else if (key == "search_history") {
            std::istringstream items(value);
            std::string q;
            while (std::getline(items, q) && searchHistory.size() < SEARCH_HISTORY_SIZE)
                if (!q.empty()) searchHistory.push_back(q);
        }
        else if (key == "update_skip") updateSkip = value;
        else if (key == "libraries_checked") librariesChecked = std::strtoll(value.c_str(), nullptr, 10);
        else if (key == "loans_updated") loansUpdated = std::strtoll(value.c_str(), nullptr, 10);
        else if (key == "update_checked") updateChecked = std::strtoll(value.c_str(), nullptr, 10);
    }
    for (SavedLibrary& l : savedLibraries)  // from a version with one Palmknihy account for all libraries
        if (l.palm.email.empty()) l.palm = {email, password};
    return true;
}

std::string Settings::serialize() const {
    std::string history;
    for (const auto& q : searchHistory) history += (history.empty() ? "" : "\n") + q;
    std::string saved;
    for (const SavedLibrary& l : savedLibraries)
        saved += "saved_library=" + escape(escape(l.url) + "\n" + escape(l.card) + "\n" + escape(l.password) + "\n" +
                                           (l.dawinci ? "1" : "0") + "\n" + escape(l.palm.email) + "\n" +
                                           escape(l.palm.password)) + "\n";
    for (const std::string& url : feedbackAsked) saved += "feedback_asked=" + escape(url) + "\n";
    return saved + "email=" + escape(email) + "\npassword=" + escape(password) + "\ndir=" + escape(dir) +
           "\nauto_update=" + (autoUpdate ? "1" : "0") + "\nupdate_checked=" + std::to_string(updateChecked) +
           "\nlibraries_checked=" + std::to_string(librariesChecked) +
           "\nloans_updated=" + std::to_string(loansUpdated) +
           "\nupdate_skip=" + escape(updateSkip) +
           "\ndesktop_sort=" + (desktopSort ? "1" : "0") +
           "\nauto_download=" + (autoDownload ? "1" : "0") + "\nauto_clean=" + (autoClean ? "1" : "0") + "\ncat_url=" + escape(catUrl) +
           "\ncat_pass=" + escape(catPassword) + "\ncat_card=" + escape(catCard) + "\ncat_dawinci=" + (catDawinci ? "1" : "0") +
           "\ncat_web_only=" + (catWebOnly ? "1" : "0") + "\ncat_limit=" + std::to_string(catLimit) +
           "\ncat_limit_url=" + escape(catLimitUrl) + "\nsearch_history=" + escape(history) + "\n";
}

}  // namespace kn
