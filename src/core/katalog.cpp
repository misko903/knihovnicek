#include "katalog.h"

#include <cctype>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <memory>

#include "cJSON.h"
#include "util.h"

namespace kn {

namespace {

bool isRedirect(long code) { return code == 301 || code == 302 || code == 303 || code == 307 || code == 308; }

bool contains(const std::string& s, const char* part) { return s.find(part) != std::string::npos; }

bool codeChar(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '-'; }

std::string encode(const std::string& s, bool form) {
    std::string out;
    for (unsigned char c : s) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out += static_cast<char>(c);
        } else if (c == ' ' && form) {
            out += '+';
        } else {
            char buf[4];
            std::snprintf(buf, sizeof buf, "%%%02X", c);
            out += buf;
        }
    }
    return out;
}

// Value of attribute name="..." (or '...') inside one tag; false when the tag has none.
bool attr(const std::string& tag, const std::string& name, std::string& value) {
    size_t pos = 0;
    while ((pos = tag.find(name, pos)) != std::string::npos) {
        bool start = pos > 0 && std::isspace(static_cast<unsigned char>(tag[pos - 1]));
        size_t p = pos + name.size();
        while (p < tag.size() && std::isspace(static_cast<unsigned char>(tag[p]))) ++p;
        if (start && p < tag.size() && tag[p] == '=') {
            ++p;
            while (p < tag.size() && std::isspace(static_cast<unsigned char>(tag[p]))) ++p;
            if (p < tag.size() && (tag[p] == '"' || tag[p] == '\'')) {
                size_t end = tag.find(tag[p], p + 1);
                if (end == std::string::npos) return false;
                value = tag.substr(p + 1, end - p - 1);
                return true;
            }
        }
        pos += name.size();
    }
    return false;
}

// First tag <tagName ...> with name="_csrf" and a non-empty valueAttr.
std::string csrfIn(const std::string& html, const char* tagName, const char* valueAttr) {
    std::string open = std::string("<") + tagName;
    size_t pos = 0;
    while ((pos = html.find(open, pos)) != std::string::npos) {
        size_t end = html.find('>', pos);
        if (end == std::string::npos) break;
        std::string tag = html.substr(pos, end - pos + 1), name, value;
        if (attr(tag, "name", name) && name == "_csrf" && attr(tag, valueAttr, value) && !value.empty())
            return value;
        pos = end;
    }
    return std::string();
}

}  // namespace

bool parseCatalogUrl(const std::string& input, CatalogUrl& out) {
    std::string s = trim(input);
    size_t scheme = s.find("://");
    if (scheme != std::string::npos) {
        std::string name = toLower(s.substr(0, scheme));
        if (name != "http" && name != "https") return false;
        s = s.substr(scheme + 3);
    }
    size_t hostEnd = s.find_first_of("/?#");
    std::string host = toLower(s.substr(0, hostEnd));
    if (host.empty() || host.find('.') == std::string::npos || host.front() == '.' || host.back() == '.')
        return false;
    for (char c : host)
        if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == '-')) return false;
    std::string rest = hostEnd == std::string::npos ? std::string() : s.substr(hostEnd);
    CatalogUrl u;
    u.host = "https://" + (host == "knihovny.cz" ? "www." + host : host);
    const std::string lib = "/library/";
    if (rest.compare(0, lib.size(), lib) == 0) {
        size_t p = lib.size();
        while (p < rest.size() && codeChar(rest[p])) ++p;
        u.code = rest.substr(lib.size(), p - lib.size());
        if (u.code.empty()) return false;
        u.path = "/library/" + u.code;
    } else if (rest.compare(0, 5, "/arl-") == 0) {  // ARL: several libraries share a host
        size_t p = 5;
        while (p < rest.size() && codeChar(rest[p])) ++p;
        if (p > 5) u.path = rest.substr(0, p);
    }
    out = u;
    return true;
}

