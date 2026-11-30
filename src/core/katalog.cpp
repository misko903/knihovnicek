#include "katalog.h"

#include <cctype>
#include <cstdio>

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
    u.host = "https://" + host;
    const std::string lib = "/library/";
    if (rest.compare(0, lib.size(), lib) == 0) {
        size_t p = lib.size();
        while (p < rest.size() && codeChar(rest[p])) ++p;
        u.code = rest.substr(lib.size(), p - lib.size());
        if (u.code.empty()) return false;
        u.path = "/library/" + u.code;
    }
    out = u;
    return true;
}

int ebookArea(const CatalogUrl& u) {
    return u.host == "https://katalog.tsk.sk" && u.code == "vkmr" ? 701 : -1;
}

std::string urlEncode(const std::string& s) { return encode(s, false); }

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

std::string stripQuery(const std::string& url) { return url.substr(0, url.find('?')); }

CatResult classifyLogin(long code, const std::string& location) {
    if (!isRedirect(code)) return CatResult::Unexpected;
    if (isBotCheck(location)) return CatResult::BotCheck;
    std::string loc = toLower(location);
    if (contains(loc, "login") || contains(loc, "error")) return CatResult::BadLogin;
    return CatResult::Ok;
}

CatResult classifyBorrow(long code, const std::string& location) {
    if (!isRedirect(code)) return CatResult::Unexpected;
    if (contains(location, "eborrow-success")) return CatResult::Ok;
    if (isBotCheck(location)) return CatResult::BotCheck;
    if (contains(toLower(location), "login")) return CatResult::NeedLogin;
    return CatResult::Unexpected;
}

}  // namespace kn
