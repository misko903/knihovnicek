#include "arl.h"

#include <algorithm>
#include <cctype>

#include "util.h"

namespace kn {

namespace {

const std::string ARL = "/arl-";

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

// "Sapkowski Andrzej 1948-" -> "Sapkowski Andrzej"
std::string withoutYears(std::string name) {
    size_t end = name.size();
    while (end > 0 && (std::isdigit(static_cast<unsigned char>(name[end - 1])) || name[end - 1] == '-')) --end;
    if (end > 0 && name[end - 1] == ' ') name.erase(end);
    return trim(name);
}

void addAuthors(const std::string& cell, std::vector<std::string>& authors) {
    const std::string mark = "field=AUK";
    for (size_t pos = cell.find(mark); pos != std::string::npos; pos = cell.find(mark, pos + 1)) {
        size_t open = cell.find("\">", pos), close = cell.find("</a>", pos);
        if (open == std::string::npos || close == std::string::npos || close < open) return;
        std::string name = withoutYears(htmlText(cell.substr(open + 2, close - open - 2)));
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
        if (label == "Názov" && !own.empty()) w.title = cellText(cell);
        else if (label == "Vyd.údaje" && !own.empty()) w.publishInfo = cellText(cell);
        else if (label == "Autor" || label == "Spoluautori") addAuthors(cell, w.authors);
    }
}

Work parseRecord(const std::string& block) {
    Work w;
    // "ruz_un_cat*0033810"
    w.workId = numberAfter(block, "*");
    parseRows(between(block, "<table", "</table>"), w);
    if (w.title.empty()) w.title = htmlText(between(between(block, "<h2", "/h2>"), "</span>", "<"));
    const std::string loan = "<li class=\"ebook nav-item\">";
    for (size_t pos = block.find(loan); pos != std::string::npos; pos = block.find(loan, pos + 1)) {
        std::string item = block.substr(pos, block.find("</li>", pos) - pos);
        (contains(item, "type=eaudio") ? w.audiobook : w.ebook) = true;
    }
    if (w.ebook) w.audiobook = false;  // both: the e-book can be borrowed
    w.palmId = numberAfter(block, "palmknihy.cz/api/books/");
    w.workType = htmlText(between(block, "</a><p>", "</p>"));
    return w;
}

// Quotes, brackets and the like are not words: the catalogue would look for them as well.
std::string words(const std::string& query) {
    std::string s = query;
    for (char& c : s)
        if (std::ispunct(static_cast<unsigned char>(c)) && c != '-' && c != '\'' && c != '.') c = ' ';
    s = trim(s);
    return s.empty() ? query : s;
}

}  // namespace

bool isArl(const CatalogUrl& u) { return u.path.compare(0, ARL.size(), ARL) == 0; }

bool isArl(const std::string& url) {
    CatalogUrl u;
    return parseCatalogUrl(url, u) && isArl(u);
}

std::string arlSearchUrl(const CatalogUrl& u, const std::string& query) {
    const std::string code = u.path.substr(ARL.size());
    std::string url = u.text() + "/sk/vysledky/?op=result&src=" + code + "_un_cat&field=G&term=" +
                      urlEncode(words(query)) + "&pagesize=" + std::to_string(KATALOG_PAGE_SIZE) +
                      "&limv_AVAIL=g";                    // "Dostupnosť: e-výpožička"
    if (code == "ruz") url += "&zf=TF_UN_CAT_FULL_RUZ";  // its short records do not name the author
    return url;
}

std::string parseArlSet(const std::string& html) {
    size_t link = html.find("/vysledky/?pg=");
    size_t set = link == std::string::npos ? link : html.find("iset=", link);
    return set == std::string::npos ? std::string() : digitsAt(html, set + 5);
}

std::string arlPageUrl(const CatalogUrl& u, const std::string& set, int page) {
    return u.text() + "/sk/vysledky/?pg=" + std::to_string(page) + "&iset=" + set;
}

SearchPage parseArlSearch(const std::string& html) {
    SearchPage page;
    page.total = -1;
    const std::string count = "Nájdených záznamov: ";
    size_t found = html.find(count);
    if (found == std::string::npos) return page;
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