// Verified 2026-11-30 (Dobruška, Nový Bor and Vimperk 2026-12-19): an anonymous search finds e-books that
// can be borrowed (README lists the same).
// Search not tried yet: Staromestská, Pezinok, Žilina, Čadca and Dolný Kubín. Their catalogues offer the source
// "Palmknihy", but on 2026-11-30 no e-book was found in the last three. The same holds for the Czech ones added
// 2026-12-19 from the Palmknihy map of libraries: Bílina, Český Krumlov, Český Těšín, Horní Bříza, Jilemnice, Jílové,
// Kladno, Litovel, Mělník, Moravský Krumlov, Nymburk, Opava, Poděbrady, Sedlčany, Teplice and Volyně.
// true: behind a CAPTCHA ("/challenge", 2026-12-19), but the library's website or the map of Palmknihy
// (https://www.google.com/maps/d/viewer?mid=1YKFK_m4r5N07AlbNmHoPjcTBkanUOqFu) says that it lends e-books.
// In the system ARL the app only searches (arl.h). Also true there: Neznašov and České Budějovice (a robot check)
// and Vyškov (does not show what can be borrowed until the reader logs in).
// Milevsko: VuFind over Koha, which the app does not know; its results are behind a robot check too.
const std::vector<KnownCatalog>& knownCatalogs() {
    static const std::vector<KnownCatalog> list = {
        // Bratislavský kraj
        {"Mestská knižnica v Bratislave", "https://opac.mestskakniznica.sk", false, "Bratislavský kraj"},
        {"Knižnica Petržalka, Bratislava", "https://petrzalka.tritius.sk", false, "Bratislavský kraj"},
        {"Knižnica Ružinov, Bratislava", "https://www.library.sk/arl-ruz", false, "Bratislavský kraj"},
        {"Staromestská knižnica, Bratislava", "https://starlib.tritius.sk", false, "Bratislavský kraj"},
        {"Knižnica Bratislava-Nové Mesto", "https://opac.kbnm.sk", false, "Bratislavský kraj"},
        {"Knižnica MCK, Malacky", "https://arl4.library.sk/arl-mal", false, "Bratislavský kraj"},
        {"Malokarpatská knižnica, Pezinok", "https://pezinok.tritius.sk", false, "Bratislavský kraj"},
        // Trnavský kraj
        {"Knižnica Juraja Fándlyho, Trnava", "https://ttkjf.dawinci.sk", false, "Trnavský kraj"},
        {"Záhorská knižnica, Senica", "https://sezk.dawinci.sk", false, "Trnavský kraj"},
        // Trenčiansky kraj
        {"Verejná knižnica M. Rešetku, Trenčín", "https://katalog.tsk.sk/library/vkmr", false, "Trenčiansky kraj"},
        {"Hornonitrianska knižnica, Prievidza", "https://katalog.tsk.sk/library/hnkpd", false, "Trenčiansky kraj"},
        {"Považská knižnica, Považská Bystrica", "https://katalog.tsk.sk/library/kniznicapb", false, "Trenčiansky kraj"},
        {"Knižnica Ľ. V. Riznera, Nové Mesto n. Váhom", "https://nmnv.dawinci.sk", false, "Trenčiansky kraj"},
        // Nitriansky kraj
        {"Krajská knižnica K. Kmeťka, Nitra", "https://kkk.dawinci.sk", false, "Nitriansky kraj"},
        {"Knižnica A. Bernoláka, Nové Zámky", "https://nzkab.dawinci.sk", false, "Nitriansky kraj"},
        {"Tekovská knižnica, Levice", "https://tklv.dawinci.sk", false, "Nitriansky kraj"},
        {"Tribečská knižnica, Topoľčany", "https://topolcany.dawinci.sk", false, "Nitriansky kraj"},
        // Žilinský kraj
        {"Krajská knižnica v Žiline", "https://zsk.tritius.sk", false, "Žilinský kraj"},
        {"Kysucká knižnica v Čadci", "https://zsk.tritius.sk/library/cadca", false, "Žilinský kraj"},
        {"Oravská knižnica, Dolný Kubín", "https://zsk.tritius.sk/library/dolnykubin", false, "Žilinský kraj"},
        {"Mestská knižnica Ružomberok", "https://ruzomberok.tritius.sk", true, "Žilinský kraj"},
        // Banskobystrický kraj
        {"Verejná knižnica M. Kováča, Banská Bystrica", "https://vkmk.dawinci.sk", false, "Banskobystrický kraj"},
        {"Krajská knižnica Ľ. Štúra, Zvolen", "https://catalog.kskls.sk", false, "Banskobystrický kraj"},
        {"Novohradská knižnica, Lučenec", "https://nklc.dawinci.sk", false, "Banskobystrický kraj"},
        {"Knižnica M. Hrebendu, Rimavská Sobota", "https://opac.kmh.sk", false, "Banskobystrický kraj"},
        {"Knižnica A. H. Škultétyho, Veľký Krtíš", "https://katalog.hnk-vk.sk", false, "Banskobystrický kraj"},
        {"Knižnica Jána Kollára, Kremnica", "https://katalog.kjkk.sk", false, "Banskobystrický kraj"},
        // Prešovský kraj
        {"Krajská knižnica P. O. Hviezdoslava, Prešov", "https://kpoh.dawinci.sk", false, "Prešovský kraj"},
        {"Podtatranská knižnica, Poprad", "https://pppk.dawinci.sk", false, "Prešovský kraj"},
        {"Okresná knižnica D. Gutgesela, Bardejov", "https://bjkdg.dawinci.sk", false, "Prešovský kraj"},
        {"Knižnica Jána Henkela, Levoča", "https://levoca.dawinci.sk", false, "Prešovský kraj"},
        {"Vihorlatská knižnica, Humenné", "https://hevk.dawinci.sk", false, "Prešovský kraj"},
        {"Ľubovnianska knižnica, Stará Ľubovňa", "https://sllk.dawinci.sk", false, "Prešovský kraj"},
        {"Podduklianska knižnica, Svidník", "https://skpk.dawinci.sk", false, "Prešovský kraj"},
        {"Hornozemplínska knižnica, Vranov n. Topľou", "https://vthk.dawinci.sk", false, "Prešovský kraj"},
        // Košický kraj
        {"Spišská knižnica, Spišská Nová Ves", "https://snv.tritius.sk", false, "Košický kraj"},
        {"Zemplínska knižnica, Michalovce", "https://michalovce.dawinci.sk", false, "Košický kraj"},
        {"Zemplínska knižnica, Trebišov", "https://trebisov.dawinci.sk", false, "Košický kraj"},
        {"Gemerská knižnica P. Dobšinského, Rožňava", "https://roznava.dawinci.sk", false, "Košický kraj"},
        // the portal of all Czech libraries (portal.h): the app only searches
        {"Knihovny.cz", "https://www.knihovny.cz", false, ""},
        // Jihočeský kraj
        {"Jihočeská vědecká knihovna v Českých Budějovicích", "https://katalog.cbvk.cz/arl-cbvk", true, "Jihočeský kraj"},
        {"Městská knihovna v Českém Krumlově", "https://ckrumlov.tritius.cz", false, "Jihočeský kraj"},
        {"Městská knihovna Milevsko", "https://katalog.knihmil.cz", true, "Jihočeský kraj"},
        {"Obecní knihovna Neznašov", "https://neznasov.knihovnybudejovicka.cz/arl-reg", true, "Jihočeský kraj"},
        {"Městská knihovna Vimperk", "https://vimperk.tritius.cz", false, "Jihočeský kraj"},
        {"Městská knihovna Volyně", "https://volyne.tritius.cz", false, "Jihočeský kraj"},
        // Jihomoravský kraj
        {"Knihovna Jiřího Mahena v Brně", "https://katalog.kjm.cz/arl-kjm", false, "Jihomoravský kraj"},
        {"Městská knihovna Moravský Krumlov", "https://mkrumlov.tritius.cz", false, "Jihomoravský kraj"},
        {"Knihovna Karla Dvořáčka, Vyškov", "https://www.library.sk/arl-vy", true, "Jihomoravský kraj"},
        // Karlovarský kraj
        {"Krajská knihovna Karlovy Vary", "https://katalog.knihovnakv.cz", false, "Karlovarský kraj"},
        {"Městská knihovna Karlovy Vary", "https://mkkv.tritius.cz", true, "Karlovarský kraj"},
        // Kraj Vysočina
        {"Krajská knihovna Vysočiny, Havlíčkův Brod", "https://tritius.kkvysociny.cz", true, "Kraj Vysočina"},
        {"Městská knihovna Pelhřimov", "https://tritius.knih-pe.cz", true, "Kraj Vysočina"},
        {"Městská knihovna Telč", "https://mktelc.tritius.cz", true, "Kraj Vysočina"},
        {"Městská knihovna v Třebíči", "https://trebic.tritius.cz", true, "Kraj Vysočina"},
        // Královéhradecký kraj
        {"Městská knihovna Dobruška", "https://dobruska.tritius.cz", false, "Královéhradecký kraj"},
        {"Knihovna Náchod", "https://nachod.tritius.cz", true, "Královéhradecký kraj"},
        // Liberecký kraj
        {"Městská knihovna J. Havlíčka, Jilemnice", "https://jilemnice.tritius.cz", false, "Liberecký kraj"},
        {"Krajská vědecká knihovna v Liberci", "https://ipac.kvkli.cz/arl-li", false, "Liberecký kraj"},
        {"Knihovna Vladislava Jindry, Nový Bor", "https://novybor.tritius.cz", false, "Liberecký kraj"},
        // Moravskoslezský kraj
        {"Městská knihovna Český Těšín", "https://ceskytesin.tritius.cz", false, "Moravskoslezský kraj"},
        {"Knihovna Petra Bezruče v Opavě", "https://kpbo.tritius.cz", false, "Moravskoslezský kraj"},
        {"Knihovna města Ostravy", "https://tritius.kmo.cz", true, "Moravskoslezský kraj"},
        {"Knihovna Třinec", "https://tritius.knihovnatrinec.cz", false, "Moravskoslezský kraj"},
        // Olomoucký kraj
        {"Městská knihovna Litovel", "https://litovel.tritius.cz", false, "Olomoucký kraj"},
        {"Knihovna města Olomouce", "https://tritius.kmol.cz", false, "Olomoucký kraj"},
        // Pardubický kraj
        {"Krajská knihovna v Pardubicích", "https://kkpce.tritius.cz", false, "Pardubický kraj"},
        // Plzeňský kraj
        {"Městská knihovna Horní Bříza", "https://hornibriza.tritius.cz", false, "Plzeňský kraj"},
        // Středočeský kraj
        {"Městská knihovna Kladno", "https://mkkl.tritius.cz", false, "Středočeský kraj"},
        {"Středočeská vědecká knihovna v Kladně", "https://ipac.svkkl.cz/arl-kl", false, "Středočeský kraj"},
        {"Městská knihovna Kolín", "https://kolin.tritius.cz", true, "Středočeský kraj"},
        {"Městská knihovna Mělník", "https://melnik.tritius.cz", false, "Středočeský kraj"},
        {"Městská knihovna Nymburk", "https://tritius.knihovnanymburk.cz", false, "Středočeský kraj"},
        {"Městská knihovna Poděbrady", "https://tritius.knihovnapodebrady.cz", false, "Středočeský kraj"},
        {"Městská knihovna Sedlčany", "https://sedlcany.tritius.cz", false, "Středočeský kraj"},
        // Ústecký kraj
        {"Městská knihovna Bílina", "https://tritius.knihovnabilina.cz", false, "Ústecký kraj"},
        {"Chomutovská knihovna", "https://chomutovskaknihovna.tritius.cz", false, "Ústecký kraj"},
        {"Městská knihovna Děčín", "https://decin.tritius.cz", false, "Ústecký kraj"},
        {"Městská knihovna Jílové", "https://jilove.tritius.cz", false, "Ústecký kraj"},
        {"Městská knihovna Most", "https://most.tritius.cz", false, "Ústecký kraj"},
        {"Regionální knihovna Teplice", "https://tritius.knihovna-teplice.cz", false, "Ústecký kraj"},
        {"Knihovna Ústeckého kraje, Ústí nad Labem", "https://tritius.knihovnauk.cz", false, "Ústecký kraj"},
        // Zlínský kraj
        {"Knihovna BBB, Uherské Hradiště", "https://knihovnabbb.tritius.cz", false, "Zlínský kraj"},
    };
    return list;
}

