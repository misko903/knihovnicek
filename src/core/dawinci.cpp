#include "dawinci.h"

#include <algorithm>
#include <cctype>
#include <iterator>

namespace kn {

namespace {

const char* const BRATISLAVA = "https://opac.mestskakniznica.sk";
const char* const OWN_DOMAINS[] = {BRATISLAVA,
                                   "https://opac.kbnm.sk",
                                   "https://catalog.kskls.sk",
                                   "https://opac.kmh.sk",
                                   "https://katalog.hnk-vk.sk",
                                   "https://katalog.kjkk.sk"};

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

// Text after the title, in one of three layouts (Bratislava, Prešov, Trnava):
//   <b><i>Title</i></b> / Author : Publisher, 2021. - ISBN 978...<br />
//   <i><b>Title</b></i> / Author. Publisher, 2021. - ISBN 978...<br />
//   <a ...><b>Title</b></a><br /><a ...>Author</a><br /><br />2021, Publisher, language<br />
void parsePublisher(const std::string& after, Work& w) {
    std::string line = htmlText(after.substr(0, after.find("<br")));
    if (line.empty()) {
        // the first line that is not a link
        size_t pos = after.find("<br");
        for (int i = 0; i < 4 && pos != std::string::npos; ++i) {
            size_t next = after.find("<br", pos + 1);
            std::string part = after.substr(pos, next == std::string::npos ? next : next - pos);
            if (!contains(part, "<a ")) w.publishInfo = htmlText(part);
            if (!w.publishInfo.empty()) return;
            pos = next;
        }
        return;
    }
    line = line.substr(0, line.find(". - ISBN"));
    size_t colon = line.rfind(" : ");
    if (colon != std::string::npos) {
        w.publishInfo = line.substr(colon + 3);
        return;
    }
    size_t dot = line.rfind(". ");
    if (dot == std::string::npos) return;
    w.publishInfo = line.substr(dot + 2);
    // the links have the names the other way round ("Maria Remarque Erich")
    if (line.compare(0, 2, "/ ") == 0 && dot > 2) w.authors = {line.substr(2, dot - 2)};
}

Work parseRecord(const std::string& block) {
    Work w;
    w.workId = numberAfter(block, "uid=");
    w.ebook = contains(block, "id=\"anEbook");
    w.authors = links(block, "&amp;author=");
    w.keywords = links(block, "&amp;keyWord=");
    size_t text = block.find("class=\"col-8\"");
    size_t open = text == std::string::npos ? text : block.find("<b>", text);
    size_t close = open == std::string::npos ? open : block.find("</b>", open);
    if (close != std::string::npos) {
        w.title = htmlText(block.substr(open, close - open));
        parsePublisher(block.substr(close), w);
    }
    return w;
}

}  // namespace

bool isDawinci(const CatalogUrl& u) {
    const std::string domain = ".dawinci.sk";
    if (u.host.size() > domain.size() && u.host.compare(u.host.size() - domain.size(), domain.size(), domain) == 0)
        return true;
    return std::any_of(std::begin(OWN_DOMAINS), std::end(OWN_DOMAINS), [&](const char* h) { return u.host == h; });
}

bool isDawinci(const std::string& url) {
    CatalogUrl u;
    return parseCatalogUrl(url, u) && isDawinci(u);
}

std::string dwFormUrl(const CatalogUrl& u) { return u.host + "/?fn=searchform"; }
std::string dwListUrl(const CatalogUrl& u) { return u.host + "/?fn=resultform"; }

std::vector<std::string> dwSearchBodies(const CatalogUrl& u, const std::string& query) {
    if (u.host != BRATISLAVA)  // every Palmknihy e-book has the subject "E-knihy"
        return {formEncode({{"fn", "searchform"}, {"fo", "anchSearch"}, {"fa", "performSearch"},
                            {"googleedit", query + " E-knihy"}, {"googlecombo", "allwords"}})};
    std::vector<std::string> bodies;
    for (const char* field : {"3", "4"})  // author, title
        // 13 = "Palmknihy ebooky": it needs some text, any will do
        bodies.push_back(formEncode({{"fn", "searchform"}, {"fo", "anchSearch"}, {"fa", "performSearch"},
                                     {"condCombo1", "13"}, {"srchEdit1", "*"}, {"boolCombo1", "AND"},
                                     {"condCombo2", field}, {"srchEdit2", query},
                                     {"boolCombo2", "AND"}, {"condCombo3", "5"}, {"srchEdit3", ""}}));
    return bodies;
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

SearchResult mergeDwPages(const std::vector<SearchPage>& found, const std::string& query, int page) {
    SearchPage all;
    int longest = 0;
    for (const SearchPage& p : found) {
        longest = std::max(longest, p.total);
        all.total += std::max(0, p.total);
        // asked for a page after its last one the catalogue shows another page
        if ((page - 1) * KATALOG_PAGE_SIZE >= p.total) continue;
        for (const Work& w : p.works)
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
