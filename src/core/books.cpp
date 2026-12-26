#include "books.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <memory>
#include <utility>

#include "cJSON.h"
#include "util.h"

namespace kn {

const char* const NO_FORMATS = "?";

namespace {

const char* statusName(Status s) {
    switch (s) {
        case Status::Ok: return "ok";
        case Status::Deleted: return "deleted";
        default: return "new";
    }
}

Status statusFrom(const std::string& s) {
    if (s == "ok") return Status::Ok;
    if (s == "deleted") return Status::Deleted;
    return Status::New;
}

std::string str(const cJSON* obj, const char* key) {
    const cJSON* v = cJSON_GetObjectItemCaseSensitive(obj, key);
    return cJSON_IsString(v) && v->valuestring ? v->valuestring : "";
}

long long number(const cJSON* obj, const char* key, long long fallback) {
    const cJSON* v = cJSON_GetObjectItemCaseSensitive(obj, key);
    return cJSON_IsNumber(v) ? static_cast<long long>(v->valuedouble) : fallback;
}

std::string titleKey(const std::string& s) {
    std::string key;
    for (char c : toLower(s))
        if (static_cast<unsigned char>(c) >= 0x80 || std::isalnum(static_cast<unsigned char>(c))) key += c;
    return key;
}

}  // namespace

bool sameTitle(const std::string& a, const std::string& b) {
    std::string key = titleKey(a);
    return !key.empty() && key == titleKey(b);
}

long long matchLoan(const std::vector<Rent>& rents, PendingLoan& p, long long now) {
    std::vector<long long> titled, added;
    for (const Rent& r : rents) {
        long long end = 0;
        if (parseTime(r.endTime, end) && end < now) continue;
        auto old = p.before.find(r.palmId);
        if (old != p.before.end() && old->second == r.endTime) continue;
        if (sameTitle(r.title, p.title)) titled.push_back(r.palmId);
        if (p.known && old == p.before.end()) added.push_back(r.palmId);
    }
    if (titled.size() == 1) return titled[0];
    if (titled.empty() && added.size() == 1) return added[0];
    if (!p.known) {
        for (const Rent& r : rents) p.before[r.palmId] = r.endTime;
        p.known = true;
    }
    return 0;
}

BookStore::BookStore(Fs fs) : fs_(std::move(fs)) {}

bool BookStore::load(const std::string& json) {
    books_.clear();
    std::unique_ptr<cJSON, void (*)(cJSON*)> j(cJSON_Parse(json.c_str()), cJSON_Delete);
    if (!j || !cJSON_IsObject(j.get())) return false;
    const cJSON* item = nullptr;
    cJSON_ArrayForEach(item, j.get()) {
        if (!cJSON_IsObject(item)) continue;
        Book b;
        b.palmId = number(item, "palm_id", 0);
        if (b.palmId == 0) continue;
        b.variantPalmId = number(item, "variant_palm_id", 1);
        b.title = str(item, "title");
        b.authors = str(item, "authors");
        b.endTime = str(item, "end_time");
        b.filename = str(item, "filename");
        b.dir = str(item, "dir");
        b.status = statusFrom(str(item, "status"));
        b.workId = number(item, "work_id", 0);
        b.catalog = str(item, "catalog");
        b.formats = str(item, "formats");
        b.size = number(item, "size", 0);
        b.account = str(item, "account");
        books_[b.palmId] = b;
    }
    return true;
}

std::string BookStore::save() const {
    std::unique_ptr<cJSON, void (*)(cJSON*)> j(cJSON_CreateObject(), cJSON_Delete);
    for (const auto& kv : books_) {
        const Book& b = kv.second;
        cJSON* o = cJSON_CreateObject();
        cJSON_AddNumberToObject(o, "palm_id", static_cast<double>(b.palmId));
        cJSON_AddNumberToObject(o, "variant_palm_id", static_cast<double>(b.variantPalmId));
        cJSON_AddStringToObject(o, "title", b.title.c_str());
        cJSON_AddStringToObject(o, "authors", b.authors.c_str());
        cJSON_AddStringToObject(o, "end_time", b.endTime.c_str());
        cJSON_AddStringToObject(o, "filename", b.filename.c_str());
        cJSON_AddStringToObject(o, "dir", b.dir.c_str());
        cJSON_AddStringToObject(o, "status", statusName(b.status));
        if (!b.formats.empty()) cJSON_AddStringToObject(o, "formats", b.formats.c_str());
        if (b.size > 0) cJSON_AddNumberToObject(o, "size", static_cast<double>(b.size));
        if (!b.account.empty()) cJSON_AddStringToObject(o, "account", b.account.c_str());
        if (b.workId) {
            cJSON_AddNumberToObject(o, "work_id", static_cast<double>(b.workId));
            cJSON_AddStringToObject(o, "catalog", b.catalog.c_str());
        }
        cJSON_AddItemToObject(j.get(), std::to_string(b.palmId).c_str(), o);
    }
    char* s = cJSON_Print(j.get());
    std::string out = s ? s : "{}";
    cJSON_free(s);
    return out;
}

void BookStore::merge(const std::vector<Rent>& rents, long long now, const std::string& account) {
    // a deleted loan stays as a marker while Palmknihy lists it (also after it expires),
    // so it does not come back as new; once expired and gone from the answer it is forgotten
    for (auto it = books_.begin(); it != books_.end();) {
        long long id = it->first;
        bool listed = std::any_of(rents.begin(), rents.end(), [id](const Rent& r) { return r.palmId == id; });
        if (it->second.account == account && it->second.status == Status::Deleted && !listed && isExpired(it->second, now))
            it = books_.erase(it);
        else
            ++it;
    }
    for (const Rent& r : rents) {
        Book& b = books_[r.palmId];
        long long end = 0, held = 0;
        if (b.palmId && b.account != account && parseTime(b.endTime, held) &&
            (!parseTime(r.endTime, end) || end < held))
            continue;  // another account has it for longer
        b.account = account;
        if (isExpired(b, now) && parseTime(r.endTime, end) && end >= now) {
            // borrowed again under the same number: a new loan, to be downloaded like any other
            // (the old file stays until the download replaces it)
            b.status = Status::New;
            b.filename.clear();
        }
        b.palmId = r.palmId;
        b.variantPalmId = r.variantPalmId;
        b.title = r.title.empty() ? (b.title.empty() ? "?" : b.title) : r.title;
        b.authors = r.authors;
        if (!r.endTime.empty()) b.endTime = r.endTime;
        if (!r.formats.empty()) {
            b.formats = r.formats;
            b.size = r.size;
        }
    }
}

namespace {
std::vector<Book*> byTitle(std::vector<Book*> list) {
    std::stable_sort(list.begin(), list.end(),
                     [](const Book* a, const Book* b) { return toLower(a->title) < toLower(b->title); });
    return list;
}
}  // namespace

std::vector<Book*> BookStore::visible(long long now) {
    std::vector<Book*> list;
    for (auto& kv : books_)
        if (kv.second.status != Status::Deleted) list.push_back(&kv.second);
    list = byTitle(std::move(list));
    // active loans by their end, then those without a date, then the expired ones from the latest
    auto key = [this, now](const Book* b) {
        long long end = 0;
        if (!parseTime(b->endTime, end)) return std::make_pair(1, 0LL);
        return isExpired(*b, now) ? std::make_pair(2, -end) : std::make_pair(0, end);
    };
    std::stable_sort(list.begin(), list.end(), [&key](const Book* a, const Book* b) { return key(a) < key(b); });
    return list;
}

std::vector<Book*> BookStore::deletedLoans(long long now) {
    std::vector<Book*> list;
    for (auto& kv : books_)
        if (kv.second.status == Status::Deleted && !isExpired(kv.second, now)) list.push_back(&kv.second);
    return byTitle(std::move(list));
}

std::vector<Book*> BookStore::toDownload(long long now) {
    std::vector<Book*> list;
    for (Book* b : visible(now))
        if (!isExpired(*b, now) && !fileExists(*b)) list.push_back(b);
    return list;
}

bool BookStore::isExpired(const Book& b, long long now) const {
    long long t = 0;
    return parseTime(b.endTime, t) && t < now;
}

std::string BookStore::filePath(const Book& b) const {
    return b.filename.empty() ? "" : b.dir + "/" + b.filename;
}

bool BookStore::fileExists(const Book& b) const {
    return !b.filename.empty() && fs_.exists && fs_.exists(filePath(b));
}

long long BookStore::fileSize(const Book& b) const { return fileExists(b) && fs_.size ? fs_.size(filePath(b)) : 0; }

std::vector<long long> BookStore::formatsKnown() const {
    std::vector<long long> ids;
    for (const auto& kv : books_)
        if (!kv.second.formats.empty() || fileExists(kv.second)) ids.push_back(kv.first);
    return ids;
}

void BookStore::setFormats(long long palmId, const std::string& formats) {
    Book* b = find(palmId);
    if (!b || formats.empty() || !(b->formats.empty() || b->formats == NO_FORMATS)) return;
    b->formats = formats;
}

Book* BookStore::find(long long palmId) {
    auto it = books_.find(palmId);
    return it == books_.end() ? nullptr : &it->second;
}

void BookStore::link(long long palmId, long long workId, const std::string& catalog) {
    Book* b = find(palmId);
    if (!b) return;
    b->workId = workId;
    b->catalog = catalog;
}

Book* BookStore::forWork(long long workId, const std::string& catalog, const std::string& title, long long now) {
    Book* titled = nullptr;
    int count = 0;
    for (auto& kv : books_) {
        Book& b = kv.second;
        if (isExpired(b, now)) continue;
        if (b.workId && b.workId == workId && b.catalog == catalog) return &b;
        if (!b.workId && sameTitle(b.title, title)) {
            titled = &b;
            ++count;
        }
    }
    return count == 1 ? titled : nullptr;
}

std::map<long long, std::string> BookStore::endTimes(const std::string& account) const {
    std::map<long long, std::string> out;
    for (const auto& kv : books_)
        if (kv.second.account == account) out[kv.first] = kv.second.endTime;
    return out;
}

void BookStore::renameAccount(const std::string& from, const std::string& to) {
    for (auto& kv : books_)
        if (kv.second.account == from) kv.second.account = to;
}

bool BookStore::manyAccounts() const {
    const Book* first = nullptr;
    for (const auto& kv : books_) {
        const Book& b = kv.second;
        if (b.status == Status::Deleted) continue;
        if (first && first->account != b.account) return true;
        first = &b;
    }
    return false;
}

void BookStore::markDownloaded(long long palmId, const std::string& filename, const std::string& dir) {
    Book* b = find(palmId);
    if (!b) return;
    b->filename = filename;
    b->dir = dir;
    b->status = Status::Ok;
}

void BookStore::removeFile(Book& b) {
    if (fileExists(b) && fs_.remove) fs_.remove(filePath(b));
    b.filename.clear();
}

void BookStore::deleteBook(long long palmId, long long now) {
    Book* b = find(palmId);
    if (!b) return;
    (void)now;  // expired or not, it is hidden; merge forgets it once Palmknihy stops listing it
    removeFile(*b);
    b->status = Status::Deleted;
}

int BookStore::cleanExpired(long long now) {
    int removed = 0;
    for (auto& kv : books_) {
        Book& b = kv.second;
        if (!isExpired(b, now) || b.status == Status::Deleted) continue;
        if (fileExists(b)) ++removed;
        removeFile(b);
        b.status = Status::Deleted;
    }
    return removed;
}

}  // namespace kn