std::string catalogName(const std::string& url) {
    for (const auto& c : knownCatalogs())
        if (url == c.url) return c.name;
    return std::string();
}

bool catalogWebOnly(const std::string& url) {
    for (const auto& c : knownCatalogs())
        if (url == c.url) return c.webOnly;
    return false;
}

bool catalogCzech(const std::string& url) {
    CatalogUrl u;
    if (!parseCatalogUrl(url, u)) return false;
    if (u.path == "/arl-vy") return true;  // Vyškov, hosted at library.sk
    return u.host.compare(u.host.size() - 3, 3, ".cz") == 0;
}

std::vector<std::string> catalogRegions(bool czech) {
    std::vector<std::string> regions;
    for (const auto& c : knownCatalogs())
        if (*c.region && catalogCzech(c.url) == czech && (regions.empty() || regions.back() != c.region))
            regions.push_back(c.region);
    return regions;
}

std::string catalogRegion(const std::string& url) {
    for (const auto& c : knownCatalogs())
        if (url == c.url) return c.region;
    return std::string();
}

std::string catalogLabel(const std::string& url) {
    std::string name = catalogName(url);
    if (!name.empty()) return name;
    const std::string scheme = "https://";
    return url.compare(0, scheme.size(), scheme) == 0 ? url.substr(scheme.size()) : url;
}

