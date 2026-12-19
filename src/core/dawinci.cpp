#include "dawinci.h"

#include <algorithm>
#include <cctype>

namespace kn {

namespace {

const char* const HOST = "https://opac.mestskakniznica.sk";

bool contains(const std::string& s, const char* part) { return s.find(part) != std::string::npos; }

long long numberAt(const std::string& s, size_t pos) {
    long long n = 0;
    for (; pos < s.size() && std::isdigit(static_cast<unsigned char>(s[pos])); ++pos) n = n * 10 + (s[pos] - '0');
    return n;
}

long long numberAfter(const std::string& s, const std::string& mark) {
    size_t pos = s.find(mark);
    return pos == std::string::npos ? 0 : numberAt(s, pos + mark.size());
}

// Texts of the links whose address has the parameter ("author=", "keyWord="), no duplicates.
std::vector<std::string> links(const std::string& block, const std::string& parameter) {
    std::vector<std::string> out;
    for (size_t pos = block.find(parameter); pos != std::string::npos; pos = block.find(parameter, pos + 1)) {
        size_t gt = block.find('>', pos), end = block.find("</a>", pos);
        if (gt == std::string::npos || end == std::string::npos || end < gt) break;
        std::string t = htmlText(block.substr(gt + 1, end - gt - 1));
        if (!t.empty() && std::find(out.begin(), out.end(), t) == out.end()) out.push_back(t);
    }
    return out;
}

// "<b><i>Title</i></b> / Author : Publisher, 2021. - ISBN 978...<br />"
Work parseRecord(const std::string& block) {
    Work w;
    w.workId = numberAfter(block, "uid=");
    w.ebook = contains(block, "id=\"anEbook");
    size_t open = block.find("<b><i>"), close = block.find("</i></b>", open);
    if (open != std::string::npos && close != std::string::npos) {
        w.title = htmlText(block.substr(open, close - open));
        std::string rest = htmlText(block.substr(close, block.find("<br", close) - close));
        rest = rest.substr(0, rest.find(". - ISBN"));
        size_t colon = rest.rfind(" : ");
        if (colon != std::string::npos) w.publishInfo = rest.substr(colon + 3);
    }
    w.authors = links(block, "&amp;author=");
    w.keywords = links(block, "&amp;keyWord=");
    return w;
}

}  // namespace

bool isDawinci(const std::string& url) { return url == HOST; }
bool isDawinci(const CatalogUrl& u) { return isDawinci(u.text()); }

std::string dwFormUrl(const CatalogUrl& u) { return u.host + "/?fn=searchform"; }
std::string dwListUrl(const CatalogUrl& u) { return u.host + "/?fn=resultform"; }

std::string dwSearchBody(DwField field, const std::string& query) {
    // 13 = "Palmknihy ebooky": it needs some text, any will do
    return formEncode({{"fn", "searchform"}, {"fo", "anchSearch"}, {"fa", "performSearch"},
                       {"condCombo1", "13"}, {"srchEdit1", "*"}, {"boolCombo1", "AND"},
                       {"condCombo2", std::to_string(static_cast<int>(field))}, {"srchEdit2", query},
                       {"boolCombo2", "AND"}, {"condCombo3", "5"}, {"srchEdit3", ""}});
}

std::string dwPageSizeBody() {
    return formEncode({{"fn", "resultform"}, {"fo", "clbc"}, {"fa", ""}, {"aa", "ShowEntryAjax"},
                       {"dwcall", "ajax"}, {"clbc", std::to_string(KATALOG_PAGE_SIZE)}});
}

std::string dwPageBody(int page) {
    return formEncode({{"fn", "resultform"}, {"fo", "DWNavigator1"}, {"fa", ""},
                       {"aa", "navigator:DWNavigator1_" + std::to_string(page)}, {"dwcall", "ajax"},
                       {"clbc", std::to_string(KATALOG_PAGE_SIZE)}});
}

DwAnswer classifyDwSearch(const std::string& html) {
    if (contains(html, "location.assign(\"?fn=resultform")) return DwAnswer::Found;
    if (contains(html, "id=\"fn\" type=\"hidden\" value=\"searchform\"")) return DwAnswer::Nothing;
    return DwAnswer::Unexpected;
}

SearchPage parseDwSearch(const std::string& html) {
    SearchPage page;
    page.total = -1;
    // "Počet zobrazených / nájdených záznamov: <b>1000 / 1535</b>": only the first number can be listed
    size_t count = html.find("nájdených záznamov:");
    size_t bold = count == std::string::npos ? count : html.find("<b>", count);
    if (bold == std::string::npos) return page;
    page.total = static_cast<int>(numberAt(html, bold + 3));
    const std::string mark = "<div id=\"divChck_";
    for (size_t pos = html.find(mark); pos != std::string::npos;) {
        size_t next = html.find(mark, pos + 1);
        Work w = parseRecord(html.substr(pos, next == std::string::npos ? next : next - pos));
        if (w.workId > 0) page.works.push_back(w);
        pos = next;
    }
    return page;
}

SearchResult mergeDwPages(const SearchPage& authors, const SearchPage& titles, const std::string& query, int page) {
    SearchPage all;
    int longest = 0;
    for (const SearchPage* p : {&authors, &titles}) {
        longest = std::max(longest, p->total);
        all.total += std::max(0, p->total);
        // asked for a page after its last one the catalogue shows another page
        if ((page - 1) * KATALOG_PAGE_SIZE >= p->total) continue;
        for (const Work& w : p->works)
            if (std::none_of(all.works.begin(), all.works.end(), [&](const Work& x) { return x.workId == w.workId; }))
                all.works.push_back(w);
    }
    SearchResult r = filterBorrowable(all, query, page);
    r.pages = std::max(1, (longest + KATALOG_PAGE_SIZE - 1) / KATALOG_PAGE_SIZE);
    r.total = r.pages == 1 ? static_cast<int>(r.works.size()) : all.total;
    return r;
}

std::string dwRecordUrl(const CatalogUrl& u, long long workId) {
    return u.host + "/?fn=*recview&uid=" + std::to_string(workId) + "&pageId=resultform&full=0";
}

long long parseDwPalmId(const std::string& html) { return numberAfter(html, "palmknihy.cz/kniha/"); }

}  // namespace kn
