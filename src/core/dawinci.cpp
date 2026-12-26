#include "dawinci.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iterator>

#include "util.h"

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

// Value of the hidden field fc: the catalogue numbers its pages with it.
std::string pageNumber(const std::string& html) {
    size_t input = html.find("<input name=\"fc\"");
    size_t end = input == std::string::npos ? input : html.find('>', input);
    size_t value = input == std::string::npos ? input : html.find("value=\"", input);
    if (value == std::string::npos || value > end) return std::string();
    value += 7;
    return html.substr(value, html.find('"', value) - value);
}

// Contents of the JavaScript string in quotes that starts at pos.
std::string scriptString(const std::string& s, size_t pos) {
    std::string out;
    if (pos >= s.size()) return out;
    const char quote = s[pos];
    for (++pos; pos < s.size() && s[pos] != quote; ++pos) {
        if (s[pos] == '\\' && pos + 1 < s.size()) {
            ++pos;
            out += s[pos] == 'n' || s[pos] == 'r' || s[pos] == 't' ? ' ' : s[pos];
        } else {
            out += s[pos];
        }
    }
    return out;
}

std::string without(std::string html, const std::string& tag) {
    const std::string close = "</" + tag + ">";
    for (size_t pos = html.find("<" + tag); pos != std::string::npos; pos = html.find("<" + tag, pos)) {
        size_t end = html.find(close, pos);
        html.erase(pos, end == std::string::npos ? end : end + close.size() - pos);
    }
    return html;
}

std::string plainQuotes(std::string s) {
    for (size_t q = s.find("&#39;"); q != std::string::npos; q = s.find("&#39;", q + 1)) s.replace(q, 5, "'");
    return s;
}

// The html that the script in an answer puts in the page: $('#id').replaceWith('<html>').
std::string replacedHtml(const std::string& body) {
    std::string html;
    const std::string call = "replaceWith(";
    for (size_t pos = body.find(call); pos != std::string::npos; pos = body.find(call, pos + 1)) {
        size_t quote = pos + call.size();
        if (quote < body.size() && (body[quote] == '\'' || body[quote] == '"')) html += scriptString(body, quote);
    }
    return plainQuotes(html);
}