int ebookArea(const CatalogUrl& u) {
    return u.host == "https://katalog.tsk.sk" && u.code == "vkmr" ? 701 : -1;
}

std::string urlEncode(const std::string& s) { return encode(s, false); }

std::string searchWords(const std::string& query) {
    std::string s = query;
    for (char& c : s)
        if (std::ispunct(static_cast<unsigned char>(c)) && c != '-' && c != '\'' && c != '.') c = ' ';
    s = trim(s);
    return s.empty() ? query : s;
}

std::string formEncode(const std::vector<std::pair<std::string, std::string>>& fields) {
    std::string out;
    for (const auto& f : fields) {
        if (!out.empty()) out += '&';
        out += encode(f.first, true) + "=" + encode(f.second, true);
    }
    return out;
}

std::string searchUrl(const CatalogUrl& u, const std::string& query, int page) {
    return u.text() + "/search?field=0&q=" + urlEncode(query) + "&area=" + std::to_string(ebookArea(u)) +
           "&allsrc=on&pageSize=" + std::to_string(KATALOG_PAGE_SIZE) + "&page=" + std::to_string(page);
}

std::string findCsrf(const std::string& html) {
    std::string token = csrfIn(html, "input", "value");
    return token.empty() ? csrfIn(html, "meta", "content") : token;
}

