// Catalogue of the library: choosing it, searching and the detail of a book.
#include "app_internal.h"

#include <algorithm>
#include <cstdlib>

#include "dawinci.h"
#include "fsutil.h"
#include "i18n.h"
#include "katalog_client.h"
#include "library_find.h"
#include "palm_client.h"
#include "portal.h"
#include "util.h"

namespace kn {

namespace {

const char* const COVER_PATH = "/tmp/knihovnicek-cover.jpg";  // LoadJPEG reads only files

void bookTimer() {
    if (theApp) theApp->pollBook();
}

void formatsTimer() {
    if (theApp) theApp->pollFormats();
}

std::string formatsKey(long long palmId, const std::string& record) {
    return palmId > 0 ? std::to_string(palmId) : record;
}

}  // namespace

std::string browserPath() {
    for (const char* path : {"/usr/bin/browser.app", "/ebrmain/bin/browser.app"})
        if (fileExistsOnDisk(path)) return path;
    return "";
}

KatalogClient& App::katalog() {
    const std::string& url = settings_.catUrl;
    std::string user = settings_.catLogin();
    if (!katalog_ || !katalog_->sameAs(url, user, settings_.catPassword)) {
        katalog_.reset(new KatalogClient(settings_.catalog(), user, settings_.catPassword, appLog));
    }
    return *katalog_;
}

namespace {
enum CatalogMenu { FIND_CATALOG = 1, SLOVAK_CATALOGS, CZECH_CATALOGS, PORTAL_CATALOG, CUSTOM_CATALOG };
const size_t MENU_LIBRARIES = 10;  // the menu of a PB634 shows 11 items, more of them scroll

std::string menuMark(bool current, const std::string& text) { return (current ? "• " : "") + text; }
}  // namespace

void App::showLibraries() {
    if (settings_.savedLibraries.empty() && settings_.catUrl.empty()) {
        chooseCatalog();
        return;
    }
    librariesFrom_ = screen_;
    show(Screen::Libraries);
}

// The libraries are too many for one menu: find one by its town, or go through the regions.
void App::chooseCatalog() {
    const std::string& url = settings_.catUrl;
    bool known = !catalogName(url).empty(), portal = url == PORTAL_URL, czech = catalogCzech(url);
    std::vector<std::pair<int, std::string>> items = {
        {FIND_CATALOG, T("cat_find")},
        {SLOVAK_CATALOGS, menuMark(known && !czech, T("cat_slovak"))},
        {CZECH_CATALOGS, menuMark(known && czech && !portal, T("cat_czech"))},
        {PORTAL_CATALOG, menuMark(portal, T("cat_portal"))},
        {CUSTOM_CATALOG, menuMark(!known && !url.empty(), T("cat_custom"))}};
    popupMenu(T("cat_url"), items, lastTapX_, lastTapY_, [this](int index) {
        draw();
        if (index == FIND_CATALOG) {
            findLibrary("");
        } else if (index == SLOVAK_CATALOGS || index == CZECH_CATALOGS) {
            chooseRegion(index == CZECH_CATALOGS);
        } else if (index == PORTAL_CATALOG) {
            saveKnownCatalog(PORTAL_URL);
        } else if (index == CUSTOM_CATALOG) {
            // where to find addresses first, then the keyboard
            dialog(ICON_INFORMATION, T("cat_custom_info"), T("continue"), T("cancel"), nullptr, [this](int button) {
                draw();
                if (button == 1) editCatalogUrl();
            });
        }
    });
}

void App::findLibrary(const std::string& text) {
    keyboard(T("cat_find_title"), text, false, [this](bool ok, const std::string& query) {
        draw();
        if (!ok || query.empty()) return;
        const std::vector<const KnownCatalog*> found = findLibraries(query);
        appLog("libraries found: %d", static_cast<int>(found.size()));
        if (!found.empty() && found.size() <= MENU_LIBRARIES) {
            chooseKnownCatalog(query, found);
            return;
        }
        dialog(ICON_INFORMATION, T(found.empty() ? "cat_find_none" : "cat_find_many"), T("continue"), T("cancel"), nullptr,
               [this, query](int button) {
                   draw();
                   if (button == 1) findLibrary(query);
               });
    });
}

void App::chooseRegion(bool czech) {
    const std::vector<std::string> regions = catalogRegions(czech);
    std::string region = catalogRegion(settings_.catUrl);
    std::vector<std::pair<int, std::string>> items;
    for (size_t i = 0; i < regions.size(); ++i)
        items.push_back({static_cast<int>(i) + 1, menuMark(region == regions[i], regions[i])});
    popupMenu(T(czech ? "cat_czech" : "cat_slovak"), items, lastTapX_, lastTapY_, [this, regions](int index) {
        draw();
        if (index >= 1 && index <= static_cast<int>(regions.size())) chooseRegionCatalog(regions[index - 1]);
    });
}

void App::chooseRegionCatalog(const std::string& region) {
    std::vector<const KnownCatalog*> own;
    for (const KnownCatalog& c : knownCatalogs())
        if (region == c.region) own.push_back(&c);
    chooseKnownCatalog(region, own);
}

void App::chooseKnownCatalog(const std::string& header, const std::vector<const KnownCatalog*>& found) {
    std::vector<std::pair<std::string, std::string>> list;  // not the pointers: a new list may replace the catalogues meanwhile
    for (const KnownCatalog* c : found) list.push_back({c->url, c->name});
    chooseCatalogPage(header, list, 0);
}

// A region may have more libraries than one menu shows: the last item opens the next ones, after the last the first.
void App::chooseCatalogPage(const std::string& header, const std::vector<std::pair<std::string, std::string>>& list,
                            size_t first) {
    const size_t end = std::min(first + MENU_LIBRARIES, list.size());
    const bool paged = list.size() > MENU_LIBRARIES;
    std::vector<std::pair<int, std::string>> items;
    for (size_t i = first; i < end; ++i)
        items.push_back({static_cast<int>(i - first) + 1, menuMark(settings_.catUrl == list[i].first, list[i].second)});
    const int count = static_cast<int>(items.size()), next = count + 1;
    std::string title = header;
    if (paged) {
        items.push_back({next, T("cat_more")});
        title += " (" + std::to_string(first / MENU_LIBRARIES + 1) + "/" +
                 std::to_string((list.size() + MENU_LIBRARIES - 1) / MENU_LIBRARIES) + ")";
    }
    popupMenu(title, items, lastTapX_, lastTapY_, [this, header, list, first, end, count, next, paged](int index) {
        draw();
        if (index >= 1 && index <= count) saveKnownCatalog(list[first + index - 1].first);
        else if (paged && index == next) chooseCatalogPage(header, list, end < list.size() ? end : 0);
    });
}

void App::saveKnownCatalog(const std::string& url) { saveCatalog(url, catalogDawinci(url)); }

void App::editCatalogUrl() {
    keyboard(T("cat_address"), settings_.catUrl, false, [this](bool ok, const std::string& text) {
        draw();
        if (!ok || text.empty()) return;
        CatalogUrl u;
        if (!parseCatalogUrl(text, u)) {
            appLog("catalog address refused");
            info(ICON_WARNING, T("bad_cat_url"));
            return;
        }
        if (!catalogName(u.text()).empty() || isDawinci(u)) saveKnownCatalog(u.text());
        else detectCatalog(u);
    });
}

void App::detectCatalog(const CatalogUrl& u) {
    if (!online()) return;
    auto client = std::make_shared<KatalogClient>(u, "", "", appLog);
    auto system = std::make_shared<CatalogSystem>(CatalogSystem::Unknown);
    std::string url = u.text();
    run(T("cat_checking"),
        [client, system](Task& t, std::string& err) {
            client->setCancel(&t.cancel);
            return client->detect(*system, err);
        },
        [this, system, url](bool ok, const std::string& err) {
            draw();
            if (err == "cancelled") return;
            if (ok && *system != CatalogSystem::Unknown) {
                saveCatalog(url, *system == CatalogSystem::Dawinci);
                return;
            }
            if (err == "cat_captcha") {  // only Tritius has it
                saveCatalog(url, false);
                info(ICON_INFORMATION, catalogErrorText(err));
                return;
            }
            if (!ok) appLog("catalog not checked: %s", err.c_str());
            std::string why = ok ? std::string(T("cat_unknown_system")) : T("cat_not_checked") + std::string("\n") + catalogErrorText(err);
            dialog(ICON_WARNING, why, T("cancel"), T("cat_save_anyway"), nullptr, [this, url](int button) {
                draw();
                if (button == 2) saveCatalog(url, false);
            });
        });
}

void App::leaveCatalog() {
    katalog_.reset();      // the system may be another one at the same address
    quota_ = LoanQuota();  // loans of the other library
    pending_.clear();
    if (!loansProblem_.empty()) loansKnown_ = false;  // may be true only for the account used so far
}

void App::chooseAccount(const SavedLibrary& account) {
    screen_ = librariesFrom_;
    startPage_ = 0;
    pager_.reset();
    settings_.choose(account);
    // the list of libraries may know better now what the library runs on
    saveCatalog(account.url, catalogName(account.url).empty() ? account.dawinci : catalogDawinci(account.url));
}

namespace {
enum AccountStep { ACCOUNT_CARD, ACCOUNT_LIBRARY_PASSWORD, ACCOUNT_EMAIL, ACCOUNT_PALM_PASSWORD, ACCOUNT_DONE };
}  // namespace

void App::addAccount() {
    const bool noLogin = settings_.searchOnly() || settings_.catWebOnly;  // the app does not log in there
    const char* logins = noLogin ? "account_palm_logins" : settings_.dawinci() ? "account_card_logins" : "account_email_logins";
    dialog(ICON_INFORMATION, Tf("account_info", T(logins)), T("continue"), T("cancel"), nullptr, [this](int button) {
        draw();
        if (button != 1) return;
        auto a = std::make_shared<SavedLibrary>();
        a->url = settings_.catUrl;
        a->dawinci = settings_.catDawinci;
        askAccount(a, ACCOUNT_CARD);
    });
}

void App::askAccount(std::shared_ptr<SavedLibrary> a, int step) {
    const bool noLogin = settings_.searchOnly() || settings_.catWebOnly, card = settings_.dawinci() && !noLogin;
    if (step == ACCOUNT_CARD && !card) ++step;
    if (step == ACCOUNT_LIBRARY_PASSWORD && noLogin) ++step;
    if (step == ACCOUNT_PALM_PASSWORD) {  // two cards may send their loans to one Palmknihy account
        const PalmLogin known = settings_.palmLogin(a->palm.email);
        if (toLower(known.email) == toLower(a->palm.email)) {
            a->palm = known;
            ++step;
        }
        if (settings_.hasAccount(*a)) {
            info(ICON_WARNING, T("account_exists"));
            return;
        }
    }
    if (step == ACCOUNT_DONE) {
        settings_.choose(*a);
        leaveCatalog();
        loansKnown_ = false;
        saveSettings();
        appLog("account added");
        draw();
        info(ICON_INFORMATION, T("account_added"));
        return;
    }
    const char* title = step == ACCOUNT_CARD ? "cat_card"
                        : step == ACCOUNT_LIBRARY_PASSWORD ? (card ? "cat_card_pass" : "cat_pass")
                        : step == ACCOUNT_EMAIL ? "email" : "password";
    const bool secret = step == ACCOUNT_LIBRARY_PASSWORD || step == ACCOUNT_PALM_PASSWORD;
    keyboard(T(title), "", secret, [this, a, step](bool ok, const std::string& text) {
        draw();
        if (!ok || text.empty()) return;
        (step == ACCOUNT_CARD ? a->card : step == ACCOUNT_LIBRARY_PASSWORD ? a->password
         : step == ACCOUNT_EMAIL ? a->palm.email : a->palm.password) = text;
        askAccount(a, step + 1);
    });
}

void App::saveCatalog(const std::string& url, bool dawinci) {
    settings_.setCatalog(url, dawinci);
    leaveCatalog();
    saveSettings();
    if (screen_ == Screen::Libraries) {  // a library has just been added there
        const bool askLogin = !settings_.searchOnly() && !settings_.catWebOnly && !settings_.hasCatLogin();
        screen_ = askLogin ? Screen::Settings : librariesFrom_;  // its password is entered in Settings
        pager_.reset();
    }
    appLog("catalog: %s%s", url.c_str(), settings_.dawinci() ? " (DaWinci)" : "");
    if (settings_.catWebOnly) showWebCatalog();
    else draw();
}

// "Výsledkov: 42 · požičané 1 z 10"
std::string App::resultsTitle() const {
    return withQuota(Tf("results", results_.total), quota_);
}

void App::showWebCatalog() {
    showAddress(Tf("cat_web_only", settings_.catUrl.c_str()), settings_.catUrl, true);
}

void App::searchOnWeb() {
    keyboard(T("search_title"), "", false, [this](bool ok, const std::string& query) {
        draw();
        if (ok) openBrowser(webSearchUrl(settings_.catUrl, query));  // nothing typed: the catalogue itself
    });
}

// The browser is another task: this application goes on below it and is there again when it is closed.
void App::openBrowser(const std::string& url) {
    if (!online()) return;
    draw();  // instead of the message about connecting
    const std::string browser = browserPath();
    const int rc = browser.empty() ? -1 : OpenBook(browser.c_str(), url.c_str(), 0);
    appLog("browser %s rc=%d: %s", browser.c_str(), rc, stripQuery(url).c_str());
    if (rc != 0) info(ICON_WARNING, T("web_failed"));
}

bool App::canSearch() {
    if (settings_.catUrl.empty()) {
        info(ICON_INFORMATION, T("no_cat_url"));
        return false;
    }
    if (settings_.catWebOnly) {
        showWebCatalog();
        return false;
    }
    return true;
}

void App::openSearch() {
    if (!canSearch()) return;
    if (settings_.searchHistory.empty()) searchDialog("");
    else show(Screen::Search);
}

void App::searchDialog(const std::string& text) {
    keyboard(T("search_title"), text, false, [this](bool ok, const std::string& query) {
        draw();
        if (ok && !trim(query).empty()) runSearch(trim(query), 1);
    });
}

void App::runSearch(const std::string& query, int page, int step) {
    if (page == 1) {
        settings_.rememberSearch(query);
        saveSettings();
    }
    if (!online()) return;
    KatalogClient* k = &katalog();
    auto result = std::make_shared<SearchResult>();
    run(T("searching"),
        [k, query, page, step, result](Task& t, std::string& err) {
            k->setCancel(&t.cancel);
            return k->search(query, page, *result, err, step);
        },
        [this, result](bool ok, const std::string& err) {
            if (!ok) {
                draw();
                if (err != "cancelled") {
                    appLog("search failed: %s", err.c_str());
                    info(ICON_WARNING, catalogErrorText(err));
                }
                return;
            }
            appLog("search: %d e-books, page %d/%d", static_cast<int>(result->works.size()), result->page,
                   result->pages);
            if (result->works.empty() && result->first == 1 && result->last >= result->pages) {
                draw();
                const std::string query = result->query;
                dialog(ICON_INFORMATION, T("no_results"), T("search_edit"), T("close"), nullptr,
                       [this, query](int button) {
                           draw();
                           if (button == 1) searchDialog(query);
                       });
                return;
            }
            results_ = *result;
            show(Screen::Results);
        });
}

void App::openDetail(const Work& w) {
    work_ = w;
    detailFrom_ = screen_ == Screen::Later ? Screen::Later : Screen::Results;
    resultsPage_ = pager_ ? pager_->page() : 0;
    appLog("detail: work %lld, book %lld", w.workId, w.palmId);
    descPage_ = 0;
    loadBook();  // first: it forgets the previous book
    show(Screen::Detail);
    detailShown_ = std::chrono::steady_clock::now();
}

void App::closeDetail() {
    if (detailFrom_ == Screen::Later && later_.of(settings_.catUrl).empty()) {
        show(Screen::Main);
        return;
    }
    startPage_ = resultsPage_;
    show(detailFrom_);
}

App::Row App::workRow(const Work& w) {
    bool borrowed = isBorrowed(w);
    Row row{w.title.empty() ? std::string("?") : w.title, "", [this, w] { openDetail(w); },
            borrowed ? Icon::BookFull : Icon::BookEmpty, nullptr};
    row.palmId = w.palmId;
    if (w.palmId <= 0 && settings_.dawinci()) row.record = dwRecordUrl(settings_.catalog(), w.workId);
    auto known = formatsOf_.find(formatsKey(row.palmId, row.record));
    row.subtitle = workSubtitle(borrowed, known == formatsOf_.end() ? "" : known->second, joinAuthors(w.authors));
    return row;
}

bool App::takeFormats() {
    if (!formatsJob_) return false;
    std::lock_guard<std::mutex> lock(formatsJob_->mutex);
    const bool any = !formatsJob_->found.empty();
    for (const auto& f : formatsJob_->found) formatsOf_[f.first] = f.second;
    formatsJob_->found.clear();
    return any;
}

// Called after each drawing, so it always asks for the page on the screen only.
void App::loadFormats() {
    std::vector<std::pair<long long, std::string>> books;
    if ((screen_ == Screen::Results || screen_ == Screen::Later) && pager_) {
        for (int i = pager_->first(); i < pager_->first() + pager_->perPage() && i < static_cast<int>(rows_.size()); ++i) {
            const std::string key = formatsKey(rows_[i].palmId, rows_[i].record);
            if (!key.empty() && !formatsOf_.count(key)) books.emplace_back(rows_[i].palmId, rows_[i].record);
        }
    }
    if (formatsJob_) {
        const auto& asked = formatsJob_->books;
        if (!books.empty() && std::all_of(books.begin(), books.end(), [&asked](const std::pair<long long, std::string>& b) {
                return std::find(asked.begin(), asked.end(), b) != asked.end();
            }))
            return;  // they are on the way
        formatsJob_->cancel = true;
        formatsJob_.reset();
    }
    // Wi-Fi is never switched on for this: the list for later opens without it
    if (books.empty() || (QueryNetwork() & NET_CONNECTED) == 0) return;
    auto job = std::make_shared<FormatsJob>();
    job->books = books;
    formatsJob_ = job;
    std::thread([job] {
        Http http;
        http.setCancel(&job->cancel);
        for (const auto& b : job->books) {
            std::string formats, err;
            if (job->cancel) break;
            if (!fetchFormats(http, b.first, b.second, formats, err)) {
                if (job->cancel) break;
                appLog("formats %s: %s", formatsKey(b.first, b.second).c_str(), err.c_str());
                if (isConnectionError(err)) break;
                continue;
            }
            std::lock_guard<std::mutex> lock(job->mutex);
            job->found[formatsKey(b.first, b.second)] = formats;
        }
        job->done = true;
    }).detach();
    SetHardTimer("kn_formats", formatsTimer, 500);
}

void App::pollFormats() {
    if (!formatsJob_) return;
    // nothing may be drawn over a progress window, a dialog, a keyboard or a menu
    if (!task_ && openPath_.empty() && !windowOpen()) {
        const bool done = formatsJob_->done.load();  // before the results are taken
        if (takeFormats() && (screen_ == Screen::Results || screen_ == Screen::Later) && pager_) {
            const std::vector<Row> before = rows_;
            buildRows();
            for (int i = pager_->first(); i < pager_->first() + pager_->perPage() && i < static_cast<int>(rows_.size()); ++i) {
                if (i < static_cast<int>(before.size()) && before[i].subtitle == rows_[i].subtitle) continue;
                const int y = headerH_ + (i - pager_->first()) * rowH_;
                FillArea(0, y, width_, rowH_, WHITE);
                drawRow(i);
                PartialUpdate(0, y, width_, rowH_);
            }
        }
        if (done) {
            formatsJob_.reset();
            return;
        }
    }
    SetHardTimer("kn_formats", formatsTimer, 500);
}

void App::toggleLater(const Work& w) {
    bool removed = later_.remove(settings_.catUrl, w.workId);
    if (!removed && !later_.add(settings_.catUrl, w)) {
        later([] { info(ICON_INFORMATION, Tf("later_full", static_cast<int>(LATER_SIZE))); });
        return;
    }
    appLog("for later: %s %lld", removed ? "-" : "+", w.workId);
    if (!saveLater()) later([] { info(ICON_WARNING, T("later_error")); });
}

bool App::saveLater() {
    makeDirs(CONFIG_DIR);
    bool ok = writeFileAtomic(LATER_PATH, later_.save());
    if (!ok) appLog("cannot save %s", LATER_PATH);
    return ok;
}

void App::loadBook() {
    // DaWinci lists no Palmknihy number: it is read from the page of the record first
    std::string record;
    if (work_.palmId <= 0 && settings_.dawinci())
        record = dwRecordUrl(settings_.catalog(), work_.workId);
    long long id = record.empty() ? work_.palmId : -work_.workId;
    if (id != 0 && bookId_ == id) return;  // loaded already or still loading
    if (bookJob_) bookJob_->cancel = true;
    bookJob_.reset();
    std::free(cover_);
    cover_ = nullptr;
    desc_.clear();
    formats_.clear();
    bookId_ = id;
    descReady_ = id == 0;
    if (descReady_) return;
    auto job = std::make_shared<BookJob>();
    bookJob_ = job;
    long long palmId = work_.palmId;
    std::thread([job, record, palmId] {
        Http http;
        http.setCancel(&job->cancel);
        HttpResponse r;
        long long book = palmId;
        if (!record.empty()) {
            if (http.request("GET", record, {}, "", 30, r, job->descErr)) {
                if (r.code == 200) book = parseDwPalmId(r.body);
                if (book <= 0) job->descErr = "no Palmknihy number, HTTP " + std::to_string(r.code);
            }
            if (book <= 0) {
                job->coverErr = job->descErr;
                job->descDone = true;
                job->done = true;
                return;
            }
        }
        std::string page = bookPageUrl(book), cover = coverUrl(book);
        if (http.request("GET", page, {}, "", 30, r, job->descErr)) {
            if (r.code == 200) {
                job->desc = parseDescription(r.body);
                job->formats = parseFormats(r.body);
            } else job->descErr = "HTTP " + std::to_string(r.code);
        }
        job->descDone = true;
        if (http.request("GET", cover, {}, "", 30, r, job->coverErr)) {
            if (r.code == 200 && isJpeg(r.body)) job->cover = r.body;
            else job->coverErr = "HTTP " + std::to_string(r.code) + ", " + r.contentType;
        }
        job->done = true;
    }).detach();
    SetHardTimer("kn_book", bookTimer, 300);
}

void App::pollBook() {
    if (!bookJob_) return;
    auto job = bookJob_;
    // nothing may be drawn over a progress window, a dialog, a keyboard or a menu
    bool busy = task_ || !openPath_.empty() || windowOpen();
    bool done = job->done.load();
    if (!busy && !descReady_ && job->descDone.load()) {
        descReady_ = true;
        formats_ = job->formats;
        if (!formats_.empty() && work_.palmId > 0 && work_.palmId == bookId_) formatsOf_[formatsKey(bookId_, "")] = formats_;
        desc_ = job->desc;
        if (!formats_.empty()) desc_ = Tf("format_line", formats_.c_str()) + (desc_.empty() ? "" : "\n" + desc_);
        appLog("description %lld: %d bytes %s", bookId_, static_cast<int>(desc_.size()), job->descErr.c_str());
        if (screen_ == Screen::Detail) {
            drawDescription();
            PartialUpdate(margin_, descY_, width_ - 2 * margin_, descH_);
        }
    }
    if (busy || !done) {
        SetHardTimer("kn_book", bookTimer, 300);
        return;
    }
    bookJob_.reset();
    if (!job->cover.empty()) {
        // LoadJPEG returned exactly the requested size for any cover, so the proportions are kept here
        int w = coverW_, h = coverH_;
        if (jpegSize(job->cover, w, h)) fitInto(coverW_, coverH_, w, h);
        if (writeFileAtomic(COVER_PATH, job->cover)) cover_ = LoadJPEG(COVER_PATH, w, h, 100, 100, 0);
        else job->coverErr = std::string("cannot write ") + COVER_PATH;
        removeFile(COVER_PATH);
        if (!cover_ && job->coverErr.empty()) job->coverErr = "LoadJPEG failed";
    }
    if (cover_) appLog("cover %lld: %dx%d in %dx%d", bookId_, cover_->width, cover_->height, coverW_, coverH_);
    else appLog("cover %lld: %s", bookId_, job->coverErr.c_str());
    if (!cover_ || !job->descErr.empty()) bookId_ = 0;  // the next visit tries again
    if (!cover_ || screen_ != Screen::Detail) return;
    drawCover();
    PartialUpdate(coverX_, coverY_, coverW_, coverH_);
}

}  // namespace kn
