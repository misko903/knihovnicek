#include "view.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "i18n.h"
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

std::string bookStatus(const BookStore& store, const Book& b, long long now) {
    std::string s = store.fileExists(b) ? T("downloaded") : T("not_downloaded");
    long long end = 0;
    if (store.isExpired(b, now))
        s += std::string(" · ") + T("expired");
    else if (parseTime(b.endTime, end))
        s += " · " + Tf("expires", formatDate(end).c_str());
    return s;
}

}  // namespace kn