bool isBotCheck(const std::string& location) {
    return contains(location, "i-am-not-a-robot") || contains(location, "i-am-a-robot");
}

std::string stripQuery(const std::string& url) { return url.substr(0, url.find_first_of("?;")); }

CatalogSystem classifyCatalog(const std::string& homePage) {
    if (contains(homePage, "/dwjava/")) return CatalogSystem::Dawinci;  // the scripts of every DaWinci page
    // a library's website may only link to its Tritius: the catalogue itself has forms with the token
    if (contains(toLower(homePage), "tritius") && !findCsrf(homePage).empty()) return CatalogSystem::Tritius;
    return CatalogSystem::Unknown;
}

bool isCaptcha(const std::string& location) {
    const std::string page = "/challenge";
    std::string path = stripQuery(location);
    return path.size() >= page.size() && path.compare(path.size() - page.size(), page.size(), page) == 0;
}

std::string absoluteUrl(const CatalogUrl& u, const std::string& location) {
    if (location.compare(0, 1, "/") == 0 && location.compare(0, 2, "//") != 0) return u.host + location;
    return location;
}

std::string parseBotToken(const std::string& json) {
    cJSON* root = cJSON_Parse(json.c_str());
    std::string token;
    const cJSON* t = root ? cJSON_GetObjectItemCaseSensitive(root, "token") : nullptr;
    if (cJSON_IsString(t) && t->valuestring) token = t->valuestring;
    cJSON_Delete(root);
    return token;
}

CatResult classifyLogin(long code, const std::string& location) {
    if (!isRedirect(code)) return CatResult::Unexpected;
    if (isBotCheck(location)) return CatResult::BotCheck;
    if (isCaptcha(location)) return CatResult::Captcha;
    std::string loc = toLower(location);
    if (contains(loc, "login") || contains(loc, "error")) return CatResult::BadLogin;
    return CatResult::Ok;
}

CatResult classifyBorrow(long code, const std::string& location) {
    if (!isRedirect(code)) return CatResult::Unexpected;
    if (contains(location, "eborrow-success")) return CatResult::Ok;
    if (isBotCheck(location)) return CatResult::BotCheck;
    if (isCaptcha(location)) return CatResult::Captcha;
    if (contains(toLower(location), "login")) return CatResult::NeedLogin;
    return CatResult::Unexpected;
}

// --- search results -------------------------------------------------------------------------------

