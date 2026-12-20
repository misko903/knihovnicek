#include "app.h"

#include <dlfcn.h>
#include <inkview.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <map>

#include "arl.h"
#include "cacert.h"
#include "dawinci.h"
#include "desktop.h"
#include "fsutil.h"
#include "icons.h"
#include "i18n.h"
#include "katalog_client.h"
#include "library_find.h"
#include "palm_client.h"
#include "view.h"
#include "paths.h"
#include "portal.h"
#include "sha256.h"
#include "signature.h"
#include "update.h"
#include "util.h"

namespace kn {

namespace {

const char* const LOG_PATH = "/mnt/ext1/system/knihovnicek.log";
const long MAX_LOG = 256 * 1024;
const char* const CONFIG_DIR = "/mnt/ext1/system/config";
const char* const COVER_PATH = "/tmp/knihovnicek-cover.jpg";  // LoadJPEG reads only files
const char* const OPEN_PATH = "/tmp/knihovnicek-open";  // the book to open after a restart (see openBook)
const int LOAN_WAIT_S = 180;  // a new loan appears in Palmknihy about a minute after borrowing
const int LOAN_PAUSE_S = 10;
const int OPEN_TRIES = 20;         // with the pauses about a minute
const int OPEN_PAUSE_MS = 3000;
const char* const FEEDBACK_URL = "https://github.com/misko903/knihovnicek/issues";
const int FORMATS_TIME_S = 20;  // asking for the formats of new loans; the rest is asked next time
const int RETRY_PAUSE_S = 3;      // before a lost download is tried again
const int MAX_RECONNECTS = 2;     // then Wi-Fi is connected again, this many times in a row
const int EXPIRING_DAYS = 3;  // the main screen warns about loans ending this soon

App* theApp = nullptr;
FILE* logFile = nullptr;
std::function<void()> laterFn;
std::function<void(bool)> keyboardDone;  // argument: false when the keyboard was cancelled
std::function<void(int)> dialogDone;
bool dialogOpen = false;  // a Dialog is on screen
char kbdBuf[512];
ifont* titleFont = nullptr;
ifont* rowFont = nullptr;
ifont* boldFont = nullptr;
ifont* subFont = nullptr;

const char* orUnknown(const char* s) { return s && *s ? s : "?"; }

void laterTrampoline() {
    auto fn = std::move(laterFn);
    laterFn = nullptr;
    if (fn) fn();
}

void taskTimer() {
    if (theApp) theApp->pollTask();
}

void updateTimer() {
    if (theApp) theApp->pollUpdateCheck();
}

void openTimer() {
    if (theApp) theApp->tryOpen();
}

void bookTimer() {
    if (theApp) theApp->pollBook();
}

// GitHub's answer about the latest release (runs in a thread).
bool fetchRelease(Http& http, Release& out, std::string& err) {
    HttpResponse r;
    if (!http.request("GET", UPDATE_API, {"Accept: application/vnd.github+json"}, "", 30, r, err)) return false;
    if (r.code >= 300) {
        err = "GitHub: HTTP " + std::to_string(r.code);
        return false;
    }
    return parseRelease(r.body, out, err);
}

void keyboardTrampoline(char* text) {
    auto fn = std::move(keyboardDone);
    keyboardDone = nullptr;
    bool ok = text != nullptr;
    appLog("keyboard %s", ok ? "ok" : "cancelled");
    if (fn) later([fn, ok] { fn(ok); });
}

// The Cancel button of the system progress window.
void progressTrampoline(int button) {
    appLog("progress button %d", button);
    if (theApp) theApp->cancelTask();
}

std::function<void(int)> menuDone;
std::vector<imenu> menuItems;
std::vector<std::string> menuTexts;

void menuTrampoline(int index) {
    appLog("menu %d", index);
    auto fn = std::move(menuDone);
    menuDone = nullptr;
    if (fn) later([fn, index] { fn(index); });
}

// System popup menu: a header and items {index, text}; done gets the index or -1.
void popupMenu(const std::string& header, const std::vector<std::pair<int, std::string>>& items, int x, int y,
               std::function<void(int)> done) {
    menuTexts.clear();
    menuTexts.push_back(header);
    for (const auto& it : items) menuTexts.push_back(it.second);
    menuItems.clear();
    menuItems.push_back(imenu{ITEM_HEADER, 0, const_cast<char*>(menuTexts[0].c_str()), nullptr});
    for (size_t i = 0; i < items.size(); ++i)
        menuItems.push_back(imenu{ITEM_ACTIVE, static_cast<short>(items[i].first),
                                  const_cast<char*>(menuTexts[i + 1].c_str()), nullptr});
    menuItems.push_back(imenu{0, 0, nullptr, nullptr});
    menuDone = std::move(done);
    OpenMenu(menuItems.data(), 0, x, y, menuTrampoline);
}

void dialogTrampoline(int button) {
    appLog("dialog button %d", button);
    dialogOpen = false;
    auto fn = std::move(dialogDone);
    dialogDone = nullptr;
    if (fn) later([fn, button] { fn(button); });
}

void dialog(int icon, const std::string& text, const char* b1, const char* b2, const char* b3,
            std::function<void(int)> done) {
    dialogDone = std::move(done);
    dialogOpen = true;
    if (b3)
        Dialog3(icon, T("title"), text.c_str(), b1, b2, b3, dialogTrampoline);
    else
        Dialog(icon, T("title"), text.c_str(), b1, b2, dialogTrampoline);
}

void info(int icon, const std::string& text) { dialog(icon, text, T("close"), nullptr, nullptr, nullptr); }

long long now() { return static_cast<long long>(std::time(nullptr)); }

bool containsNoCase(const std::string& s, const char* part) { return toLower(s).find(part) != std::string::npos; }

// A font between regular and bold: the system family's Medium (e.g. Roboto-Medium), any Medium
// or SemiBold font, else the regular system font.
std::string mediumFont() {
    std::string regular = DEFAULTFONT ? DEFAULTFONT : "";
    std::string family = regular.substr(0, regular.find('-'));
    std::vector<std::string> names;
    // EnumFonts is missing from some firmware versions: a direct call makes the loader refuse
    // to start the application, so it is looked up at run time.
    using EnumFn = char** (*)();
    auto enumFonts = reinterpret_cast<EnumFn>(dlsym(RTLD_DEFAULT, "EnumFonts"));
    if (enumFonts) {
        if (char** list = enumFonts())
            for (char** p = list; *p; ++p) names.push_back(*p);
    } else {
        for (const char* dir : {"/ebrmain/fonts", "/ebrmain/config/fonts", "/mnt/ext1/system/fonts"})
            for (const char* f : {"Roboto-Medium", "Roboto-SemiBold"})
                if (fileExistsOnDisk(std::string(dir) + "/" + f + ".ttf")) names.push_back(f);
    }
    for (const char* weight : {"medium", "semibold"}) {
        for (const auto& n : names)
            if (containsNoCase(n, weight) && !containsNoCase(n, "italic") && toLower(n).find(toLower(family)) == 0)
                return n;
    }
    for (const char* weight : {"medium", "semibold"}) {
        for (const auto& n : names)
            if (containsNoCase(n, weight) && !containsNoCase(n, "italic")) return n;
    }
    return regular;
}

void fonts(int h) {
    if (titleFont) return;
    std::string medium = mediumFont();
    appLog("fonts: using %s", medium.c_str());
    titleFont = OpenFont(medium.c_str(), h / 25, 1);
    rowFont = OpenFont(medium.c_str(), h / 32, 1);
    boldFont = OpenFont(DEFAULTFONTB, h / 32, 1);
    subFont = OpenFont(DEFAULTFONT, h / 40, 1);
}

}  // namespace

void later(std::function<void()> fn) {
    laterFn = std::move(fn);
    SetHardTimer("kn_later", laterTrampoline, 150);
}

void appLog(const char* fmt, ...) {
    static std::mutex logMutex;  // background tasks log too (KatalogClient)
    std::lock_guard<std::mutex> lock(logMutex);
    if (!logFile) {
        struct stat st;
        bool big = stat(LOG_PATH, &st) == 0 && st.st_size > MAX_LOG;
        logFile = std::fopen(LOG_PATH, big ? "w" : "a");
        if (!logFile) return;
    }
    std::time_t t = std::time(nullptr);
    char stamp[32];
    std::strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    std::fprintf(logFile, "[%s] ", stamp);
    va_list ap;
    va_start(ap, fmt);
    std::vfprintf(logFile, fmt, ap);
    va_end(ap);
    std::fputc('\n', logFile);
    std::fflush(logFile);
}

App::App() : store_(diskFs()) {
    theApp = this;
    Http::globalInit();
    std::string text;
    if (readFile(SETTINGS_PATH, text)) settings_.parse(text);
    if (readFile(BOOKS_PATH, text) && !store_.load(text)) appLog("books file broken, starting empty");
    if (readFile(LATER_PATH, text) && !later_.load(text)) appLog("list for later broken, starting empty");
    loadLibraries();
}

App::~App() = default;

// --- screens ------------------------------------------------------------------------------

void App::show(Screen s) {
    screen_ = s;
    pager_.reset();
    draw();
}

void App::buildRows() {
    rows_.clear();
    switch (screen_) {
        case Screen::Main: {
            int soon = expiringSoon(store_, now(), EXPIRING_DAYS);
            rows_.push_back({T("search"), catalogLabel(settings_.catUrl), [this] { openSearch(); }, Icon::Search});
            std::string loansNote = quotaText(quota_);
            if (soon > 0) loansNote += (loansNote.empty() ? "" : " · ") + Tf("expiring_n", soon);
            if (!settings_.savedLibraries.empty())
                rows_.push_back({T("my_libraries"), "", [this] { showLibraries(); }, Icon::Key});
            rows_.push_back({T("my_loans"), loansNote,
                             [this] { openLoans(); }, Icon::Books});
            int saved = static_cast<int>(later_.of(settings_.catUrl).size());
            if (saved) rows_.push_back({T("for_later"), bookCount(saved), [this] { show(Screen::Later); }, Icon::BookEmpty});
            rows_.push_back({T("download_new"), "", [this] { downloadNew(); }, Icon::Download});
            rows_.push_back({T("clean_expired"), "", [this] { cleanExpired(); }, Icon::Trash});
            rows_.push_back({T("settings"), "", [this] { show(Screen::Settings); }, Icon::Gear});
            rows_.push_back({T("about"), "", [this] { show(Screen::About); }, Icon::Info});
            rows_.push_back({T("exit_app"), "", [] { CloseApp(); }, Icon::Exit});
            break;
        }
        case Screen::Loans: {
            rows_.push_back({T("loans_refresh"), loansUpdatedText(settings_.loansUpdated),
                             [this] { refreshLoans(); }, Icon::Update});
            const size_t head = rows_.size();
            auto todo = store_.toDownload(now());
            if (!todo.empty()) {
                std::vector<long long> ids;
                for (Book* b : todo) ids.push_back(b->palmId);
                rows_.push_back({std::string(T("download_all")) + " (" + std::to_string(ids.size()) + ")", "",
                                 [this, ids] { download(ids); }, Icon::Download});
            }
            for (Book* b : store_.visible(now())) {
                long long id = b->palmId;
                std::string sub = bookStatus(store_, *b, now());
                if (!b->authors.empty()) sub += " · " + b->authors;  // the date first: long author lists get cut
                rows_.push_back({b->title, sub, [this, id] { bookTap(id); },
                                 store_.fileExists(*b) ? Icon::BookFull : Icon::BookEmpty,
                                 [this, id] { bookMenu(id); }});
            }
            auto deleted = store_.deletedLoans(now());
            if (!deleted.empty()) {
                std::vector<long long> ids;
                std::vector<std::string> titles;
                for (Book* b : deleted) {
                    ids.push_back(b->palmId);
                    titles.push_back(b->title);
                }
                rows_.push_back({Tf("deleted_again", static_cast<int>(ids.size())), joinList(titles),
                                 [this, ids] { download(ids); }, Icon::Download});
            }
            if (rows_.size() == head) rows_.push_back({T("no_loans"), "", nullptr});
            break;
        }
        case Screen::Settings:
            rows_.push_back({T("email"), settings_.email.empty() ? T("unset") : settings_.email,
                             [this] { editText(T("email"), &settings_.email, false); }, Icon::Mail});
            rows_.push_back({T("password"), settings_.password.empty() ? T("unset") : "••••••",
                             [this] { editText(T("password"), &settings_.password, true); }, Icon::Key});
            {
                std::string name = catalogName(settings_.catUrl);
                rows_.push_back({T("cat_url"),
                                 settings_.catUrl.empty() ? T("unset") : name.empty() ? settings_.catUrl : name,
                                 [this] { showLibraries(); }, Icon::Search});
            }
            if (!settings_.searchOnly()) {  // no password there: the app does not log in
                bool card = settings_.dawinci();
                if (card)
                    rows_.push_back({T("cat_card"), settings_.catCard.empty() ? T("unset") : settings_.catCard,
                                     [this] { editText(T("cat_card"), &settings_.catCard, false); }, Icon::Key});
                const char* label = card ? "cat_card_pass" : "cat_pass";
                rows_.push_back({T(label), settings_.catPassword.empty() ? T("unset") : "••••••",
                                 [this, label] { editText(T(label), &settings_.catPassword, true); }, Icon::Key});
            }
            rows_.push_back({T("folder"), settings_.dir, [this] { openFolderBrowser(); }, Icon::Folder});
            rows_.push_back({T("auto_updates"), settings_.autoUpdate ? T("on") : T("off"),
                             [this] {
                                 settings_.autoUpdate = !settings_.autoUpdate;
                                 saveSettings();
                                 appLog("auto update: %s", settings_.autoUpdate ? "on" : "off");
                                 draw();
                             },
                             Icon::Update});
            rows_.push_back({T("libraries_refresh"), "", [this] { refreshLibraries(); }, Icon::Update});
            rows_.push_back({T("auto_download"), settings_.autoDownload ? T("on") : T("off"),
                             [this] {
                                 settings_.autoDownload = !settings_.autoDownload;
                                 saveSettings();
                                 draw();
                             },
                             Icon::Download});
            rows_.push_back({T("auto_clean"), settings_.autoClean ? T("on") : T("off"),
                             [this] {
                                 settings_.autoClean = !settings_.autoClean;
                                 saveSettings();
                                 draw();
                             },
                             Icon::Trash});
            if (settings_.hasLogin())
                rows_.push_back({T("logout"), T("logout_sub"), [this] { confirmLogout(); }, Icon::Logout});
            break;
        case Screen::About: {
            Row name{std::string(T("title")) + " " + KN_VERSION, T("about_text"), nullptr, Icon::Info, nullptr};
            name.bold = true;
            rows_.push_back(name);
            rows_.push_back({Tf("about_device", orUnknown(GetDeviceModel())),
                             Tf("about_firmware", orUnknown(GetSoftwareVersion())), nullptr, Icon::Memory});
            Row feedback{T("about_feedback"), "github.com/misko903/knihovnicek/issues",
                         [this] { showAddress(Tf("feedback_text", FEEDBACK_URL), FEEDBACK_URL); }, Icon::Books, nullptr};
            feedback.wrap = true;
            rows_.push_back(feedback);
            rows_.push_back({T("check_updates"), "", [this] { checkUpdateNow(); }, Icon::Update});
            break;
        }
        case Screen::Folder:
            buildFolderRows();
            break;
        case Screen::Search:
            rows_.push_back({T("search_new"), "", [this] { searchDialog(""); }, Icon::Search});
            for (const std::string& q : settings_.searchHistory)
                rows_.push_back({q, "", [this, q] { runSearch(q, 1); }, Icon::Search, [this, q] { searchDialog(q); }});
            rows_.push_back({T("search_clear"), "",
                             [this] {
                                 settings_.searchHistory.clear();
                                 saveSettings();
                                 show(Screen::Main);
                             },
                             Icon::Trash});
            break;
        case Screen::Results: {
            std::string query = results_.query;
            int before = results_.first - 1, after = results_.last + 1;
            if (before >= 1)
                rows_.push_back({T("prev_page"), "", [this, query, before] { runSearch(query, before, -1); }});
            for (const Work& w : results_.works) rows_.push_back(workRow(w));
            if (results_.works.empty()) rows_.push_back({T("no_ebooks_page"), "", nullptr});
            if (after <= results_.pages)
                rows_.push_back({T("next_page"), "", [this, query, after] { runSearch(query, after); }});
            break;
        }
        case Screen::Later:
            for (const Work& w : later_.of(settings_.catUrl)) {
                Row row = workRow(w);
                row.hold = [this, w] {
                    popupMenu(w.title, {{1, T("later_remove")}}, lastTapX_, lastTapY_, [this, w](int index) {
                        if (index == 1) toggleLater(w);
                        if (later_.of(settings_.catUrl).empty()) show(Screen::Main);
                        else draw();
                    });
                };
                rows_.push_back(row);
            }
            break;
        case Screen::Libraries: {
            auto library = [this](const std::string& url, bool dawinci, const std::string& sub, Icon icon) {
                const std::string name = catalogName(url).empty() ? url : catalogName(url);
                const bool known = !catalogName(url).empty();
                Row row{name, sub, [this, url, known, dawinci] {
                            if (url == settings_.catUrl) {
                                back();
                                return;
                            }
                            screen_ = librariesFrom_;
                            startPage_ = 0;
                            pager_.reset();
                            if (known) saveKnownCatalog(url);
                            else saveCatalog(url, dawinci);
                        }, icon, nullptr};
                row.hold = [this, url, name] {
                    popupMenu(name, {{1, T("library_forget")}}, lastTapX_, lastTapY_, [this, url](int index) {
                        if (index == 1) {
                            const bool chosen = url == settings_.catUrl;
                            settings_.forgetLibrary(url);
                            if (chosen) leaveCatalog();
                            saveSettings();
                            appLog("library forgotten");
                        }
                        if (settings_.savedLibraries.empty() && settings_.catUrl.empty()) show(librariesFrom_);
                        else draw();
                    });
                };
                rows_.push_back(row);
            };
            if (!settings_.catUrl.empty())
                library(settings_.catUrl, settings_.catDawinci, T("library_chosen"), Icon::Check);
            for (const SavedLibrary& l : settings_.savedLibraries) library(l.url, l.dawinci, "", Icon::Search);
            rows_.push_back({T("library_add"), "", [this] { chooseCatalog(); }, Icon::Plus});
            break;
        }
        case Screen::Detail:
        case Screen::Address:
            break;  // no rows, see drawDetail() and drawAddress()
    }
}

void App::buildFolderRows() {
    if (folderDir_.empty()) {
        rows_.push_back({T("storage_internal"), "/mnt/ext1", [this] {
                             folderDir_ = "/mnt/ext1";
                             show(Screen::Folder);
                         }, Icon::Memory});
        if (isDir("/mnt/ext2"))
            rows_.push_back({T("storage_sd"), "/mnt/ext2", [this] {
                                 folderDir_ = "/mnt/ext2";
                                 show(Screen::Folder);
                             }, Icon::SdCard});
        return;
    }
    rows_.push_back({T("folder_choose"), folderDir_, [this] {
                         if (!dirWritable(folderDir_)) {
                             appLog("folder not writable: %s", folderDir_.c_str());
                             info(ICON_WARNING, Tf("folder_not_writable", settings_.dir.c_str()));
                             return;
                         }
                         settings_.dir = folderDir_;
                         saveSettings();
                         appLog("folder: %s", folderDir_.c_str());
                         show(Screen::Settings);
                     }, Icon::Check});
    rows_.push_back({T("folder_new"), "", [this] { newFolder(); }, Icon::Plus});
    rows_.push_back({T("folder_up"), "", [this] {
                         std::string up = parentDir(folderDir_);
                         folderDir_ = storageRoot(up).empty() ? "" : up;
                         show(Screen::Folder);
                     }, Icon::Up});
    auto dirs = listSubdirs(folderDir_);
    sortVisibleDirs(dirs);
    for (const auto& name : dirs) {
        std::string path = joinPath(folderDir_, name);
        rows_.push_back({name, "", [this, path] {
                             folderDir_ = path;
                             show(Screen::Folder);
                         }, Icon::Folder});
    }
}

void App::draw() {
    if (task_) return;  // the system progress window is on top
    width_ = ScreenWidth();
    height_ = ScreenHeight() - PanelHeight();
    margin_ = width_ / 25;
    headerH_ = height_ / 9;
    footerH_ = height_ / 11;
    rowH_ = height_ / 8;
    buttonH_ = rowH_;
    buttonY_ = height_ - margin_ - buttonH_;
    fonts(height_);
    if (!openPath_.empty()) {
        drawMessage(T("opening_wait"), T("cancel"));
        return;
    }

    buildRows();
    // the main menu always fits on one page
    if (screen_ == Screen::Main && !rows_.empty())
        rowH_ = std::min(rowH_, (height_ - headerH_) / static_cast<int>(rows_.size()));
    int page = pager_ ? pager_->page() : startPage_;
    startPage_ = 0;
    int count = static_cast<int>(rows_.size());
    pager_.reset(new Pager(headerH_, pagerBottom(headerH_, height_, footerH_, rowH_, count), rowH_, count));
    for (int i = 0; i < page; ++i) pager_->next();

    ClearScreen();
    std::string title = screen_ == Screen::Loans      ? withQuota(T("my_loans"), quota_)
                        : screen_ == Screen::Settings ? T("settings")
                        : screen_ == Screen::About    ? T("about")
                        : screen_ == Screen::Folder   ? (folderDir_.empty() ? T("folder") : folderDir_)
                        : screen_ == Screen::Search   ? T("search")
                        : screen_ == Screen::Results  ? resultsTitle()
                        : screen_ == Screen::Later    ? T("for_later")
                        : screen_ == Screen::Detail   ? T("book_info")
                        : screen_ == Screen::Address  ? T("address_title")
                        : screen_ == Screen::Libraries ? T("my_libraries")
                                                      : T("title");
    SetFont(titleFont, BLACK);
    int tx = margin_;
    if (screen_ != Screen::Main) {
        int s = headerH_ / 2;
        drawIcon(Icon::Back, margin_ - s / 4, (headerH_ - s) / 2, s, BLACK);
        tx = margin_ + s;
    } else {  // aligned with the icons and texts of the menu below
        int s = rowH_ / 2;
        drawIcon(Icon::App, margin_, (headerH_ - s) / 2, s, BLACK);
        tx = margin_ + s + margin_;
    }
    DrawTextRect(tx, 0, width_ - tx - margin_, headerH_, title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
    FillArea(0, headerH_ - 3, width_, 3, BLACK);

    if (screen_ == Screen::Detail) drawDetail();
    if (screen_ == Screen::Address) drawAddress();
    int first = pager_->first();
    for (int r = 0; r < pager_->perPage() && first + r < static_cast<int>(rows_.size()); ++r) {
        const Row& row = rows_[first + r];
        int y = headerH_ + r * rowH_;
        int x = margin_;
        if (row.icon != Icon::None) {
            int s = rowH_ / 2;
            drawIcon(row.icon, margin_, y + (rowH_ - s) / 2, s, BLACK);
            x = margin_ + s + margin_ / 1;
        }
        int w = width_ - x - margin_;
        if (row.subtitle.empty()) {
            SetFont(rowFont, row.action ? BLACK : DGRAY);
            DrawTextRect(x, y, w, rowH_, row.title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
        } else if (row.wrap) {  // the title may take two lines
            SetFont(rowFont, BLACK);
            DrawTextRect(x, y + rowH_ / 20, w, rowH_ * 13 / 20, row.title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE);
            SetFont(subFont, DGRAY);
            DrawTextRect(x, y + rowH_ * 7 / 10, w, rowH_ / 4, row.subtitle.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
        } else {
            SetFont(row.bold ? boldFont : rowFont, BLACK);
            DrawTextRect(x, y + rowH_ / 10, w, rowH_ / 2, row.title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
            SetFont(subFont, DGRAY);
            DrawTextRect(x, y + rowH_ / 2, w, rowH_ * 2 / 5, row.subtitle.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
        }
        DrawLine(margin_, y + rowH_ - 1, width_ - margin_, y + rowH_ - 1, LGRAY);
    }

    if (pager_->pageCount() > 1) {
        int fy = height_ - footerH_;
        FillArea(0, fy, width_, 2, BLACK);
        int s = footerH_ / 2;
        drawIcon(Icon::Back, margin_, fy + (footerH_ - s) / 2, s, BLACK);
        drawIcon(Icon::Next, width_ - margin_ - s, fy + (footerH_ - s) / 2, s, BLACK);
        char buf[32];
        std::snprintf(buf, sizeof buf, "%d / %d", pager_->page() + 1, pager_->pageCount());
        SetFont(rowFont, BLACK);
        DrawTextRect(0, fy, width_, footerH_, buf, ALIGN_CENTER | VALIGN_MIDDLE);
    }
    DrawPanel(nullptr, "", nullptr, -1);  // system status bar: clock, battery
    FullUpdate();
}

// Cover on the left, title, authors, publisher and keywords next to it, then the description, the
// e-loans left and the Borrow button at the bottom. Long texts are cut so that everything stays on one screen.
void App::drawDetail() {
    coverX_ = margin_;
    coverY_ = headerH_ + margin_;
    coverW_ = width_ / 3;
    coverH_ = std::min(coverW_ * 3 / 2, (buttonY_ - coverY_) * 2 / 3);
    drawCover();

    // Draws text at y, at most maxH high, and returns the y below it.
    auto block = [this](ifont* font, int color, int x, int y, int w, int maxH, const std::string& text) {
        if (text.empty() || maxH <= 0) return y;
        SetFont(font, color);
        int h = TextRectHeight(w, text.c_str(), ALIGN_LEFT);
        int flags = ALIGN_LEFT | VALIGN_TOP;
        if (h > maxH) {
            h = maxH;
            flags |= DOTS;
        }
        DrawTextRect(x, y, w, h, text.c_str(), flags);
        return y + h + margin_ / 2;
    };
    int x = coverX_ + coverW_ + margin_, w = width_ - x - margin_, bottom = coverY_ + coverH_;
    int y = block(boldFont, BLACK, x, coverY_, w, coverH_ / 2, work_.title.empty() ? "?" : work_.title);
    y = block(rowFont, BLACK, x, y, w, std::min(coverH_ / 4, bottom - y), joinAuthors(work_.authors));
    y = block(subFont, DGRAY, x, y, w, bottom - y, work_.publishInfo);
    block(subFont, DGRAY, x, y, w, bottom - y, joinList(work_.keywords));

    std::string left = quotaQuestion(quota_);
    int quotaH = left.empty() ? 0 : rowH_ / 2;
    int quotaY = buttonY_ - margin_ / 2 - quotaH;
    descY_ = bottom + margin_ / 2;
    descH_ = quotaY - descY_;
    descPages_.clear();
    drawDescription();
    if (quotaH) {
        SetFont(subFont, BLACK);
        DrawTextRect(margin_, quotaY, width_ - 2 * margin_, quotaH, left.c_str(), ALIGN_CENTER | VALIGN_MIDDLE | DOTS);
    }
    drawDetailButtons();
}

void App::showAddress(const std::string& text, const std::string& url) {
    if (!makeQr(url, addressQr_)) {  // too long an address: at least the text
        draw();
        info(ICON_INFORMATION, text);
        return;
    }
    addressText_ = text;
    addressFrom_ = screen_;
    addressPage_ = pager_ ? pager_->page() : 0;
    show(Screen::Address);
}

void App::drawAddress() {
    const int w = width_ - 2 * margin_, gap = margin_ / 2, top = headerH_ + margin_, bottom = height_ - margin_;
    const int hintH = rowH_ / 2, cells = addressQr_.size + 2 * QR_QUIET;
    SetFont(rowFont, BLACK);
    int textH = TextRectHeight(w, addressText_.c_str(), ALIGN_LEFT);
    if (textH > (bottom - top) / 2) {  // the code needs its half
        SetFont(subFont, BLACK);
        textH = std::min(TextRectHeight(w, addressText_.c_str(), ALIGN_LEFT), (bottom - top) / 2);
    }
    DrawTextRect(margin_, top, w, textH, addressText_.c_str(), ALIGN_LEFT | VALIGN_TOP);
    const int qrTop = top + textH + gap, room = bottom - hintH - qrTop;
    const int cell = std::max(1, std::min(w * 3 / 4, room) / cells);  // whole pixels: sharp edges
    const int x0 = (width_ - cell * cells) / 2 + cell * QR_QUIET;
    const int y0 = qrTop + (room - cell * cells) / 2 + cell * QR_QUIET;
    for (int y = 0; y < addressQr_.size; ++y)
        for (int x = 0; x < addressQr_.size; ++x)
            if (addressQr_.at(x, y)) FillArea(x0 + x * cell, y0 + y * cell, cell, cell, BLACK);
    SetFont(subFont, DGRAY);
    DrawTextRect(margin_, bottom - hintH, w, hintH, T("address_hint"), ALIGN_CENTER | VALIGN_MIDDLE);
}

bool App::hasLaterButton() {
    return later_.has(settings_.catUrl, work_.workId) || detailAction() == BookAction::Borrow;
}

void App::drawDetailButtons() {
    const char* label = "borrow";
    switch (detailAction()) {
        case BookAction::Borrow: break;
        case BookAction::Open: label = "open"; break;
        case BookAction::Download:
        case BookAction::Wait: label = "download"; break;
        case BookAction::Loans: label = "my_loans"; break;
    }
    if (!hasLaterButton()) {
        drawButton(T(label));
        return;
    }
    const char* save = T(later_.has(settings_.catUrl, work_.workId) ? "later_remove" : "later_add");
    int gap = margin_ / 2, w = (width_ - 2 * margin_ - gap) / 2, right = margin_ + w + gap;
    FillArea(margin_, buttonY_, width_ - 2 * margin_, buttonH_, WHITE);
    for (int i = 0; i < 3; ++i) DrawRect(margin_ + i, buttonY_ + i, w - 2 * i, buttonH_ - 2 * i, BLACK);
    SetFont(rowFont, BLACK);
    if (StringWidth(save) > w - margin_) SetFont(subFont, BLACK);
    DrawTextRect(margin_, buttonY_, w, buttonH_, save, ALIGN_CENTER | VALIGN_MIDDLE);
    FillArea(right, buttonY_, w, buttonH_, BLACK);
    SetFont(rowFont, WHITE);
    DrawTextRect(right, buttonY_, w, buttonH_, T(label), ALIGN_CENTER | VALIGN_MIDDLE);
}

void App::drawButton(const char* text) {
    FillArea(margin_, buttonY_, width_ - 2 * margin_, buttonH_, BLACK);
    SetFont(rowFont, WHITE);
    DrawTextRect(margin_, buttonY_, width_ - 2 * margin_, buttonH_, text, ALIGN_CENTER | VALIGN_MIDDLE);
}

bool App::onButton(int x, int y) const {
    return y >= buttonY_ && y < buttonY_ + buttonH_ && x >= margin_ && x < width_ - margin_;
}

// One page of the description; "1 / 3 ›" below it when there are more.
void App::drawDescription() {
    int w = width_ - 2 * margin_, footer = rowH_ / 3;
    FillArea(margin_, descY_, w, descH_, WHITE);
    if (desc_.empty()) {
        SetFont(subFont, DGRAY);
        const char* why = "desc_loading";
        if (descReady_) why = (QueryNetwork() & NET_CONNECTED) == 0 ? "desc_offline" : "desc_none";
        DrawTextRect(margin_, descY_, w, descH_, T(why), ALIGN_LEFT | VALIGN_TOP);
        return;
    }
    SetFont(subFont, BLACK);
    if (descPages_.empty()) {
        auto fits = [w](int h) {
            return [w, h](const std::string& s) { return TextRectHeight(w, s.c_str(), ALIGN_LEFT) <= h; };
        };
        descPages_ = splitPages(desc_, fits(descH_));
        if (descPages_.size() > 1) descPages_ = splitPages(desc_, fits(descH_ - footer));
        descPage_ = std::min(descPage_, static_cast<int>(descPages_.size()) - 1);
    }
    int count = static_cast<int>(descPages_.size());
    DrawTextRect(margin_, descY_, w, count > 1 ? descH_ - footer : descH_, descPages_[descPage_].c_str(),
                 ALIGN_LEFT | VALIGN_TOP);
    if (count > 1) {
        std::string pos = (descPage_ > 0 ? "‹ " : "") + std::to_string(descPage_ + 1) + " / " + std::to_string(count) +
                          (descPage_ + 1 < count ? " ›" : "");
        SetFont(subFont, DGRAY);
        DrawTextRect(margin_, descY_ + descH_ - footer, w, footer, pos.c_str(), ALIGN_RIGHT | VALIGN_MIDDLE);
    }
}

void App::turnDescription(int step) {
    int page = descPage_ + step;
    if (page < 0 || page >= static_cast<int>(descPages_.size())) return;
    descPage_ = page;
    drawDescription();
    PartialUpdate(margin_, descY_, width_ - 2 * margin_, descH_);
}

void App::drawCover() {
    FillArea(coverX_, coverY_, coverW_, coverH_, WHITE);
    if (cover_) {
        DrawBitmap(coverX_ + (coverW_ - cover_->width) / 2, coverY_, cover_);
        return;
    }
    DrawRect(coverX_, coverY_, coverW_, coverH_, LGRAY);
    int s = coverW_ / 3;
    drawIcon(Icon::BookEmpty, coverX_ + (coverW_ - s) / 2, coverY_ + (coverH_ - s) / 2, s, BLACK);
}

void App::updateProgress() {
    if (!task_) return;
    std::string text;
    {
        std::lock_guard<std::mutex> lock(task_->mutex);
        text = task_->text;
    }
    int elapsed = static_cast<int>(std::time(nullptr) - taskStart_);
    int percent = busyPercent(task_->now.load(), task_->total.load(), elapsed);
    std::string line = task_->cancel.load() ? std::string(T("cancelling")) : text + "\n" + elapsedText(elapsed);
    const std::string size = sizeText(task_->total.load());
    if (!task_->cancel.load() && !size.empty()) line += " · " + size;
    if (line == progressShown_ && percent == progressPercent_) return;
    progressShown_ = line;
    progressPercent_ = percent;
    UpdateProgressbar(line.c_str(), percent);
}

void App::cancelTask() {
    if (!task_ || task_->cancel.load()) return;
    appLog("cancel");
    task_->cancel = true;
    updateProgress();
}

void App::tap(int x, int y, bool hold) {
    if (task_) return;
    if (!openPath_.empty()) {
        if (onButton(x, y)) cancelOpen();
        return;
    }
    if (!pager_) return;
    lastTapX_ = x;
    lastTapY_ = y;
    if (y < headerH_) {
        if (screen_ != Screen::Main && x < width_ / 3) back();
        return;
    }
    if (y >= height_ - footerH_ && pager_->pageCount() > 1) {
        if (x < width_ / 3) pager_->prev();
        else if (x > width_ * 2 / 3) pager_->next();
        draw();
        return;
    }
    if (screen_ == Screen::Detail) {
        if (y >= descY_ && y < descY_ + descH_) {
            turnDescription(x < width_ / 3 ? -1 : 1);
            return;
        }
        if (!onButton(x, y)) return;
        // the second tap of a double tap on a result must not borrow (an e-loan cannot be returned)
        if (std::chrono::steady_clock::now() - detailShown_ < std::chrono::milliseconds(1500)) return;
        int bx = margin_, bw = width_ - 2 * margin_;
        if (hasLaterButton()) {
            if (x < width_ / 2) {
                toggleLater(work_);
                if (hasLaterButton()) {
                    drawDetailButtons();
                    PartialUpdate(margin_, buttonY_, width_ - 2 * margin_, buttonH_);
                } else {
                    draw();  // a borrowed book taken off the list: one wide button
                }
                return;
            }
            bx = width_ / 2 + margin_ / 4;  // see drawDetailButtons()
            bw = width_ - margin_ - bx;
        }
        InvertAreaBW(bx, buttonY_, bw, buttonH_);
        PartialUpdate(bx, buttonY_, bw, buttonH_);
        detailButton();
        return;
    }
    int idx = pager_->itemAt(y);
    if (idx >= 0 && idx < static_cast<int>(rows_.size()) && rows_[idx].action) {
        // a copy: the action may rebuild rows_
        auto action = hold && rows_[idx].hold ? rows_[idx].hold : rows_[idx].action;
        InvertAreaBW(0, headerH_ + (idx - pager_->first()) * rowH_, width_, rowH_);
        PartialUpdate(0, headerH_ + (idx - pager_->first()) * rowH_, width_, rowH_);
        action();
    }
}

void App::back() {
    switch (screen_) {
        case Screen::Main:
            CloseApp();
            break;
        case Screen::Folder:
            if (folderDir_.empty()) {
                show(Screen::Settings);
            } else {
                std::string up = parentDir(folderDir_);
                folderDir_ = storageRoot(up).empty() ? "" : up;
                show(Screen::Folder);
            }
            break;
        case Screen::Results:
            show(settings_.searchHistory.empty() ? Screen::Main : Screen::Search);
            break;
        case Screen::Detail:
            closeDetail();
            break;
        case Screen::Libraries:
            show(librariesFrom_);
            break;
        case Screen::Address:
            startPage_ = addressPage_;
            show(addressFrom_);
            break;
        default:
            show(Screen::Main);
            break;
    }
}

int App::onEvent(int type, int par1, int par2) {
    switch (type) {
        case EVT_INIT:
            setLang(currentLang() ? currentLang() : "");
            if (readFile(OPEN_PATH, openPath_)) removeFile(OPEN_PATH);  // once, whatever happens next
            if (!fileExistsOnDisk(openPath_)) openPath_.clear();
            SetPanelType(PANEL_ENABLED);
            appLog("start %s, lang %s, reader %s, firmware %s", KN_VERSION, orUnknown(currentLang()),
                   orUnknown(GetDeviceModel()), orUnknown(GetSoftwareVersion()));
            break;
        case EVT_SHOW:
            draw();
            if (!started_) {
                started_ = true;
                installLauncher();
                installIcons();
                installCertificates();
                registerDesktop();
                if (finishUpdate()) openPath_.clear();  // its message goes first
                else if (!openPath_.empty()) SetHardTimer("kn_open", openTimer, OPEN_PAUSE_MS);
                else later([this] { startActions(); });
            }
            break;
        case EVT_POINTERDOWN:
            held_ = false;
            break;
        // a long press comes while the finger is still down; its pointer-up is not a tap
        case EVT_POINTERLONG:
            held_ = true;
            tap(par1, par2, true);
            break;
        case EVT_POINTERUP:
            if (!held_) tap(par1, par2);
            held_ = false;
            break;
        case EVT_KEYPRESS:
            if (task_) {
                if (par1 == IV_KEY_BACK) cancelTask();
            } else if (!openPath_.empty()) {
                if (par1 == IV_KEY_HOME) CloseApp();
                else if (par1 == IV_KEY_BACK) cancelOpen();
            } else if (par1 == IV_KEY_BACK) {
                back();
            } else if (par1 == IV_KEY_HOME) {
                CloseApp();
            } else if (screen_ == Screen::Detail) {
                if (par1 == IV_KEY_PREV || par1 == IV_KEY_LEFT) turnDescription(-1);
                else if (par1 == IV_KEY_NEXT || par1 == IV_KEY_RIGHT) turnDescription(1);
            } else if ((par1 == IV_KEY_PREV || par1 == IV_KEY_LEFT) && pager_) {
                pager_->prev();
                draw();
            } else if ((par1 == IV_KEY_NEXT || par1 == IV_KEY_RIGHT) && pager_) {
                pager_->next();
                draw();
            }
            break;
        case EVT_EXIT:
            appLog("exit");
            if (bookJob_) bookJob_->cancel = true;  // its thread is detached
            if (updateThread_.joinable()) updateThread_.detach();  // never wait for GitHub here
            if (task_) {
                task_->cancel = true;
                if (thread_.joinable()) thread_.join();
            }
            break;
        default:
            break;
    }
    return 0;
}

// --- background tasks ---------------------------------------------------------------------

void App::run(const std::string& text, std::function<bool(Task&, std::string&)> work,
              std::function<void(bool, const std::string&)> finish) {
    task_.reset(new Task());
    task_->text = text;
    finish_ = std::move(finish);
    appLog("task: %s", text.c_str());
    taskStart_ = std::time(nullptr);
    progressShown_ = text;
    progressPercent_ = 0;
    OpenProgressbar(ICON_INFORMATION, T("title"), text.c_str(), 0, progressTrampoline);
    Task* t = task_.get();
    thread_ = std::thread([t, work] {
        std::string err;
        bool ok = work(*t, err);
        if (t->cancel.load() && !ok) err = "cancelled";
        {
            std::lock_guard<std::mutex> lock(t->mutex);
            t->ok = ok;
            t->err = err;
        }
        t->done = true;
    });
    SetHardTimer("kn_task", taskTimer, 300);
}

void App::pollTask() {
    if (!task_) return;
    if (!task_->done.load()) {
        updateProgress();
        SetHardTimer("kn_task", taskTimer, 300);
        return;
    }
    thread_.join();
    CloseProgressbar();
    bool ok = task_->ok;
    std::string err = task_->err;
    task_.reset();
    auto finish = std::move(finish_);
    finish_ = nullptr;
    appLog("task done: %s %s", ok ? "ok" : "failed", err.c_str());
    if (finish) finish(ok, err);
}

// --- actions ------------------------------------------------------------------------------

void App::keyboard(const char* title, const std::string& init, bool password,
                   std::function<void(bool, const std::string&)> done) {
    std::snprintf(kbdBuf, sizeof kbdBuf, "%s", init.c_str());
    keyboardDone = [done](bool ok) { done(ok, trim(kbdBuf)); };
    OpenKeyboard(title, kbdBuf, sizeof kbdBuf - 1, password ? KBD_PASSWORD : KBD_ENTEXT, keyboardTrampoline);
}

// Keyboard for one setting; an empty or cancelled entry keeps the old value.
void App::editText(const char* title, std::string* value, bool password) {
    keyboard(title, password ? "" : *value, password, [this, value](bool ok, const std::string& v) {
        if (ok && !v.empty()) {
            *value = v;
            saveSettings();
        }
        draw();
    });
}

void App::askLogin(std::function<void()> then) {
    keyboard(T("email"), settings_.email, false, [this, then](bool ok, const std::string& email) {
        if (!ok || email.empty()) {
            draw();
            return;
        }
        settings_.email = email;
        saveSettings();
        keyboard(T("password"), "", true, [this, then](bool ok2, const std::string& password) {
            if (ok2 && !password.empty()) {
                settings_.password = password;
                saveSettings();
            }
            draw();
            if (ok2 && settings_.hasLogin() && then) then();
        });
    });
}

void App::drawMessage(const char* text, const char* button) {
    int w = ScreenWidth(), h = ScreenHeight();
    fonts(h);
    ClearScreen();
    SetFont(rowFont, BLACK);
    DrawTextRect(w / 10, h / 4, w * 8 / 10, h / 3, text, ALIGN_CENTER | VALIGN_MIDDLE);
    if (button) drawButton(button);
    FullUpdate();
}

bool App::online() {
    drawMessage(T("connecting"));
    int rc = NetConnect(nullptr);
    appLog("NetConnect rc=%d", rc);
    if (rc == NET_OK) return true;
    const char* why = NetError(rc);
    draw();
    info(ICON_ERROR, std::string(T("no_network")) + (why ? std::string("\n") + why : ""));
    return false;
}

void App::fetchLoans(std::function<void()> then) {
    auto rents = std::make_shared<std::vector<Rent>>();
    std::string email = settings_.email, password = settings_.password;
    // with a library catalogue also how many e-loans are borrowed there; its failure does not stop the loans
    bool askCatalog = !settings_.catUrl.empty() && !settings_.catWebOnly &&
                      !settings_.dawinci() && !settings_.searchOnly() && settings_.hasCatLogin();
    KatalogClient* k = askCatalog ? &katalog() : nullptr;
    int knownLimit = settings_.catLimitUrl == settings_.catUrl ? settings_.catLimit : -1;
    auto quota = std::make_shared<LoanQuota>();
    auto session = palmSession_;
    auto formats = std::make_shared<std::map<long long, std::string>>();  // of loans not asked about yet
    const std::vector<long long> known = store_.formatsKnown();
    run(T("loading"),
        [rents, email, password, session, k, knownLimit, quota, formats, known](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            PalmClient palm(http, email, password, session, appLog);
            // the library catalogue is asked at the same time; it has its own connection
            std::atomic<bool> stop{false}, done{false};
            std::thread library;
            if (k) library = std::thread([k, knownLimit, quota, &stop, &done] {
                auto start = std::chrono::steady_clock::now();
                std::string qerr;
                k->setCancel(&stop);
                if (!k->loanQuota(knownLimit, *quota, qerr)) {
                    appLog("quota failed: %s", qerr.c_str());
                    *quota = LoanQuota();
                }
                k->setCancel(nullptr);
                appLog("catalog quota: %.1f s",
                       std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count());
                done = true;
            });
            bool ok = palm.login(err) && palm.rents(*rents, err);
            // only nice to know: a failure or a cancel here keeps the loans
            const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(FORMATS_TIME_S);
            for (size_t i = 0; ok && i < rents->size() && std::chrono::steady_clock::now() < end; ++i) {
                const Rent& r = (*rents)[i];
                long long until = 0;
                if (std::find(known.begin(), known.end(), r.palmId) != known.end()) continue;
                if (parseTime(r.endTime, until) && until < now()) continue;
                std::string found, ferr;
                if (!fetchFormats(http, r, found, ferr)) {
                    appLog("formats %lld: %s", r.palmId, ferr.c_str());
                    break;
                }
                appLog("formats %lld: %s", r.palmId, found.c_str());
                (*formats)[r.palmId] = found;
            }
            if (k) {
                // without the loans the quota is of no use
                while (!done.load()) {
                    if (!ok || t.cancel.load()) stop = true;
                    usleep(50 * 1000);
                }
                library.join();
            }
            return ok;
        },
        [this, rents, then, quota, formats](bool ok, const std::string& err) {
            if (!ok) {
                draw();
                if (err != "cancelled") error(err);
                return;
            }
            appLog("loans: %d", static_cast<int>(rents->size()));
            quota_ = *quota;
            if (quota_.limit >= 0 && (quota_.limit != settings_.catLimit || settings_.catLimitUrl != settings_.catUrl)) {
                settings_.catLimit = quota_.limit;
                settings_.catLimitUrl = settings_.catUrl;
            }
            store_.merge(*rents, now());
            for (const auto& f : *formats) store_.setFormats(f.first, f.second);
            settings_.loansUpdated = now();
            saveSettings();
            loansKnown_ = true;
            linkPending(*rents);
            saveBooks();
            then();
            later([this] { maybeCheckUpdate(false); });  // the network is up now anyway
        });
}

// At start: forget expired books (when enabled), then welcome a new user or download new loans
// (when enabled); the update check follows.
void App::startActions() {
    if (settings_.autoClean) {
        int n = store_.cleanExpired(now());
        if (n > 0) {
            saveBooks();
            draw();
        }
        appLog("start: clean expired: %d", n);
    }
    if (!settings_.hasLogin()) {
        welcome();
        return;
    }
    if (settings_.autoDownload) syncNew();
    else maybeCheckUpdate(true);
}

// First start: what the application needs, then the e-mail and password, then the loans.
void App::welcome() {
    dialog(ICON_INFORMATION, T("welcome"), T("continue"), T("cancel"), nullptr, [this](int button) {
        draw();
        if (button != 1) return;
        askLogin([this] {
            if (settings_.autoDownload) syncNew();
            else refreshLoans();
        });
    });
}

// Downloads new loans without asking; with nothing new it just stays on the main screen.
void App::syncNew() {
    if (!online()) return;
    fetchLoans([this] {
        std::vector<long long> ids;
        for (Book* b : store_.toDownload(now())) ids.push_back(b->palmId);
        appLog("start: new loans: %d", static_cast<int>(ids.size()));
        if (ids.empty()) show(Screen::Main);
        else download(ids);
    });
}

void App::openLoans() {
    if (!settings_.hasLogin()) {
        askLogin([this] { refreshLoans(); });
        return;
    }
    if (settings_.loansUpdated == 0 && store_.visible().empty()) {  // nothing to show yet
        refreshLoans();
        return;
    }
    show(Screen::Loans);
    // Wi-Fi is never switched on for this: the books in the reader open without it
    if (!loansKnown_ && (QueryNetwork() & NET_CONNECTED) != 0)
        fetchLoans([this] { show(Screen::Loans); });
}

void App::refreshLoans() {
    if (!online()) return;
    fetchLoans([this] { show(Screen::Loans); });
}

void App::downloadNew() {
    if (!settings_.hasLogin()) {
        askLogin([this] { downloadNew(); });
        return;
    }
    if (!online()) return;
    fetchLoans([this] {
        std::vector<long long> ids;
        for (Book* b : store_.toDownload(now())) ids.push_back(b->palmId);
        std::vector<long long> deleted;
        for (Book* b : store_.deletedLoans(now())) deleted.push_back(b->palmId);
        if (ids.empty() && !deleted.empty()) {
            draw();
            dialog(ICON_QUESTION, Tf("nothing_new_deleted", static_cast<int>(deleted.size())), T("download"), T("close"),
                   nullptr, [this, deleted](int button) {
                       draw();
                       if (button == 1) download(deleted);
                   });
            return;
        }
        if (ids.empty()) {
            draw();
            info(ICON_INFORMATION, T("nothing_new"));
            return;
        }
        download(ids);
    });
}

void App::download(const std::vector<long long>& ids) {
    if (!settings_.hasLogin()) {
        askLogin([this, ids] { download(ids); });
        return;
    }
    if (!dirWritable(settings_.dir)) {
        draw();
        info(ICON_WARNING, Tf("folder_not_writable", settings_.dir.c_str()));
        return;
    }
    auto batch = std::make_shared<Batch>();
    batch->dir = settings_.dir;
    for (long long id : ids)
        if (Book* b = store_.find(id)) batch->books.push_back(*b);
    if (batch->books.empty() || !online()) return;
    runBatch(batch);
}

void App::runBatch(std::shared_ptr<Batch> batch) {
    batch->lost.clear();
    std::string email = settings_.email, password = settings_.password;
    auto session = palmSession_;
    run(T("loading"),
        [batch, email, password, session](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            PalmClient palm(http, email, password, session, appLog);
            if (!palm.login(err)) {
                if (!isConnectionError(err)) return false;
                batch->lost = err;
                return true;
            }
            http.setProgress(&t.now, &t.total);
            const std::vector<Book>& books = batch->books;
            for (size_t i = batch->results.size(); i < books.size() && !t.cancel.load(); ++i) {
                const std::string title = withFormats(books[i].title, books[i].formats);
                t.now = 0;
                t.total = 0;
                t.setText(Tf("downloading", static_cast<int>(i + 1), static_cast<int>(books.size()), title.c_str()));
                auto pause = [&t, &title] {
                    t.now = 0;
                    t.total = 0;
                    t.setText(Tf("download_retry", title.c_str()));
                    for (int k = 0; k < RETRY_PAUSE_S * 5 && !t.cancel.load(); ++k) usleep(200 * 1000);
                    return !t.cancel.load();
                };
                Result r{books[i].palmId, "", ""};
                if (!palm.downloadAgain(books[i], batch->dir, pause, r.filename, r.err)) {
                    r.filename.clear();
                    if (t.cancel.load()) break;
                    if (isConnectionError(r.err)) {  // the next books would fail as well
                        batch->lost = r.err;
                        break;
                    }
                }
                batch->results.push_back(r);
            }
            return true;
        },
        [this, batch](bool ok, const std::string& err) {
            const bool progress = batch->stored < batch->results.size();
            for (; batch->stored < batch->results.size(); ++batch->stored) {
                const Result& r = batch->results[batch->stored];
                if (r.filename.empty()) {
                    appLog("download %lld failed: %s", r.palmId, r.err.c_str());
                    continue;
                }
                store_.markDownloaded(r.palmId, r.filename, batch->dir);
                BookReady(joinPath(batch->dir, r.filename).c_str());
                appLog("downloaded %lld -> %s", r.palmId, r.filename.c_str());
            }
            saveBooks();
            if (progress) batch->reconnects = 0;
            if (ok && !batch->lost.empty() && batch->reconnects < MAX_RECONNECTS) {
                ++batch->reconnects;
                // only the main thread may switch Wi-Fi on
                drawMessage(T("reconnecting"));
                int rc = NetConnect(nullptr);
                appLog("connection lost (%s), NetConnect rc=%d", batch->lost.c_str(), rc);
                if (rc == NET_OK) {
                    runBatch(batch);
                    return;
                }
            }
            finishBatch(*batch, ok, err);
        });
}

void App::finishBatch(const Batch& batch, bool ok, const std::string& err) {
    int done = 0, failedN = 0;
    std::vector<std::string> files;
    std::string one;  // format and size of the last one
    std::string failed;
    for (size_t i = 0; i < batch.books.size(); ++i) {
        const bool tried = i < batch.results.size();
        if (tried && !batch.results[i].filename.empty()) {
            ++done;
            files.push_back(batch.results[i].filename);
            if (Book* b = store_.find(batch.books[i].palmId)) one = bookFormat(store_, *b);
        } else if (tried || !batch.lost.empty()) {  // else cancelled before its turn
            ++failedN;
            failed += batch.books[i].title + ": " + errorText(tried ? batch.results[i].err : batch.lost) + "\n";
        }
    }
    const std::string doneText = withFormats(Tf("downloaded_n", done), done == 1 ? one : formatCounts(files));
    screen_ = Screen::Loans;
    draw();
    if (!ok) {
        if (err != "cancelled") error(err);
        else if (done > 0) info(ICON_INFORMATION, doneText);
        return;
    }
    std::string text = doneText;
    if (failedN) text += "\n" + Tf("failed_n", failedN, failed.c_str());
    info(failedN ? ICON_WARNING : ICON_INFORMATION, text);
}

void App::bookTap(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b) return;
    if (store_.fileExists(*b)) openBook(store_.filePath(*b));
    else if (store_.isExpired(*b, now())) bookInfo(palmId);
    else download({palmId});
}

void App::bookMenu(long long palmId) {
    enum { Open = 1, Download, Info, Delete };
    Book* b = store_.find(palmId);
    if (!b) return;
    bool file = store_.fileExists(*b);
    std::vector<std::pair<int, std::string>> items;
    if (file) items.push_back({Open, T("open")});
    else if (!store_.isExpired(*b, now())) items.push_back({Download, T("download")});
    items.push_back({Info, T("book_info")});
    items.push_back({Delete, file ? T("delete_file") : T("remove_from_list")});
    std::string path = store_.filePath(*b);
    popupMenu(b->title, items, lastTapX_, lastTapY_, [this, palmId, path, file](int index) {
        draw();
        if (index == Open) openBook(path);
        else if (index == Download) download({palmId});
        else if (index == Info) bookInfo(palmId);
        else if (index == Delete) file ? deleteBook(palmId) : removeBook(palmId);
    });
}

// Title, authors and status; an expired book without a file can only leave the list, so it is offered.
void App::bookInfo(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b) return;
    std::string text = b->title;
    if (!b->authors.empty()) text += "\n" + b->authors;
    text += "\n" + bookStatus(store_, *b, now());
    draw();
    if (store_.fileExists(*b) || !store_.isExpired(*b, now())) {
        info(ICON_INFORMATION, text);
        return;
    }
    dialog(ICON_INFORMATION, text, T("remove_from_list"), T("close"), nullptr, [this, palmId](int button) {
        if (button == 1) {
            store_.deleteBook(palmId, now());
            saveBooks();
            appLog("removed %lld", palmId);
        }
        draw();
    });
}

// A book without a file: an active loan leaves the list until it expires, so it is confirmed.
void App::removeBook(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b) return;
    dialog(ICON_QUESTION, Tf("confirm_remove", b->title.c_str()), T("yes"), T("no"), nullptr,
           [this, palmId](int button) {
               if (button == 1) {
                   store_.deleteBook(palmId, now());
                   saveBooks();
                   appLog("removed %lld", palmId);
               }
               draw();
           });
}

// The system reader starts on top of the applications only when this one is gone:
// so it closes after a successful OpenBook. The firmware refuses (rc 1) a book downloaded by this very
// process, however long it waits (30 tries in 2 minutes with a PDF), and opens it at once after a
// restart of the application. So a refused book is opened by a new process (OPEN_PATH, tryOpen).
void App::openBook(const std::string& path) {
    iv_filetype* ft = FileType(path.c_str());
    const char* handler = GetFileHandler(path.c_str());
    appLog("open %s (handler %s, program %s)", path.c_str(), handler ? handler : "-",
           ft && ft->program ? ft->program : "-");
    int rc = OpenBook(path.c_str(), "", 0);
    appLog("OpenBook rc=%d", rc);
    if (rc == 0) {
        CloseApp();
        return;
    }
    if (writeFileAtomic(OPEN_PATH, path)) {
        openPath_ = path;
        draw();  // the waiting message stays until the new process draws its own
        if (restartApp()) return;
        openPath_.clear();
        removeFile(OPEN_PATH);
    }
    draw();
    info(ICON_WARNING, T("open_from_library"));
}

void App::tryOpen() {
    if (openPath_.empty()) return;
    int rc = OpenBook(openPath_.c_str(), "", 0);
    ++openTries_;
    appLog("OpenBook after restart rc=%d, try %d", rc, openTries_);
    if (rc == 0) {
        openPath_.clear();
        CloseApp();
        return;
    }
    if (openTries_ < OPEN_TRIES) {
        SetHardTimer("kn_open", openTimer, OPEN_PAUSE_MS);
        return;
    }
    openPath_.clear();
    draw();
    info(ICON_WARNING, T("open_from_library"));
}

void App::cancelOpen() {
    appLog("open: cancelled");
    removeFile(OPEN_PATH);
    openPath_.clear();
    draw();
}

void App::deleteBook(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b) return;
    dialog(ICON_QUESTION, Tf("confirm_delete", b->title.c_str()), T("yes"), T("no"), nullptr,
           [this, palmId](int button) {
               if (button == 1) {
                   store_.deleteBook(palmId, now());
                   saveBooks();
                   appLog("deleted %lld", palmId);
               }
               draw();
           });
}

// Forgetting the login needs a confirmation; "Cancel" is the first (preselected) button so a
// stray tap or OK press keeps the login.
void App::confirmLogout() {
    std::string text = Tf("confirm_logout", settings_.email.c_str());
    if (!later_.empty()) text += std::string("\n") + T("later_logout");
    dialog(ICON_QUESTION, text, T("cancel"), T("forget"), nullptr,
           [this](int button) {
               if (button == 2) {
                   settings_.forgetLogins();
                   katalog_.reset();
                   palmSession_->clear();
                   settings_.searchHistory.clear();
                   later_.clear();
                   removeFile(LATER_PATH);
                   quota_ = LoanQuota();
                   pending_.clear();
                   loansKnown_ = false;
                   settings_.loansUpdated = 0;
                   saveSettings();
                   appLog("login forgotten");
               }
               draw();
           });
}

void App::cleanExpired() {
    dialog(ICON_QUESTION, T("confirm_clean"), T("yes"), T("no"), nullptr, [this](int button) {
        if (button != 1) {
            draw();
            return;
        }
        int n = store_.cleanExpired(now());
        saveBooks();
        appLog("clean expired: %d", n);
        draw();
        info(ICON_INFORMATION, n > 0 ? Tf("deleted_n", n) : T("nothing_expired"));
    });
}

void App::openFolderBrowser() {
    folderDir_ = isDir(settings_.dir) && !storageRoot(settings_.dir).empty() ? settings_.dir : "";
    show(Screen::Folder);
}

void App::newFolder() {
    keyboard(T("folder_name"), "", false, [this](bool ok, const std::string& name) {
        if (!ok || name.empty()) {
            draw();
            return;
        }
        std::string path = joinPath(folderDir_, name);
        if (!validFolderName(name) || !makeDirs(path)) {
            appLog("cannot create folder %s", path.c_str());
            draw();
            info(ICON_WARNING, T("bad_folder_name"));
            return;
        }
        folderDir_ = path;
        show(Screen::Folder);
    });
}

// --- updates ------------------------------------------------------------------------------

// Automatic check of the version and of the list of libraries: at most once a day, only when enabled and for
// release builds. At start
// (connect == true) it switches Wi-Fi on quietly when needed; otherwise only when already online.
void App::maybeCheckUpdate(bool connect) {
    const bool version = updateDue(settings_.updateChecked, now());
    const bool list = updateDue(settings_.librariesChecked, now());
    if (!settings_.autoUpdate || updateThread_.joinable() || !isReleaseVersion(KN_VERSION) || (!version && !list))
        return;
    if ((QueryNetwork() & NET_CONNECTED) == 0) {
        // a list that failed is tried again only when online: not a reason to switch Wi-Fi on at every start
        if (!connect || !version) return;
        // NetConnectSilent is looked up at run time: a firmware without it must not stop the start
        using ConnectFn = int (*)(const char*);
        auto silent = reinterpret_cast<ConnectFn>(dlsym(RTLD_DEFAULT, "NetConnectSilent"));
        int rc = silent ? silent(nullptr) : NetConnect(nullptr);
        appLog("update: %s rc=%d", silent ? "NetConnectSilent" : "NetConnect", rc);
        draw();
        if (rc != NET_OK) return;
    }
    appLog("update: automatic check");
    updateDone_ = false;
    const long long serial = librariesSerial_;
    updateAsked_ = version;
    librariesAsked_ = list;
    updateThread_ = std::thread([this, serial, version, list] {
        Http http;
        Release rel;
        LibrariesDownload libraries;
        std::string err, librariesErr;
        bool ok = version && fetchRelease(http, rel, err);
        LibrariesCheck check = LibrariesCheck::Failed;
        if (list) check = fetchLibraries(http, serial, updateKeys(), libraries, librariesErr);
        {
            std::lock_guard<std::mutex> lock(updateMutex_);
            updateOk_ = ok;
            updateRelease_ = rel;
            updateErr_ = err;
            librariesCheck_ = check;
            librariesNew_ = libraries;
            librariesErr_ = librariesErr;
        }
        updateDone_ = true;
    });
    SetHardTimer("kn_update", updateTimer, 1000);
}

void App::pollUpdateCheck() {
    // wait for the thread, and for the user to finish any running task
    if (!updateDone_.load() || task_ || !openPath_.empty() || dialogOpen || keyboardDone || menuDone) {
        SetHardTimer("kn_update", updateTimer, 1000);
        return;
    }
    updateThread_.join();
    Release rel;
    bool ok;
    {
        std::lock_guard<std::mutex> lock(updateMutex_);
        ok = updateOk_;
        rel = updateRelease_;
        if (updateAsked_ && !ok) appLog("update: check failed: %s", updateErr_.c_str());
        if (librariesCheck_ == LibrariesCheck::Updated && librariesNew_.list.serial > librariesSerial_)
            useLibraries(librariesNew_);
        if (librariesCheck_ != LibrariesCheck::Failed) {
            settings_.librariesChecked = now();
            saveSettings();
        } else if (librariesAsked_) {
            appLog("libraries: check failed: %s", librariesErr_.c_str());
        }
        librariesNew_ = LibrariesDownload();
    }
    if (!ok) return;  // try again next time
    settings_.updateChecked = now();
    saveSettings();
    appLog("update: latest %s, installed %s", rel.version.c_str(), KN_VERSION);
    if (isNewer(rel.version, KN_VERSION) && !rel.url.empty() && rel.version != settings_.updateSkip)
        offerUpdate(rel);
}

void App::checkUpdateNow() {
    if (!online()) return;
    auto rel = std::make_shared<Release>();
    run(T("update_checking"),
        [rel](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            return fetchRelease(http, *rel, err);
        },
        [this, rel](bool ok, const std::string& err) {
            draw();
            if (!ok) {
                if (err != "cancelled") error(err);
                return;
            }
            settings_.updateChecked = now();
            saveSettings();
            appLog("update: latest %s, installed %s", rel->version.c_str(), KN_VERSION);
            if (!isNewer(rel->version, KN_VERSION)) info(ICON_INFORMATION, Tf("up_to_date", KN_VERSION));
            else if (rel->url.empty()) info(ICON_INFORMATION, Tf("update_no_file", rel->version.c_str()));
            else offerUpdate(*rel);
        });
}

void App::loadLibraries() {
    LibraryList list;
    parseLibraries(builtInLibrariesJson(), list);
    librariesSerial_ = list.serial;
    std::string json, minisig;
    // an older list than the built-in one is left from before an update of the application
    if (readFile(LIBRARIES_PATH, json) && readFile(LIBRARIES_SIGNATURE_PATH, minisig) &&
        openLibraries(json, minisig, updateKeys(), librariesSerial_, list)) {
        librariesSerial_ = list.serial;
        setKnownCatalogs(std::move(list.catalogs));
    }
    followLibraries();
    appLog("libraries: list %lld, %d libraries", librariesSerial_, static_cast<int>(knownCatalogs().size()));
}

void App::useLibraries(const LibrariesDownload& d) {
    makeDirs(CONFIG_DIR);
    if (!writeFileAtomic(LIBRARIES_PATH, d.json) || !writeFileAtomic(LIBRARIES_SIGNATURE_PATH, d.minisig))
        appLog("libraries: cannot save %s", LIBRARIES_PATH);  // used until the application exits
    librariesSerial_ = d.list.serial;
    setKnownCatalogs(d.list.catalogs);
    followLibraries();
    appLog("libraries: new list %lld, %d libraries", librariesSerial_, static_cast<int>(d.list.catalogs.size()));
}

void App::followLibraries() {
    if (!settings_.syncCatalog()) return;
    katalog_.reset();  // the system may be another one
    saveSettings();
}

void App::refreshLibraries() {
    if (!online()) return;
    auto found = std::make_shared<LibrariesDownload>();
    auto check = std::make_shared<LibrariesCheck>(LibrariesCheck::Failed);
    const long long serial = librariesSerial_;
    run(T("libraries_checking"),
        [found, check, serial](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            *check = fetchLibraries(http, serial, updateKeys(), *found, err);
            return *check != LibrariesCheck::Failed;
        },
        [this, found, check](bool ok, const std::string& err) {
            // the automatic check may have brought the same list meanwhile
            const bool updated = ok && *check == LibrariesCheck::Updated && found->list.serial > librariesSerial_;
            if (updated) useLibraries(*found);
            if (ok) {
                settings_.librariesChecked = now();
                saveSettings();
            }
            draw();
            if (!ok) {
                if (err != "cancelled") error(err);
                return;
            }
            info(ICON_INFORMATION, updated ? Tf("libraries_updated", static_cast<int>(knownCatalogs().size()))
                                           : std::string(T("libraries_current")));
        });
}

void App::offerUpdate(const Release& rel) {
    dialog(ICON_QUESTION, Tf("update_available", rel.version.c_str(), KN_VERSION), T("update_install"), T("later"),
           nullptr, [this, rel](int button) {
               draw();
               if (button == 1) installUpdate(rel);
           });
}

// Downloads the new program next to the running one, checks it is a program signed by the author, and replaces
// the running file (Linux keeps the old one open until the application exits). The old program
// stays as a backup until the new one confirms its first start (finishUpdate, LAUNCHER_SCRIPT).
void App::installUpdate(const Release& rel) {
    if (!online()) return;
    if (rel.sha256.empty()) appLog("update: GitHub states no SHA-256");
    run(T("update_installing"),
        [rel](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            // the signature first: without it there is no reason to download the program
            HttpResponse signature;
            if (rel.signatureUrl.empty()) {
                appLog("update: %s is not signed", rel.version.c_str());
                err = "bad signature";
                return false;
            }
            if (!http.request("GET", rel.signatureUrl, {}, "", 60, signature, err)) return false;
            if (signature.code >= 300) {
                err = "GitHub: HTTP " + std::to_string(signature.code);
                return false;
            }
            http.setProgress(&t.now, &t.total);
            std::string tmp = std::string(PROGRAM_PATH) + ".new";
            if (!http.fetchFile(rel.url, tmp, 300, err)) return false;
            std::string program;
            readFile(tmp, program);
            if (!looksLikeApp(program.substr(0, 16), static_cast<long long>(program.size())) ||
                (!rel.sha256.empty() && sha256Hex(program) != rel.sha256)) {
                std::remove(tmp.c_str());
                err = "invalid download";
                return false;
            }
            if (!verifyMinisign(program, signature.body, updateKeys(), updateComment(rel.version))) {
                appLog("update: the signature of %s is not valid", rel.version.c_str());
                std::remove(tmp.c_str());
                err = "bad signature";
                return false;
            }
            chmod(tmp.c_str(), 0755);
            std::remove(TRIED_PATH);
            std::remove(FAILED_PATH);
            bool marked = writeFileAtomic(PENDING_PATH, rel.version);
            sync();  // the new program is complete on the disk before it replaces the old one
            bool saved = marked && std::rename(PROGRAM_PATH, BACKUP_PATH) == 0;
            if (!saved || std::rename(tmp.c_str(), PROGRAM_PATH) != 0) {
                err = std::string("rename failed: ") + std::strerror(errno);
                if (saved) std::rename(BACKUP_PATH, PROGRAM_PATH);
                std::remove(PENDING_PATH);
                std::remove(tmp.c_str());
                return false;
            }
            sync();
            return true;
        },
        [this, rel](bool ok, const std::string& err) {
            draw();
            if (!ok) {
                if (err != "cancelled") error(err);
                return;
            }
            appLog("update: installed %s", rel.version.c_str());
            dialog(ICON_INFORMATION, Tf("update_done", rel.version.c_str()), T("restart"), T("later"), nullptr,
                   [this](int button) {
                       if (button != 1) draw();
                       else if (!restartApp()) CloseApp();
                   });
        });
}

// --- helpers ------------------------------------------------------------------------------

// Starts the (just replaced) program as a new task and closes this one. NewTask is looked up at
// run time; false: this firmware cannot do it and the application still runs.
bool App::restartApp() {
    using NewTaskFn = int (*)(const char*, const char* const[], const char*, const char*, const ibitmap*, unsigned int);
    auto newTask = reinterpret_cast<NewTaskFn>(dlsym(RTLD_DEFAULT, "NewTask"));
    int rc = -1;
    if (newTask) {
        const char* const args[] = {APP_PATH, nullptr};
        rc = newTask(APP_PATH, args, "knihovnicek", T("title"), nullptr, TASK_MAKEACTIVE);
    }
    appLog("restart: NewTask %s rc=%d", newTask ? "found" : "missing", rc);
    if (rc < 0) return false;
    CloseApp();
    return true;
}

// knihovnicek.app that is still the program (installed before the launcher, or replaced by the
// self-update of an older version) becomes applications/knihovnicek/knihovnicek, and the launcher
// script takes its place (see update.h). Without the launcher firmware 6.11+ does not start it.
// A launcher of another version is replaced too.
void App::installLauncher() {
    std::string head;
    if (!readFile(APP_PATH, head) || head == LAUNCHER_SCRIPT) return;
    if (!isProgramFile(head)) {
        bool ok = writeFileAtomic(APP_PATH, LAUNCHER_SCRIPT);
        if (ok) chmod(APP_PATH, 0755);
        appLog("launcher: %s", ok ? "replaced" : "replacing failed");
        return;
    }
    if (!makeDirs("/mnt/ext1/applications/knihovnicek") || std::rename(APP_PATH, PROGRAM_PATH) != 0) {
        appLog("launcher: moving the program failed: %s", std::strerror(errno));
        return;
    }
    chmod(PROGRAM_PATH, 0755);
    if (!writeFileAtomic(APP_PATH, LAUNCHER_SCRIPT)) {
        // without a launcher the menu has nothing to start: put the program back
        appLog("launcher: writing failed: %s", std::strerror(errno));
        std::rename(PROGRAM_PATH, APP_PATH);
        return;
    }
    chmod(APP_PATH, 0755);
    appLog("launcher: installed");
}

// Called once, after the first screen is drawn: confirms an update, or tells that the launcher
// brought the previous version back.
bool App::finishUpdate() {
    std::string pending, failed;
    readFile(PENDING_PATH, pending);
    readFile(FAILED_PATH, failed);
    switch (updateState(pending, failed, fileExistsOnDisk(BACKUP_PATH), KN_VERSION)) {
        case UpdateState::None:
            return false;
        case UpdateState::Confirm:
            appLog("update: %s confirmed", KN_VERSION);
            removeFile(PENDING_PATH);  // first: without it the launcher never brings the backup back
            removeFile(TRIED_PATH);
            removeFile(BACKUP_PATH);
            return false;
        case UpdateState::OldStillRuns:
            appLog("update: %s waits, %s still runs", pending.c_str(), KN_VERSION);
            removeFile(TRIED_PATH);
            return false;
        case UpdateState::Leftover:
            appLog("update: %s was interrupted", pending.c_str());
            removeFile(PENDING_PATH);
            removeFile(TRIED_PATH);
            return false;
        case UpdateState::RolledBack:
            break;
    }
    appLog("update: %s did not start, back to %s", failed.c_str(), KN_VERSION);
    removeFile(FAILED_PATH);
    settings_.updateSkip = failed;
    saveSettings();
    later([this, failed] {
        dialog(ICON_WARNING, Tf("update_failed", failed.c_str()), T("close"), nullptr, nullptr, [this](int) {
            draw();
            startActions();
        });
    });
    return true;
}

// Brings the menu icons up to date after a self-update, which downloads only the program. The
// desktop shows them after a restart of the reader.
void App::installIcons() {
    for (const IconFile& icon : desktopIcons()) {
        std::string current;
        if (readFile(icon.path, current) && current == icon.data) continue;
        bool ok = makeDirs("/mnt/ext1/applications/knihovnicek") && writeFileAtomic(icon.path, icon.data);
        appLog("icon: %s %s", icon.path.c_str(), ok ? "written" : "writing failed");
    }
}

// The CA certificates (assets/cacert.pem) come with the program for the same reason: an old file would
// one day stop verifying the servers on readers whose own certificates are too old (see Http::perform).
void App::installCertificates() {
    const std::string path = "/mnt/ext1/applications/knihovnicek/cacert.pem", data = caCertificates();
    std::string current;
    if (readFile(path, current) && current == data) return;
    bool ok = makeDirs("/mnt/ext1/applications/knihovnicek") && writeFileAtomic(path, data);
    appLog("certificates: %s", ok ? "written" : "writing failed");
}

// Adds the application with its icon to the desktop's view.json (see desktop.h). Keeps a backup
// of the original file and writes nothing when the backup fails or the file has an unknown shape.
void App::registerDesktop() {
    if (!fileExistsOnDisk("/mnt/ext1/applications/knihovnicek/icon.bmp")) return;
    std::string text, out;
    if (!readFile(VIEW_JSON_PATH, text)) {
        appLog("desktop: cannot read %s", VIEW_JSON_PATH);
        return;
    }
    if (!addDesktopEntry(text, out)) return;
    std::string backup = std::string(VIEW_JSON_PATH) + ".knihovnicek.bak";
    if (!fileExistsOnDisk(backup) && !writeFileAtomic(backup, text)) {
        appLog("desktop: cannot write backup %s", backup.c_str());
        return;
    }
    bool ok = writeFileAtomic(VIEW_JSON_PATH, out);
    appLog("desktop: icon %s", ok ? "registered" : "NOT registered (write failed)");
}

void App::saveBooks() {
    makeDirs(CONFIG_DIR);
    if (!writeFileAtomic(BOOKS_PATH, store_.save())) appLog("cannot save %s", BOOKS_PATH);
}

void App::saveSettings() {
    makeDirs(CONFIG_DIR);
    if (!writeFileAtomic(SETTINGS_PATH, settings_.serialize())) appLog("cannot save %s", SETTINGS_PATH);
}

// --- library catalogue --------------------------------------------------------------------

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
const size_t MAX_FOUND_LIBRARIES = 12;  // what one menu shows well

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
        if (!found.empty() && found.size() <= MAX_FOUND_LIBRARIES) {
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
    std::vector<std::pair<int, std::string>> items;
    std::vector<std::string> urls;  // not the pointers: a new list may replace the catalogues meanwhile
    for (const KnownCatalog* c : found) {
        urls.push_back(c->url);
        items.push_back({static_cast<int>(urls.size()), menuMark(settings_.catUrl == c->url, c->name)});
    }
    popupMenu(header, items, lastTapX_, lastTapY_, [this, urls](int index) {
        draw();
        if (index >= 1 && index <= static_cast<int>(urls.size())) saveKnownCatalog(urls[index - 1]);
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
    if (settings_.catWebOnly) showAddress(Tf("cat_web_only", settings_.catUrl.c_str()), settings_.catUrl);
    else draw();
}

// "Výsledkov: 42 · požičané 1 z 10"
std::string App::resultsTitle() const {
    return withQuota(Tf("results", results_.total), quota_);
}

void App::openSearch() {
    if (settings_.catUrl.empty()) {
        info(ICON_INFORMATION, T("no_cat_url"));
        return;
    }
    if (settings_.catWebOnly) {
        showAddress(Tf("cat_web_only", settings_.catUrl.c_str()), settings_.catUrl);
        return;
    }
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
                info(ICON_INFORMATION, T("no_results"));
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
    std::string sub = joinAuthors(w.authors);
    bool borrowed = isBorrowed(w);
    if (borrowed) sub = T("borrowed_mark") + (sub.empty() ? "" : " · " + sub);
    return Row{w.title.empty() ? std::string("?") : w.title, sub, [this, w] { openDetail(w); },
               borrowed ? Icon::BookFull : Icon::BookEmpty, nullptr};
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
    bool busy = task_ || !openPath_.empty() || dialogOpen || keyboardDone || menuDone;
    bool done = job->done.load();
    if (!busy && !descReady_ && job->descDone.load()) {
        descReady_ = true;
        formats_ = job->formats;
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

bool App::isBorrowed(const Work& w) {
    if (pending(w.workId)) return true;  // also when the last list of the catalogue failed
    if (std::find(quota_.works.begin(), quota_.works.end(), w.workId) != quota_.works.end()) return true;
    Book* b = store_.forWork(w.workId, settings_.catUrl, "", now());  // only a remembered loan, no guessing
    return b != nullptr;
}

PendingLoan* App::pending(long long workId) {
    for (PendingLoan& p : pending_)
        if (p.workId == workId) return &p;
    return nullptr;
}

App::BookAction App::detailAction(Book** book) {
    if (!isBorrowed(work_)) return BookAction::Borrow;
    if (pending(work_.workId)) return BookAction::Wait;
    Book* b = store_.forWork(work_.workId, settings_.catUrl, work_.title, now());
    if (book) *book = b;
    if (!b) return BookAction::Loans;
    return store_.fileExists(*b) ? BookAction::Open : BookAction::Download;
}

void App::detailButton() {
    Book* b = nullptr;
    switch (detailAction(&b)) {
        case BookAction::Borrow:
            if (settings_.searchOnly()) {
                const bool portal = settings_.portal();
                const std::string url = portal ? portalRecordUrl(settings_.catalog(), work_.palmId)
                                               : arlLoanUrl(settings_.catalog(), work_.workId);
                std::string text = Tf(portal ? "borrow_portal" : "borrow_on_web", url.c_str());
                if (!portal && url != settings_.catUrl) text += std::string("\n") + T("loan_link_beta");
                showAddress(text, url);
                return;
            }
            if (settings_.hasCatLogin()) {
                if (settings_.dawinci()) askDawinci(work_);
                else borrow(work_);
                return;
            }
            draw();  // the button is inverted
            info(ICON_INFORMATION, T(settings_.dawinci() ? "no_card_login" : "no_cat_login"));
            return;
        case BookAction::Open:
            openBook(store_.filePath(*b));
            return;
        case BookAction::Download:
            download({b->palmId});
            return;
        case BookAction::Wait:
            if (online()) awaitLoan(work_.workId);
            return;
        case BookAction::Loans:  // a loan that the stored list does not have
            if (settings_.hasLogin()) refreshLoans();
            else openLoans();
            return;
    }
}

void App::borrow(const Work& w) {
    if (!online()) return;
    KatalogClient* k = &katalog();
    auto posted = std::make_shared<bool>(false);  // written by the task, read after it has finished
    long long workId = w.workId;
    run(T("borrowing"),
        [k, workId, posted](Task& t, std::string& err) {
            k->setCancel(&t.cancel);
            bool sent = false;
            bool ok = k->borrow(workId, sent, err);
            *posted = sent;
            return ok;
        },
        [this, posted, w](bool ok, const std::string& err) {
            if (ok) borrowed(w);
            else borrowFailed(*posted, err);
        });
}

void App::borrowed(const Work& w) {
    if (quota_.known()) ++quota_.active;
    quota_.works.push_back(w.workId);
    if (later_.remove(settings_.catUrl, w.workId)) saveLater();
    PendingLoan p;
    p.workId = w.workId;
    p.title = w.title;
    if (w.workId == work_.workId) p.formats = formats_;
    p.known = loansKnown_;
    if (loansKnown_) p.before = store_.endTimes();
    pending_.push_back(p);
    draw();
    awaitLoan(w.workId);
}

void App::borrowFailed(bool posted, const std::string& err) {
    draw();
    if (borrowOutcomeUnknown(posted, err)) {
        appLog("borrow unknown: %s", err.c_str());
        info(ICON_WARNING, T("borrow_unknown"));
    } else if (err != "cancelled") {
        appLog("borrow failed: %s", err.c_str());
        bool card = err == "cat_bad_login" && settings_.dawinci();
        info(ICON_WARNING, card ? T("bad_card_login") : catalogErrorText(err));
    }
}

void App::askDawinci(const Work& w) {
    if (!online()) return;
    KatalogClient* k = &katalog();
    auto notice = std::make_shared<std::string>();
    long long workId = w.workId;
    run(T("loading"),
        [k, workId, notice](Task& t, std::string& err) {
            k->setCancel(&t.cancel);
            return k->dawinciNotice(workId, *notice, err);
        },
        [this, w, notice](bool ok, const std::string& err) {
            if (!ok) {
                borrowFailed(false, err);
                return;
            }
            draw();
            std::string terms = notice->empty() ? std::string(T("borrow_no_notice")) : Tf("borrow_notice", notice->c_str());
            dialog(ICON_QUESTION, Tf("borrow_ask", w.title.c_str()) + "\n\n" + terms, T("borrow"), T("cancel"), nullptr,
                   [this, w, notice](int button) {
                       draw();
                       if (button == 1) borrowDawinci(w, *notice);
                   });
        });
}

void App::borrowDawinci(const Work& w, const std::string& agreed) {
    if (!online()) return;
    KatalogClient* k = &katalog();
    struct Answer {
        bool posted = false;
        std::string message;
    };
    auto a = std::make_shared<Answer>();  // written by the task, read after it has finished
    long long workId = w.workId;
    run(T("borrowing"),
        [k, workId, agreed, a](Task& t, std::string& err) {
            k->setCancel(&t.cancel);
            return k->borrowDawinci(workId, agreed, a->posted, a->message, err);
        },
        [this, w, a](bool ok, const std::string& err) {
            if (ok) {
                borrowed(w);
            } else if (err == "cat_answer") {
                draw();
                info(ICON_WARNING, a->message.empty() ? std::string(T("borrow_unknown"))
                                                      : Tf("borrow_answer", a->message.c_str()) + "\n\n" + T("borrow_unknown"));
            } else {
                borrowFailed(a->posted, err);
            }
        });
}

void App::linkPending(const std::vector<Rent>& rents) {
    for (size_t i = 0; i < pending_.size();) {
        long long id = matchLoan(rents, pending_[i], now());
        if (id) {
            store_.link(id, pending_[i].workId, settings_.catUrl);
            store_.setFormats(id, pending_[i].formats);
            appLog("loan %lld is record %lld", id, pending_[i].workId);
            pending_.erase(pending_.begin() + static_cast<long>(i));
        } else {
            ++i;
        }
    }
}

// Palmknihy lists a new loan about a minute after the library lent it. The loan itself is safe
// whatever happens here: after a cancel or a failure it can be downloaded later as any other.
void App::awaitLoan(long long workId) {
    if (!settings_.hasLogin()) {
        askLogin([this, workId] { awaitLoan(workId); });
        return;
    }
    if (!dirWritable(settings_.dir)) {
        draw();
        info(ICON_WARNING, Tf("folder_not_writable", settings_.dir.c_str()));
        return;
    }
    PendingLoan* found = pending(workId);
    if (!found) return;
    struct Wait {
        std::vector<Rent> rents;  // the last answer
        bool listed = false;      // rents is filled
        Result file{0, "", ""};
        PendingLoan loan;
    };
    auto w = std::make_shared<Wait>();
    w->loan = *found;
    std::string email = settings_.email, password = settings_.password, dir = settings_.dir;
    auto session = palmSession_;
    run(T("loan_waiting"),
        [w, email, password, session, dir](Task& t, std::string& err) {
            Http http;
            http.setCancel(&t.cancel);
            PalmClient palm(http, email, password, session, appLog);
            if (!palm.login(err)) return false;
            auto end = std::chrono::steady_clock::now() + std::chrono::seconds(LOAN_WAIT_S);
            while (!t.cancel.load()) {
                std::vector<Rent> rents;
                std::string rerr;
                long long id = 0;
                if (palm.rents(rents, rerr)) {
                    w->rents = rents;
                    w->listed = true;
                    id = matchLoan(rents, w->loan, now());
                } else {
                    appLog("waiting for the loan: %s", rerr.c_str());  // the next try may work
                }
                for (const Rent& r : rents) {
                    if (!id || r.palmId != id) continue;
                    Book b;
                    b.palmId = r.palmId;
                    b.variantPalmId = r.variantPalmId;
                    b.title = r.title;
                    t.setText(Tf("downloading", 1, 1, withFormats(b.title, w->loan.formats).c_str()));
                    http.setProgress(&t.now, &t.total);
                    w->file.palmId = id;
                    w->file.err.clear();
                    if (palm.download(b, dir, w->file.filename, w->file.err)) return true;
                    w->file.filename.clear();
                    if (t.cancel.load()) return false;
                    http.setProgress(nullptr, nullptr);
                    t.now = 0;
                    t.total = 0;
                    if (w->file.err != "pending" && !isConnectionError(w->file.err)) return true;  // reported by finish
                    t.setText(T("loan_waiting"));
                    break;
                }
                if (std::chrono::steady_clock::now() >= end) return true;
                for (int i = 0; i < LOAN_PAUSE_S * 5 && !t.cancel.load(); ++i) usleep(200 * 1000);
            }
            return false;
        },
        [this, w, workId, dir](bool ok, const std::string& err) {
            if (PendingLoan* p = pending(workId)) *p = w->loan;
            if (w->listed) {
                store_.merge(w->rents, now());
                loansKnown_ = true;
                settings_.loansUpdated = now();
                saveSettings();
                linkPending(w->rents);
            }
            const Result& f = w->file;
            if (!f.filename.empty()) {
                store_.markDownloaded(f.palmId, f.filename, dir);
                BookReady(joinPath(dir, f.filename).c_str());
                appLog("downloaded %lld -> %s", f.palmId, f.filename.c_str());
            }
            saveBooks();
            draw();
            if (!f.filename.empty()) {
                std::string path = joinPath(dir, f.filename);
                Book* b = store_.find(f.palmId);
                dialog(ICON_INFORMATION, Tf("loan_ready", b ? withFormats(b->title, bookFormat(store_, *b)).c_str() : ""), T("open"), T("later"), nullptr,
                       [this, path](int button) {
                           draw();
                           if (button == 1) openBook(path);
                       });
            } else if (!ok) {
                if (err != "cancelled") error(err);
            } else if (f.palmId && f.err != "pending") {
                error(f.err);
            } else {
                info(ICON_INFORMATION, T("borrow_not_yet"));
            }
        });
}

void App::error(const std::string& err) {
    appLog("error: %s", err.c_str());
    info(ICON_ERROR, errorText(err));
}

}  // namespace kn
