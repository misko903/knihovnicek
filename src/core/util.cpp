#include "util.h"

#include <cctype>
#include <cstdio>
#include <cstring>

namespace kn {

namespace {

long long daysFromCivil(long long y, int m, int d) {
    y -= m <= 2;
    long long era = (y >= 0 ? y : y - 399) / 400;
    long long yoe = y - era * 400;
    int mp = (m + 9) % 12;
    long long doy = (153 * mp + 2) / 5 + d - 1;
    long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

void civilFromDays(long long z, int& y, int& m, int& d) {
    z += 719468;
    long long era = (z >= 0 ? z : z - 146096) / 146097;
    long long doe = z - era * 146097;
    long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    long long mp = (5 * doy + 2) / 153;
    d = static_cast<int>(doy - (153 * mp + 2) / 5 + 1);
    m = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
    y = static_cast<int>(yoe + era * 400 + (m <= 2));
}

// Reads exactly n digits at s[i]; advances i.
bool digits(const std::string& s, size_t& i, size_t n, int& out) {
    if (i + n > s.size()) return false;
    int v = 0;
    for (size_t k = 0; k < n; ++k) {
        char c = s[i + k];
        if (c < '0' || c > '9') return false;
        v = v * 10 + (c - '0');
    }
    out = v;
    i += n;
    return true;
}

int hexval(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

}  // namespace

std::string toLower(std::string s) {
    for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string trim(const std::string& s) {
    size_t b = 0, e = s.size();
    while (b < e && std::isspace(static_cast<unsigned char>(s[b]))) ++b;
    while (e > b && std::isspace(static_cast<unsigned char>(s[e - 1]))) --e;
    return s.substr(b, e - b);
}

bool parseTime(const std::string& s, long long& epoch) {
    size_t i = 0;
    int y, mo, d, H = 0, M = 0, S = 0;
    if (!digits(s, i, 4, y)) return false;
    bool dashed = i < s.size() && s[i] == '-';
    if (dashed) ++i;
    if (!digits(s, i, 2, mo)) return false;
    if (dashed) {
        if (i >= s.size() || s[i] != '-') return false;
        ++i;
    }
    if (!digits(s, i, 2, d)) return false;
    if (mo < 1 || mo > 12 || d < 1 || d > 31) return false;
    if (i < s.size() && (s[i] == 'T' || s[i] == ' ')) {
        ++i;
        if (!digits(s, i, 2, H)) return false;
        if (i < s.size() && s[i] == ':') ++i;
        if (!digits(s, i, 2, M)) return false;
        if (i < s.size() && s[i] == ':') {
            ++i;
            if (!digits(s, i, 2, S)) return false;
        }
        if (i < s.size() && s[i] == '.') {
            ++i;
            while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) ++i;
        }
    }
    long long t = daysFromCivil(y, mo, d) * 86400LL + H * 3600LL + M * 60LL + S;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) {
        bool plus = s[i] == '+';
        ++i;
        int oh, om = 0;
        if (!digits(s, i, 2, oh)) return false;
        if (i < s.size() && s[i] == ':') ++i;
        digits(s, i, 2, om);
        long long off = oh * 3600LL + om * 60LL;
        t = plus ? t - off : t + off;
    } else if (i < s.size() && s[i] == 'Z') {
        ++i;
    }
    epoch = t;
    return true;
}

std::string safeName(const std::string& in, const std::string& fallback) {
    std::string s = in;
    for (auto& c : s) {
        unsigned char u = static_cast<unsigned char>(c);
        if (c != '\0' && std::strchr("/\\:*?\"<>|", c) != nullptr) c = '_';
        else if (u < 32 || u == 127) c = '_';
    }
    s = trim(s);
    size_t dots = 0;
    while (dots < s.size() && s[dots] == '.') ++dots;
    s = s.substr(dots);
    return s.empty() ? fallback : s;
}

std::string urlDecode(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '+') {
            out += ' ';
        } else if (s[i] == '%' && i + 2 < s.size() && hexval(s[i + 1]) >= 0 && hexval(s[i + 2]) >= 0) {
            out += static_cast<char>(hexval(s[i + 1]) * 16 + hexval(s[i + 2]));
            i += 2;
        } else {
            out += s[i];
        }
    }
    return out;
}

std::map<std::string, std::string> parseQuery(const std::string& q) {
    std::map<std::string, std::string> t;
    size_t start = 0;
    while (start <= q.size()) {
        size_t amp = q.find('&', start);
        if (amp == std::string::npos) amp = q.size();
        std::string pair = q.substr(start, amp - start);
        if (!pair.empty()) {
            size_t eq = pair.find('=');
            std::string k = urlDecode(pair.substr(0, eq));
            std::string v = eq == std::string::npos ? "" : urlDecode(pair.substr(eq + 1));
            t.insert({k, v});
        }
        start = amp + 1;
    }
    return t;
}

std::string extensionFor(const std::string& contentType, const std::string& disposition) {
    std::string ct = toLower(contentType);
    if (ct.find("/epub") != std::string::npos) return ".epub";
    if (ct.find("/pdf") != std::string::npos) return ".pdf";
    size_t p = disposition.find("filename=");
    if (p != std::string::npos) {
        std::string name = disposition.substr(p + 9);
        if (!name.empty() && name[0] == '"') name = name.substr(1);
        size_t end = name.find_first_of("\";");
        if (end != std::string::npos) name = name.substr(0, end);
        size_t dot = name.rfind('.');
        if (dot != std::string::npos && dot + 1 < name.size()) return toLower(name.substr(dot));
    }
    return ".epub";
}

std::string formatDate(long long epoch) {
    long long days = epoch >= 0 ? epoch / 86400 : (epoch - 86399) / 86400;
    int y, m, d;
    civilFromDays(days, y, m, d);
    char buf[16];
    std::snprintf(buf, sizeof buf, "%02d.%02d.%04d", d, m, y);
    return buf;
}

}  // namespace kn