namespace {

void appendUtf8(std::string& out, unsigned long cp) {
    if (cp == 0 || cp > 0x10FFFF) return;
    if (cp < 0x80) {
        out += static_cast<char>(cp);
    } else if (cp < 0x800) {
        out += static_cast<char>(0xC0 | (cp >> 6));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        out += static_cast<char>(0xE0 | (cp >> 12));
        out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    } else {
        out += static_cast<char>(0xF0 | (cp >> 18));
        out += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
        out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    }
}

std::string decodeEntities(const std::string& s) {
    static const struct { const char* name; const char* text; } NAMED[] = {
        {"amp", "&"}, {"lt", "<"}, {"gt", ">"}, {"quot", "\""}, {"apos", "'"}, {"nbsp", " "},
    };
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        size_t semi = s[i] == '&' ? s.find(';', i) : std::string::npos;
        if (semi == std::string::npos || semi - i > 10) {
            out += s[i];
            continue;
        }
        std::string ent = s.substr(i + 1, semi - i - 1);
        bool done = false;
        if (ent.size() > 1 && ent[0] == '#') {
            bool hex = ent[1] == 'x' || ent[1] == 'X';
            std::string digits = ent.substr(hex ? 2 : 1);
            if (!digits.empty() && digits.find_first_not_of(hex ? "0123456789abcdefABCDEF" : "0123456789") ==
                                       std::string::npos) {
                unsigned long cp = std::stoul(digits, nullptr, hex ? 16 : 10);
                if (cp == 0xA0) out += ' ';
                else appendUtf8(out, cp);
                done = true;
            }
        } else {
            for (const auto& n : NAMED)
                if (ent == n.name) {
                    out += n.text;
                    done = true;
                }
        }
        if (done) i = semi;
        else out += s[i];
    }
    return out;
}

bool hasClass(const std::string& tag, const std::string& cls) {
    std::string classes;
    return attr(tag, "class", classes) && (" " + classes + " ").find(" " + cls + " ") != std::string::npos;
}

// Text of every showitem-content span (up to its first </span>, as the plugin does).
std::vector<std::string> contents(const std::string& segment) {
    std::vector<std::string> items;
    size_t pos = 0;
    while ((pos = segment.find("showitem-content", pos)) != std::string::npos) {
        size_t open = segment.rfind('<', pos), gt = segment.find('>', pos);
        if (open == std::string::npos || gt == std::string::npos) break;
        size_t close = segment.find("</span>", gt);
        if (close == std::string::npos) break;
        std::string t = htmlText(segment.substr(gt + 1, close - gt - 1));
        if (!t.empty()) items.push_back(t);
        pos = gt;
    }
    return items;
}

void addUnique(std::vector<std::string>& list, const std::string& t) {
    for (const auto& x : list)
        if (x == t) return;
    list.push_back(t);
}

bool audio(const std::string& t) {
    std::string l = toLower(t);
    return contains(l, "audio") && !contains(l, "vizu");
}

long long digitsAfter(const std::string& s, size_t pos) {
    long long n = 0;
    while (pos < s.size() && std::isdigit(static_cast<unsigned char>(s[pos]))) n = n * 10 + (s[pos++] - '0');
    return n;
}

// Does any href="..." of the block contain part?
bool hasHref(const std::string& block, const char* part) {
    size_t pos = 0;
    while ((pos = block.find("href=", pos)) != std::string::npos) {
        pos += 5;
        if (pos >= block.size() || (block[pos] != '"' && block[pos] != '\'')) continue;
        size_t end = block.find(block[pos], pos + 1);
        if (end == std::string::npos) break;
        if (block.substr(pos + 1, end - pos - 1).find(part) != std::string::npos) return true;
        pos = end;
    }
    return false;
}

Work parseRecord(const std::string& block, long long workId) {
    Work r;
    r.workId = workId;
    size_t wt = block.find("work-type");
    if (wt != std::string::npos) {
        size_t open = block.rfind('<', wt), gt = block.find('>', wt);
        if (open != std::string::npos && gt != std::string::npos) {
            std::string tag = block.substr(open, gt - open + 1), t;
            if (attr(tag, "data-original-title", t) || attr(tag, "title", t)) {
                t = trim(t);
                while (!t.empty() && (t.back() == '-' || std::isspace(static_cast<unsigned char>(t.back()))))
                    t.pop_back();
                r.workType = t;
            }
        }
    }
    r.ebook = hasHref(block, "/eborrow/");
    size_t palm = block.find("palmknihy.cz/kniha/");
    if (palm != std::string::npos) r.palmId = digitsAfter(block, palm + 19);

    // field segments: from <div class="Title|Authors|Publish_info|Keywords"> to the next of them
    struct Mark { size_t pos; int field; };
    static const char* const FIELDS[] = {"Title", "Authors", "Publish_info", "Keywords"};
    std::vector<Mark> marks;
    size_t pos = 0;
    while ((pos = block.find("<div", pos)) != std::string::npos) {
        size_t gt = block.find('>', pos);
        if (gt == std::string::npos) break;
        std::string tag = block.substr(pos, gt - pos + 1), cls;
        if (attr(tag, "class", cls))
            for (int f = 0; f < 4; ++f)
                if (cls == FIELDS[f]) marks.push_back({pos, f});
        pos = gt;
    }
    for (size_t i = 0; i < marks.size(); ++i) {
        size_t stop = i + 1 < marks.size() ? marks[i + 1].pos : block.size();
        std::string segment = block.substr(marks[i].pos, stop - marks[i].pos);
        switch (marks[i].field) {
            case 0:
                if (r.title.empty()) r.title = htmlText(segment);
                break;
            case 2:
                if (r.publishInfo.empty()) {
                    auto c = contents(segment);
                    if (!c.empty()) r.publishInfo = c[0];
                }
                break;
            default:
                for (const auto& t : contents(segment)) addUnique(marks[i].field == 1 ? r.authors : r.keywords, t);
        }
    }
    if (!r.workType.empty()) {
        r.audiobook = audio(r.workType);
    } else {
        for (const auto& k : r.keywords) r.audiobook = r.audiobook || audio(k);
    }
    return r;
}

