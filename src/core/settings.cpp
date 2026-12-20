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

std::string Settings::catLogin() const { return dawinci() ? catCard : email; }

CatalogUrl Settings::catalog() const {
    CatalogUrl u;
    parseCatalogUrl(catUrl, u);
    u.dawinci = catDawinci;
    return u;
}

void Settings::setCatalog(const std::string& url, bool dawinci) {
    if (url != catUrl) catCard.clear();
    catUrl = url;
    catDawinci = dawinci;
    catWebOnly = catalogWebOnly(url);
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
        else if (key == "auto_download") autoDownload = value != "0";
        else if (key == "auto_clean") autoClean = value != "0";
        else if (key == "cat_url") catUrl = value;
        else if (key == "cat_pass") catPassword = value;
        else if (key == "cat_card") catCard = value;
        else if (key == "cat_dawinci") catDawinci = value == "1";
        else if (key == "cat_web_only") catWebOnly = value == "1";
        else if (key == "cat_limit") catLimit = static_cast<int>(std::strtol(value.c_str(), nullptr, 10));
        else if (key == "cat_limit_url") catLimitUrl = value;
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
    return true;
}

std::string Settings::serialize() const {
    std::string history;
    for (const auto& q : searchHistory) history += (history.empty() ? "" : "\n") + q;
    return "email=" + escape(email) + "\npassword=" + escape(password) + "\ndir=" + escape(dir) +
           "\nauto_update=" + (autoUpdate ? "1" : "0") + "\nupdate_checked=" + std::to_string(updateChecked) +
           "\nlibraries_checked=" + std::to_string(librariesChecked) +
           "\nloans_updated=" + std::to_string(loansUpdated) +
           "\nupdate_skip=" + escape(updateSkip) +
           "\nauto_download=" + (autoDownload ? "1" : "0") + "\nauto_clean=" + (autoClean ? "1" : "0") + "\ncat_url=" + escape(catUrl) +
           "\ncat_pass=" + escape(catPassword) + "\ncat_card=" + escape(catCard) + "\ncat_dawinci=" + (catDawinci ? "1" : "0") +
           "\ncat_web_only=" + (catWebOnly ? "1" : "0") + "\ncat_limit=" + std::to_string(catLimit) +
           "\ncat_limit_url=" + escape(catLimitUrl) + "\nsearch_history=" + escape(history) + "\n";
}

}  // namespace kn
