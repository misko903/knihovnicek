#include "arl.h"

#include <algorithm>
#include <cctype>

#include "util.h"

namespace kn {

namespace {

const std::string ARL = "/arl-";

// What differs between the libraries. The format is the display of records with a table that names the author,
// "" when the usual one (SHORT) has it.
struct Library {
    const char* code;  // of the address: /arl-<code>
    const char* lang;
    const char* base;  // of the records
    const char* format;
};
const Library LIBRARIES[] = {{"ruz", "sk", "ruz_un_cat", "TF_UN_CAT_FULL_RUZ"},
                             {"mal", "sk", "mal_un_cat", ""},
                             {"kjm", "cs", "kjm_us_cat", "TF_KUF_KJM"},
                             {"li", "cs", "li_us_cat", "TF_KUF_LI"},
                             {"kl", "cs", "kl_us_cat", "TF_US_U_KL"},
                             {"lir", "cs", "lir_us_cat", "TF_KUF_LIR"},  // villages near Liberec
                             {"vy-p3", "cs", "vy_us_cat-slavkov", "TF_KUF_VY"}};

Library library(const CatalogUrl& u) {
    const std::string code = u.path.substr(ARL.size());
    for (const Library& l : LIBRARIES)
        if (code == l.code) return l;
    return {"", "sk", "", ""};  // a custom address
}

std::string resultsUrl(const CatalogUrl& u) { return u.text() + "/" + library(u).lang + "/vysledky/?"; }

bool contains(const std::string& s, const char* part) { return s.find(part) != std::string::npos; }

std::string digitsAt(const std::string& s, size_t pos) {
    size_t end = pos;
    while (end < s.size() && std::isdigit(static_cast<unsigned char>(s[end]))) ++end;
    return s.substr(pos, end - pos);
}

long long numberAfter(const std::string& s, const std::string& mark, size_t from = 0) {
    size_t pos = s.find(mark, from);
    if (pos == std::string::npos) return 0;
    std::string digits = digitsAt(s, pos + mark.size());
    return digits.empty() || digits.size() > 18 ? 0 : std::stoll(digits);
}

// Text between the marks, "" when they are not there.
std::string between(const std::string& s, const std::string& open, const std::string& close) {
    size_t a = s.find(open);
    if (a == std::string::npos) return std::string();
    a += open.size();
    size_t b = s.find(close, a);
    return b == std::string::npos ? std::string() : s.substr(a, b - a);
}

void replaceAll(std::string& s, const std::string& from, const std::string& to) {
    for (size_t pos = s.find(from); pos != std::string::npos; pos = s.find(from, pos + to.size()))
        s.replace(pos, from.size(), to);
}

// The tags leave a space before the punctuation: "Lindeni , 2020 . - 72 s."
std::string cellText(const std::string& cell) {
    std::string s = htmlText(cell);
    replaceAll(s, " ,", ",");
    replaceAll(s, " .", ".");
    replaceAll(s, " : ", ": ");
    return s;
}

// "Sapkowski Andrzej 1948-" -> "Sapkowski Andrzej", "Skopová, Kamila," -> "Skopová, Kamila"
std::string withoutYears(std::string name) {
    size_t end = name.size();
    while (end > 0 && (std::isdigit(static_cast<unsigned char>(name[end - 1])) || name[end - 1] == '-')) --end;
    if (end > 0 && name[end - 1] == ' ') name.erase(end);
    name = trim(name);
    if (!name.empty() && name.back() == ',') name.pop_back();
    return name;
}

void addAuthors(const std::string& cell, std::vector<std::string>& authors) {
    if (cell.find("<a ") == std::string::npos) {  // a name without a link
        std::string name = withoutYears(cellText(cell));
        if (!name.empty()) authors.push_back(name);
        return;
    }
    const std::string mark = "field=AU";  // AU, AUK or AUP
    for (size_t pos = cell.find(mark); pos != std::string::npos; pos = cell.find(mark, pos + 1)) {
        size_t open = cell.find("\">", pos), close = cell.find("</a>", pos);
        if (open == std::string::npos || close == std::string::npos || close < open) return;
        std::string name = withoutYears(cellText(cell.substr(open + 2, close - open - 2)));
        if (!name.empty() && std::find(authors.begin(), authors.end(), name) == authors.end()) authors.push_back(name);
    }
}

// Rows <th>label</th><td>value</td>; a row without a label continues the one before.
void parseRows(const std::string& table, Work& w) {
    std::string label;
    for (size_t pos = table.find("<th scope=\"row\""); pos != std::string::npos;) {
        size_t next = table.find("<th scope=\"row\"", pos + 1);
        std::string row = table.substr(pos, next == std::string::npos ? next : next - pos);
        pos = next;
        std::string own = htmlText(between(row, ">", "</th>"));
        std::string cell = between(row, "<td>", "</td>");
        if (!own.empty()) label = own;
        if (label == "Názov" && !own.empty()) {
            w.title = cellText(cell);
        } else if ((label == "Název" || label == "Údaje o názvu") && !own.empty()) {
            // "Title / Author ; translated by ..."
            std::string t = cellText(cell);
            w.title = t.substr(0, t.find(" / "));
        } else if (label == "Vyd.údaje" || label == "Nakladatel" || label == "Nakl.údaje") {
            if (w.publishInfo.empty()) w.publishInfo = cellText(cell);
        } else if (label == "Autor" || label == "Spoluautori" || label == "Osobní jméno" ||
                   label == "Záhlaví-jméno") {
            addAuthors(cell, w.authors);
        }
    }
}

Work parseRecord(const std::string& block) {
    Work w;
    // "ruz_un_cat*0033810"
    w.workId = numberAfter(block, "*");
    parseRows(between(block, "<table", "</table>"), w);
    if (w.title.empty()) w.title = htmlText(between(between(block, "<h2", "/h2>"), "</span>", "<"));
    const std::string loan = "<li class=\"ebook ";
    for (size_t pos = block.find(loan); pos != std::string::npos; pos = block.find(loan, pos + 1)) {
        std::string item = block.substr(pos, block.find("</li>", pos) - pos);
        (contains(item, "type=eaudio") ? w.audiobook : w.ebook) = true;
    }
    if (w.ebook) w.audiobook = false;  // both: the e-book can be borrowed
    w.palmId = numberAfter(block, "palmknihy.cz/api/books/");
    w.workType = htmlText(between(block, "</a><p>", "</p>"));
    return w;
}

}  // namespace

bool isArl(const CatalogUrl& u) { return u.path.compare(0, ARL.size(), ARL) == 0; }

bool isArl(const std::string& url) {
    CatalogUrl u;
    return parseCatalogUrl(url, u) && isArl(u);
}

std::string arlSearchUrl(const CatalogUrl& u, const std::string& query) {
    const Library l = library(u);
    const std::string base = *l.base ? l.base : u.path.substr(ARL.size()) + "_un_cat";
    std::string url = resultsUrl(u) + "op=result&src=" + base + "&field=G&term=" +
                      urlEncode(searchWords(query)) + "&pagesize=" + std::to_string(KATALOG_PAGE_SIZE) +
                      "&limv_AVAIL=g";  // "Dostupnosť: e-výpožička"
    if (*l.format) url += std::string("&zf=") + l.format;
    return url;
}

std::string parseArlSet(const std::string& html) {
    // "/vysledky/?pg=2&amp;iset=1" or "/vysledky/?iset=1&amp;pg=2"
    const std::string mark = "/vysledky/?";
    for (size_t pos = html.find(mark); pos != std::string::npos; pos = html.find(mark, pos + 1)) {
        std::string link = html.substr(pos, html.find('"', pos) - pos);
        size_t set = link.find("iset=");
        if (set != std::string::npos && contains(link, "pg=")) return digitsAt(link, set + 5);
    }
    return std::string();
}

std::string arlPageUrl(const CatalogUrl& u, const std::string& set, int page) {
    return resultsUrl(u) + "pg=" + std::to_string(page) + "&iset=" + set;
}

std::string arlLoanUrl(const CatalogUrl& u, long long workId) {
    const Library l = library(u);
    if (!*l.code || workId <= 0) return u.text();
    std::string number = std::to_string(workId);
    if (number.size() < 7) number.insert(0, 7 - number.size(), '0');  // "ruz_un_cat*0033810"
    return u.text() + "/" + l.lang + "/ebook/?idx=" + l.base + "*" + number;
}

SearchPage parseArlSearch(const std::string& html) {
    SearchPage page;
    page.total = -1;
    std::string count = "Nájdených záznamov: ";
    if (html.find(count) == std::string::npos) count = "Nalezeno záznamů: ";
    if (html.find(count) == std::string::npos) return page;
    page.total = static_cast<int>(numberAfter(html, count));
    const std::string mark = "<li data-idx=\"";
    for (size_t pos = html.find(mark); pos != std::string::npos;) {
        size_t next = html.find(mark, pos + 1);
        Work w = parseRecord(html.substr(pos, next == std::string::npos ? next : next - pos));
        if (w.workId > 0) page.works.push_back(w);
        pos = next;
    }
    return page;
}

}  // namespace kn