int totalOf(const std::string& html) {
    size_t info = html.find("pagination-info");
    if (info == std::string::npos) return -1;
    size_t gt = html.find('>', info), end = html.find("</div>", info);
    if (gt == std::string::npos || end == std::string::npos || end < gt) return -1;
    std::string text = htmlText(html.substr(gt + 1, end - gt - 1));
    for (const char* word : {"celkom", "celkem", "of"}) {
        size_t p = text.find(word);
        if (p == std::string::npos) continue;
        p += std::string(word).size();
        while (p < text.size() && text[p] == ' ') ++p;
        long long n = 0;
        bool any = false;
        for (; p < text.size(); ++p) {
            char c = text[p];
            if (std::isdigit(static_cast<unsigned char>(c))) {
                n = n * 10 + (c - '0');
                any = true;
            } else if (!(any && (c == ' ' || c == '.' || c == ',') && p + 1 < text.size() &&
                         std::isdigit(static_cast<unsigned char>(text[p + 1])))) {
                break;
            }
        }
        if (any) return static_cast<int>(n);
    }
    return -1;
}

}  // namespace

std::string htmlText(const std::string& fragment) {
    std::string noTags;
    bool inTag = false;
    for (char c : fragment) {
        if (c == '<') inTag = true;
        if (inTag) {
            if (c == '>') {
                inTag = false;
                noTags += ' ';
            }
        } else {
            noTags += c;
        }
    }
    std::string s = decodeEntities(noTags), out;
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        bool space = std::isspace(c) != 0;
        if (c == 0xC2 && i + 1 < s.size() && static_cast<unsigned char>(s[i + 1]) == 0xA0) {
            space = true;
            ++i;
        }
        if (space) {
            if (!out.empty() && out.back() != ' ') out += ' ';
        } else {
            out += s[i];
        }
    }
    return trim(out);
}

SearchPage parseSearch(const std::string& html) {
    struct Start { size_t pos; long long id; };
    std::vector<Start> starts;
    size_t pos = 0;
    while ((pos = html.find("data-work-id=\"", pos)) != std::string::npos) {
        size_t open = html.rfind('<', pos), gt = html.find('>', pos);
        if (open == std::string::npos || gt == std::string::npos) break;
        std::string tag = html.substr(open, gt - open + 1);
        if (tag.compare(0, 4, "<div") == 0 && hasClass(tag, "result"))
            starts.push_back({open, digitsAfter(html, pos + 14)});
        pos = gt;
    }
    SearchPage page;
    for (size_t i = 0; i < starts.size(); ++i) {
        size_t stop = i + 1 < starts.size() ? starts[i + 1].pos : html.size();
        page.works.push_back(parseRecord(html.substr(starts[i].pos, stop - starts[i].pos), starts[i].id));
    }
    int total = totalOf(html);
    page.total = total >= 0 ? total : static_cast<int>(page.works.size());
    return page;
}

SearchResult filterBorrowable(const SearchPage& p, const std::string& query, int page) {
    SearchResult r;
    r.query = query;
    r.page = r.first = r.last = page;
    for (const Work& w : p.works)
        if (w.ebook && !w.audiobook) r.works.push_back(w);
    r.pages = p.total > 0 ? (p.total + KATALOG_PAGE_SIZE - 1) / KATALOG_PAGE_SIZE : 1;
    r.total = r.pages == 1 ? static_cast<int>(r.works.size()) : p.total;
    return r;
}

