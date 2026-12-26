#include "view.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <map>

#include "i18n.h"
#include "qr.h"
#include "util.h"

namespace kn {

Pager::Pager(int top, int bottom, int rowHeight, int count)
    : top_(top), rowHeight_(std::max(1, rowHeight)), perPage_(std::max(1, (bottom - top) / std::max(1, rowHeight))),
      count_(0) {
    setCount(count);
}

void Pager::setCount(int count) {
    count_ = std::max(0, count);
    page_ = std::min(page_, pageCount() - 1);
}

int Pager::pageCount() const { return std::max(1, (count_ + perPage_ - 1) / perPage_); }

void Pager::next() { page_ = std::min(page_ + 1, pageCount() - 1); }

void Pager::prev() { page_ = std::max(page_ - 1, 0); }

bool Pager::turn(int step) {
    const int before = page_;
    step > 0 ? next() : prev();
    return page_ != before;
}

int pagerBottom(int top, int screenBottom, int footerHeight, int rowHeight, int count) {
    int fit = (screenBottom - top) / std::max(1, rowHeight);
    return count <= fit ? screenBottom : screenBottom - footerHeight;
}

int Pager::itemAt(int y) const {
    if (y < top_) return -1;
    int row = (y - top_) / rowHeight_;
    if (row >= perPage_) return -1;
    int idx = first() + row;
    return idx < count_ ? idx : -1;
}

std::string elapsedText(int seconds) {
    char buf[16];
    std::snprintf(buf, sizeof buf, "%d:%02d", seconds / 60, seconds % 60);
    return buf;
}

int busyPercent(long long now, long long total, int elapsedSeconds) {
    if (total > 0) return static_cast<int>(std::min(100LL, now * 100 / total));
    // 95 * (1 - e^(-t/40)): half way after ~30 s, 90 % after ~2 min
    return static_cast<int>(95.0 * (1.0 - std::exp(-elapsedSeconds / 40.0)));
}

std::string sizeText(long long bytes) {
    if (bytes <= 0) return "";
    const long long kb = (bytes + 1023) / 1024;
    if (kb < 1024) return std::to_string(kb) + " kB";
    const long long tenths = (bytes * 10 + 512 * 1024) / (1024 * 1024);
    return std::to_string(tenths / 10) + T("decimal_point") + std::to_string(tenths % 10) + " MB";
}

std::string fileFormat(const std::string& filename) {
    size_t dot = filename.rfind('.');
    if (dot == std::string::npos) return "";
    std::string ext = filename.substr(dot + 1);
    for (char& c : ext)
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    return ext;
}

std::string bookFormat(const BookStore& store, const Book& b) {
    const bool file = store.fileExists(b);
    std::string format = file ? fileFormat(b.filename) : b.formats == NO_FORMATS ? "" : b.formats;
    std::string size = sizeText(file ? store.fileSize(b) : b.size);
    return format + (format.empty() || size.empty() ? "" : " ") + size;
}

std::string formatCounts(const std::vector<std::string>& filenames) {
    std::map<std::string, int> counts;
    for (const auto& f : filenames) ++counts[fileFormat(f)];
    std::vector<std::string> parts;
    for (const auto& c : counts)
        if (!c.first.empty()) parts.push_back(std::to_string(c.second) + "× " + c.first);
    return joinList(parts);
}

std::string withFormats(const std::string& title, const std::string& formats) {
    return formats.empty() || formats == NO_FORMATS ? title : title + " (" + formats + ")";
}

std::string workSubtitle(bool borrowed, const std::string& formats, const std::string& authors) {
    std::string s = borrowed ? T("borrowed_mark") : "";
    for (const std::string& part : {formats == NO_FORMATS ? std::string() : formats, authors})
        if (!part.empty()) s += (s.empty() ? "" : " · ") + part;
    return s;
}

std::string bookStatus(const BookStore& store, const Book& b, long long now) {
    std::string s = store.fileExists(b) ? T("downloaded") : T("not_downloaded");
    long long end = 0;
    if (store.isExpired(b, now))
        s += std::string(" · ") + T("expired");
    else if (parseTime(b.endTime, end))
        s += " · " + Tf("expires", formatDate(end).c_str());
    const std::string format = bookFormat(store, b);
    if (!format.empty()) s += " · " + format;
    return s;
}

std::string loansUpdatedText(long long updated) {
    if (updated <= 0) return "";
    std::time_t t = static_cast<std::time_t>(updated);
    const std::tm* local = std::localtime(&t);  // not formatDate(): its UTC day may differ from the local one
    char buf[32];
    if (!local || !std::strftime(buf, sizeof buf, "%d.%m.%Y %H:%M", local)) return "";
    return Tf("loans_updated", buf);
}

int expiringSoon(BookStore& store, long long now, int days) {
    int n = 0;
    for (const Book* b : store.visible()) {
        long long end = 0;
        if (!store.isExpired(*b, now) && parseTime(b->endTime, end) && end - now <= days * 86400LL) ++n;
    }
    return n;
}

std::string expiringText(BookStore& store, long long now, int days) {
    const int n = expiringSoon(store, now, days);
    long long end = 0;
    if (n == 0) return "";
    const Book* b = store.visible(now).front();  // the active loan that ends first
    if (!parseTime(b->endTime, end)) return "";
    const std::string day = formatDate(end).substr(0, 6);  // "24.12.", the year is clear
    return n == 1 ? Tf("expiring_one", day.c_str(), b->title.c_str())
                  : Tf("expiring_more", day.c_str(), n - 1, b->title.c_str());
}

namespace {
bool startsWith(const std::string& s, const char* prefix) { return s.compare(0, std::strlen(prefix), prefix) == 0; }
int curlCode(const std::string& err) { return startsWith(err, "curl ") ? std::atoi(err.c_str() + 5) : -1; }
}  // namespace

std::string errorText(const std::string& err) {
    int curl = curlCode(err);
    if (err == "bad_login") return T("bad_login");
    if (err == "pending") return T("pending");
    if (err == "bad signature") return T("err_update_signature");
    if (err == "invalid download") return T("err_update_file");
    if (err == "bad libraries") return T("err_libraries");
    if (curl == 28) return T("timeout");
    if (curl != 35 && isConnectionError(err)) return T("err_no_server");
    if (curl == 35 || curl == 51 || curl == 53 || curl == 58 || curl == 60 || curl == 77 || curl == 83)
        return T("err_tls");
    if (curl == 23 || startsWith(err, "cannot write") || startsWith(err, "write failed") ||
        startsWith(err, "rename failed"))
        return T("err_storage");
    if (startsWith(err, "Palmknihy: ") || (startsWith(err, "HTTP 5") && err.size() >= 8))
        return T("err_server");
    return Tf("error", err.c_str());
}

bool isConnectionError(const std::string& err) {
    switch (curlCode(err)) {
        case 5: case 6: case 7:              // name or server not found
        case 16: case 18: case 92:           // cut off in the middle
        case 28:                             // timeout, also a stalled download
        case 35: case 52: case 55: case 56:  // lost while connecting, waiting, sending, receiving
            return true;
        default:
            return false;
    }
}

std::string catalogErrorText(const std::string& err) {
    int curl = curlCode(err);
    if (err == "cat_bad_login") return T("bad_cat_login");
    if (err == "cat_bot_check") return T("err_bot_check");
    if (err == "cat_captcha") return T("err_captcha");
    if (err == "cat_country") return T("err_country");
    if (err == "cat_borrow") return T("err_borrow");
    if (err == "cat_notice") return T("err_notice");
    if (err == "cat_session") return T("err_session");
    if (err == "cat_no_csrf" || startsWith(err, "Katalog: ")) return T("err_catalog");
    if (curl == 5 || curl == 6 || curl == 7 || curl == 56) return T("err_no_catalog");
    return errorText(err);
}

bool borrowOutcomeUnknown(bool posted, const std::string& err) {
    return posted && (err == "cancelled" || startsWith(err, "curl "));
}

std::string bookCount(int n) {
    return Tf(n == 1 ? "books_one" : n >= 2 && n <= 4 ? "books_few" : "books_many", n);
}

std::string quotaText(const LoanQuota& q) {
    if (!q.known()) return std::string();
    if (q.limit < 0) return Tf("quota_active", q.active);
    return Tf("quota_borrowed", q.active, q.limit);
}

std::vector<std::string> splitPages(const std::string& text, const std::function<bool(const std::string&)>& fits) {
    std::vector<std::string> pages;
    size_t start = text.find_first_not_of(' ');
    while (start != std::string::npos) {
        std::vector<size_t> ends;  // where the page may end
        for (size_t p = text.find(' ', start); p != std::string::npos; p = text.find(' ', p + 1)) ends.push_back(p);
        ends.push_back(text.size());
        size_t lo = 0, hi = ends.size() - 1;  // the longest piece that fits, at least one word
        while (lo < hi) {
            size_t mid = (lo + hi + 1) / 2;
            if (fits(text.substr(start, ends[mid] - start))) lo = mid;
            else hi = mid - 1;
        }
        pages.push_back(text.substr(start, ends[lo] - start));
        start = text.find_first_not_of(' ', ends[lo]);
    }
    return pages;
}

std::string joinList(const std::vector<std::string>& items) {
    std::string out;
    for (const auto& s : items)
        if (!s.empty()) out += (out.empty() ? "" : ", ") + s;
    return out;
}

std::string quotaQuestion(const LoanQuota& q) {
    if (!q.known() || q.limit < 0) return std::string();
    return Tf("quota_left_q", std::max(0, q.limit - q.active), q.limit);
}

std::string withQuota(const std::string& title, const LoanQuota& q) {
    std::string left = quotaText(q);
    return left.empty() ? title : title + " · " + left;
}

std::string feedbackUrl(Feedback kind, const std::string& model, const std::string& firmware,
                        const std::string& version, const std::string& library) {
    const std::string form = std::string("https://github.com/misko903/knihovnicek/issues/new?template=") +
                             (kind == Feedback::Bug ? "chyba.yml" : kind == Feedback::Works ? "funguje.yml" : "napad.yml");
    auto withDetails = [&](bool withFirmware) {
        std::string url = form;
        auto add = [&url](const char* field, const std::string& value) {
            if (!value.empty()) url += std::string("&") + field + "=" + urlEncode(value);
        };
        add("model", model);
        if (kind != Feedback::Idea && withFirmware) add("firmware", firmware);
        add("version", version);
        add("library", library);
        return url;
    };
    std::string url = withDetails(true);
    if (url.size() > QR_MAX_BYTES) url = withDetails(false);
    return url.size() > QR_MAX_BYTES ? form : url;
}

}  // namespace kn