// Text of the element whose tag has the attribute (id="..." or name="...").
std::string elementText(const std::string& html, const std::string& attribute, const char* close) {
    size_t pos = html.find(attribute);
    size_t open = pos == std::string::npos ? pos : html.find('>', pos);
    size_t end = open == std::string::npos ? open : html.find(close, open);
    return end == std::string::npos ? std::string() : htmlText(html.substr(open + 1, end - open - 1));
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
    if (u.dawinci) return true;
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

bool dwLoanUntested(const CatalogUrl& u) { return isDawinci(u) && u.host != BRATISLAVA; }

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

std::string dwLoginPageUrl(const CatalogUrl& u) {
    return u.host + "/?fn=*login_userPswd&btnResName=ERR&pageId=*borrows";
}

std::string dwLoginUrl(const CatalogUrl& u) { return u.host + "/?fn=login_userPswd"; }

bool isDwLoginPage(const std::string& html) { return contains(html, "name=\"editPassword\""); }

std::string dwLoginBody(const std::string& loginPage, const std::string& card, const std::string& password) {
    return formEncode({{"editID", card}, {"editPassword", password}, {"fn", "login_userPswd"}, {"fo", ""},
                       {"fc", pageNumber(loginPage)}, {"fa", "loginProcess"}, {"aa", "loginProcess"}});
}

bool dwLoginRefused(const std::string& html) {
    return contains(html, "location.assign(\"?fn=login_userPswd") || isDwLoginPage(html);
}

std::string dwAccountUrl(const CatalogUrl& u) { return u.host + "/?fn=*borrows"; }

int parseDwEloans(const std::string& html) {
    size_t tab = html.find("id=\"page8_link\"");
    size_t gt = tab == std::string::npos ? tab : html.find('>', tab);
    if (gt == std::string::npos) return -1;
    // the first tab is "Požičané / Upomienky (0 / 0)": only one number in the brackets is a count of e-loans
    const std::string text = htmlText(html.substr(gt + 1, html.find("</", gt) - gt - 1));
    size_t open = text.rfind('(');
    if (text.find("Výpožičky") != 0 || open == std::string::npos) return -1;
    size_t p = text.find_first_not_of(' ', open + 1), end = p;
    while (end < text.size() && text[end] >= '0' && text[end] <= '9') ++end;
    const size_t close = text.find_first_not_of(' ', end);
    if (end == p || end - p > 4 || close == std::string::npos || text[close] != ')') return -1;
    return std::atoi(text.c_str() + p);
}

DwLoanButton parseDwLoanButton(const std::string& html) {
    DwLoanButton b;
    size_t pos = html.find("id=\"anRecordEbooks\"");
    if (pos == std::string::npos) return b;
    size_t click = html.find("onclick=\"", pos), end = html.find("</a>", pos);
    if (click == std::string::npos || end == std::string::npos || click > end) return b;
    click += 9;
    std::string script = plainQuotes(html.substr(click, html.find('"', click) - click));
    if (!contains(script, "'imgRecordEbooksClickAjax'")) return b;  // not the click this code knows
    b.found = true;
    const std::string notice = "createCustomAlertPosCallFnc('anRecordEbooks',";
    size_t text = script.find(notice);
    // the text is HTML escaped once more for the attribute
    if (text != std::string::npos)
        b.notice = htmlText(htmlText(scriptString(script, text + notice.size())));
    return b;
}

std::string dwLoanUrl(const CatalogUrl& u) { return u.host + "/?fn=recview"; }

std::string dwLoanBody(const std::string& recordPage) {
    return formEncode({{"fn", "recview"}, {"fo", "anRecordEbooks"}, {"fc", pageNumber(recordPage)}, {"fa", ""},
                       {"aa", "imgRecordEbooksClickAjax"}, {"dwcall", "ajax"}});
}

DwTerms parseDwTerms(const std::string& answer) {
    DwTerms t;
    const std::string html = replacedHtml(answer), field = "checkTerms','checkTermsChangeAjax'";
    size_t end = html.find(field);
    size_t quote = end == std::string::npos ? end : html.rfind('\'', end);
    if (quote == std::string::npos) return t;
    t.prefix = html.substr(quote + 1, end - quote - 1);
    t.text = elementText(html, "name=\"" + t.prefix + "txtAreaTerms\"", "</textarea>");
    t.found = !t.prefix.empty() && !t.text.empty();
    return t;
}

namespace {

std::string termsBody(const std::string& recordPage, const DwTerms& t, const char* field, const char* action) {
    return formEncode({{"fn", "recview"}, {"fo", t.prefix + field}, {"fc", pageNumber(recordPage)}, {"fa", ""},
                       {"aa", action}, {t.prefix + "txtAreaTerms", t.text}, {t.prefix + "checkTerms", ""},
                       {"dwcall", "ajax"}});
}

}  // namespace

std::string dwAgreeBody(const std::string& recordPage, const DwTerms& t) {
    return termsBody(recordPage, t, "checkTerms", "checkTermsChangeAjax");
}

bool dwCanSend(const std::string& answer, const DwTerms& t) {
    return contains(replacedHtml(answer), ("ae('" + t.prefix + "btnSend','btnSendClickNFAjax')").c_str());
}

std::string dwSendBody(const std::string& recordPage, const DwTerms& t) {
    return termsBody(recordPage, t, "btnSend", "btnSendClickNFAjax");
}

DwLoan classifyDwLoan(const std::string& body, std::string& message) {
    message.clear();
    if (contains(body, "edPassword") || contains(body, "fn=*login_user")) return DwLoan::NeedLogin;
    // the answer is a script that shows a window or a text: $('#id').replaceWith('<html>'), alert('text')
    for (const char* call : {"replaceWith(", "createCustomAlert(", "alert(", ".html(", ".append("}) {
        for (size_t pos = body.find(call); pos != std::string::npos; pos = body.find(call, pos + 1)) {
            size_t quote = pos + std::string(call).size();
            if (quote >= body.size() || (body[quote] != '\'' && body[quote] != '"')) continue;
            std::string text = htmlText(without(without(scriptString(body, quote), "script"), "textarea"));
            if (text.empty() || contains(message, text.c_str())) continue;
            message += (message.empty() ? "" : " ") + text;
        }
    }
    std::string low = toLower(message);
    bool good = contains(low, "úspešne") || contains(low, "Úspešne") || contains(low, "úspešnom vypožičaní") || contains(low, "úspešná");
    bool bad = contains(low, "neúspešn") || contains(low, "nepodaril") || contains(low, "chyb") ||
               contains(low, "nie je") || contains(low, "nemôže");
    if (good) return bad ? DwLoan::Unknown : DwLoan::Ok;
    const char* const already = "Tento titul už máte vypožičaný";  // Bratislava, in the window with the terms
    if (contains(message, already)) {
        message = already;
        return DwLoan::Refused;
    }
    const char* const refusal = "nie je možné uskutočniť";
    if (!contains(low, refusal)) return DwLoan::Unknown;
    // only the reason, without the rest of the window with the terms
    const std::string html = replacedHtml(body);
    size_t label = html.find("<label id=\"");
    std::string reason = label == std::string::npos ? "" : elementText(html.substr(label), "lblInfo\"", "</label>");
    if (contains(reason, refusal)) message = reason;
    return DwLoan::Refused;
}

}  // namespace kn