int parseLoanLimit(const std::string& html) {
    std::string text = toLower(htmlText(html));
    for (size_t at = text.find("maxim"); at != std::string::npos; at = text.find("maxim", at + 1)) {
        size_t end = std::min(text.size(), at + 60);
        for (size_t i = at; i < end; ++i)
            if (std::isdigit(static_cast<unsigned char>(text[i]))) return static_cast<int>(digitsAfter(text, i));
    }
    return -1;
}

int parseActiveEloans(const std::string& html, std::vector<long long>* works) {
    if (works) works->clear();
    // the list is only on a page of a logged-in reader (menu link to it, no login form) ...
    if (!contains(html, "profile/borrowings/eborrowings") || contains(html, "login-form") ||
        contains(html, "name=\"password\""))
        return -1;
    // ... and it says how many loans it has, or that it has none
    int total = totalOf(html);
    if (total < 0) {
        std::string lower = toLower(html);
        bool empty = contains(lower, "žiadne záznamy") || contains(lower, "žádné záznamy") || contains(lower, "no records");
        return empty ? 0 : -1;
    }
    // every loan is listed twice: one small table per loan (phones) and one wide table (class hidden-xs);
    // the small ones are counted, their last cell is the state
    const char* const open = "<table class=\" table";
    int active = 0, rows = 0;
    for (size_t at = html.find(open); at != std::string::npos; at = html.find(open, at + 1)) {
        size_t end = html.find("</table>", at);
        if (end == std::string::npos) break;
        ++rows;
        size_t td = html.rfind("<td", end);
        if (td == std::string::npos || td < at) continue;
        size_t gt = html.find('>', td);
        if (gt == std::string::npos || gt > end) continue;
        std::string state = toLower(htmlText(html.substr(gt + 1, end - gt - 1)));
        for (const char* word : {"požičan", "vypůjčen", "borrowed"})
            if (state.compare(0, std::strlen(word), word) == 0) {
                ++active;
                size_t link = html.find("/detail/", at);
                if (works && link < end) works->push_back(digitsAfter(html, link + 8));
            }
    }
    return rows < total ? -1 : active;  // with more loans than listed here an active one may be missing
}

std::string coverUrl(long long palmId) {
    if (palmId <= 0) return std::string();
    return "https://core.palmknihy.cz/api/books/" + std::to_string(palmId) + "/cover/400";
}

std::string bookPageUrl(long long palmId) {
    if (palmId <= 0) return std::string();
    return "https://www.palmknihy.cz/kniha/" + std::to_string(palmId);
}

std::string parseDescription(const std::string& html) {
    const std::string mark = "application/ld+json";
    for (size_t pos = html.find(mark); pos != std::string::npos; pos = html.find(mark, pos + 1)) {
        size_t start = html.find('>', pos);
        size_t end = start == std::string::npos ? start : html.find("</script", start);
        if (end == std::string::npos) break;
        std::string json = html.substr(start + 1, end - start - 1);
        std::unique_ptr<cJSON, void (*)(cJSON*)> j(cJSON_Parse(json.c_str()), cJSON_Delete);
        const cJSON* text = cJSON_GetObjectItemCaseSensitive(j.get(), "description");
        if (cJSON_IsString(text) && text->valuestring) return htmlText(text->valuestring);
    }
    return std::string();
}

bool isJpeg(const std::string& data) { return data.size() > 3 && data.compare(0, 3, "\xFF\xD8\xFF") == 0; }

bool jpegSize(const std::string& data, int& width, int& height) {
    if (!isJpeg(data)) return false;
    auto byte = [&data](size_t i) { return static_cast<int>(static_cast<unsigned char>(data[i])); };
    size_t pos = 2;
    while (pos + 9 <= data.size() && byte(pos) == 0xFF) {
        int marker = byte(pos + 1), length = byte(pos + 2) * 256 + byte(pos + 3);
        // the frame headers SOF0..SOF15; C4, C8 and CC are something else
        if (marker >= 0xC0 && marker <= 0xCF && marker != 0xC4 && marker != 0xC8 && marker != 0xCC) {
            height = byte(pos + 5) * 256 + byte(pos + 6);
            width = byte(pos + 7) * 256 + byte(pos + 8);
            return width > 0 && height > 0;
        }
        if (length < 2) return false;
        pos += 2 + static_cast<size_t>(length);
    }
    return false;
}

void fitInto(int boxW, int boxH, int& width, int& height) {
    long long w = width, h = height;
    if (w * boxH > h * boxW) {
        width = boxW;
        height = std::max(1, static_cast<int>(h * boxW / w));
    } else {
        height = boxH;
        width = std::max(1, static_cast<int>(w * boxH / h));
    }
}

}  // namespace kn
