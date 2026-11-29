#include "app.h"

#include <inkview.h>
#include <sys/stat.h>

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>

#include "fsutil.h"
#include "i18n.h"
#include "palm_client.h"
#include "util.h"

namespace kn {

namespace {

const char* const LOG_PATH = "/mnt/ext1/system/knihovnicek.log";
const long MAX_LOG = 256 * 1024;

FILE* logFile = nullptr;
std::function<void()> laterFn;
std::function<void(bool)> keyboardDone;  // argument: false when the keyboard was cancelled
std::function<void(int)> dialogDone;
std::function<void(const std::string&)> folderDone;
char kbdBuf[512];
char dirBuf[1024];
ifont* titleFont = nullptr;
ifont* rowFont = nullptr;
ifont* subFont = nullptr;

void laterTrampoline() {
    auto fn = std::move(laterFn);
    laterFn = nullptr;
    if (fn) fn();
}

void keyboardTrampoline(char* text) {
    auto fn = std::move(keyboardDone);
    keyboardDone = nullptr;
    bool ok = text != nullptr;
    appLog("keyboard %s", ok ? "ok" : "cancelled");
    if (fn) later([fn, ok] { fn(ok); });
}

void dialogTrampoline(int button) {
    appLog("dialog button %d", button);
    auto fn = std::move(dialogDone);
    dialogDone = nullptr;
    if (fn) later([fn, button] { fn(button); });
}

void folderTrampoline(char* path) {
    auto fn = std::move(folderDone);
    folderDone = nullptr;
    std::string p = path ? path : "";
    if (fn) later([fn, p] { fn(p); });
}

void dialog(int icon, const std::string& text, const char* b1, const char* b2, const char* b3,
            std::function<void(int)> done) {
    dialogDone = std::move(done);
    if (b3)
        Dialog3(icon, T("title"), text.c_str(), b1, b2, b3, dialogTrampoline);
    else
        Dialog(icon, T("title"), text.c_str(), b1, b2, dialogTrampoline);
}

void info(int icon, const std::string& text) { dialog(icon, text, T("close"), nullptr, nullptr, nullptr); }

long long now() { return static_cast<long long>(std::time(nullptr)); }

}  // namespace

void later(std::function<void()> fn) {
    laterFn = std::move(fn);
    SetHardTimer("kn_later", laterTrampoline, 150);
}

void appLog(const char* fmt, ...) {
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
    std::string text;
    if (readFile(SETTINGS_PATH, text)) settings_.parse(text);
    if (readFile(BOOKS_PATH, text) && !store_.load(text)) appLog("books file broken, starting empty");
}

// --- screens ------------------------------------------------------------------------------

void App::show(Screen s) {
    screen_ = s;
    pager_.reset();
    draw();
}

void App::buildRows() {
    rows_.clear();
    switch (screen_) {
        case Screen::Main:
            rows_.push_back({T("my_loans"), "", [this] { openLoans(); }});
            rows_.push_back({T("download_new"), "", [this] { downloadNew(); }});
            rows_.push_back({T("clean_expired"), "", [this] { cleanExpired(); }});
            rows_.push_back({T("settings"), "", [this] { show(Screen::Settings); }});
            rows_.push_back({T("about"), "", [this] { about(); }});
            break;
        case Screen::Loans: {
            auto todo = store_.toDownload(now());
            if (!todo.empty()) {
                std::vector<long long> ids;
                for (Book* b : todo) ids.push_back(b->palmId);
                rows_.push_back({std::string(T("download_all")) + " (" + std::to_string(ids.size()) + ")", "",
                                 [this, ids] { download(ids); }});
            }
            for (Book* b : store_.visible()) {
                long long id = b->palmId;
                std::string sub = bookStatus(store_, *b, now());
                if (!b->authors.empty()) sub = b->authors + " · " + sub;
                rows_.push_back({b->title, sub, [this, id] { bookDialog(id); }});
            }
            if (rows_.empty()) rows_.push_back({T("no_loans"), "", nullptr});
            break;
        }
        case Screen::Settings:
            rows_.push_back({T("email"), settings_.email.empty() ? T("unset") : settings_.email,
                             [this] { editText(T("email"), &settings_.email, false); }});
            rows_.push_back({T("password"), settings_.password.empty() ? T("unset") : "••••••",
                             [this] { editText(T("password"), &settings_.password, true); }});
            rows_.push_back({T("folder"), settings_.dir, [this] { chooseFolder(); }});
            if (settings_.hasLogin())
                rows_.push_back({T("logout"), "", [this] {
                                     settings_.email.clear();
                                     settings_.password.clear();
                                     saveSettings();
                                     draw();
                                 }});
            break;
    }
}

void App::draw() {
    width_ = ScreenWidth();
    height_ = ScreenHeight();
    margin_ = width_ / 25;
    headerH_ = height_ / 10;
    footerH_ = height_ / 13;
    rowH_ = height_ / 11;
    if (!titleFont) titleFont = OpenFont(DEFAULTFONTB, height_ / 34, 1);
    if (!rowFont) rowFont = OpenFont(DEFAULTFONTB, height_ / 44, 1);
    if (!subFont) subFont = OpenFont(DEFAULTFONT, height_ / 54, 1);

    buildRows();
    int page = pager_ ? pager_->page() : 0;
    pager_.reset(new Pager(headerH_, height_ - footerH_, rowH_, static_cast<int>(rows_.size())));
    for (int i = 0; i < page; ++i) pager_->next();

    ClearScreen();
    const char* title = screen_ == Screen::Loans ? T("my_loans") : screen_ == Screen::Settings ? T("settings") : T("title");
    SetFont(titleFont, BLACK);
    int tx = margin_;
    if (screen_ != Screen::Main) {
        DrawTextRect(margin_, 0, headerH_, headerH_, "‹", ALIGN_LEFT | VALIGN_MIDDLE);
        tx = margin_ + headerH_ * 2 / 3;
    }
    DrawTextRect(tx, 0, width_ - tx - margin_, headerH_, title, ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
    FillArea(0, headerH_ - 3, width_, 3, BLACK);

    int first = pager_->first();
    for (int r = 0; r < pager_->perPage() && first + r < static_cast<int>(rows_.size()); ++r) {
        const Row& row = rows_[first + r];
        int y = headerH_ + r * rowH_;
        int w = width_ - 2 * margin_;
        if (row.subtitle.empty()) {
            SetFont(rowFont, row.action ? BLACK : DGRAY);
            DrawTextRect(margin_, y, w, rowH_, row.title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
        } else {
            SetFont(rowFont, BLACK);
            DrawTextRect(margin_, y + rowH_ / 8, w, rowH_ / 2, row.title.c_str(), ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
            SetFont(subFont, DGRAY);
            DrawTextRect(margin_, y + rowH_ / 2, w, rowH_ * 3 / 8, row.subtitle.c_str(),
                         ALIGN_LEFT | VALIGN_MIDDLE | DOTS);
        }
        DrawLine(margin_, y + rowH_ - 1, width_ - margin_, y + rowH_ - 1, LGRAY);
    }

    if (pager_->pageCount() > 1) {
        int fy = height_ - footerH_;
        FillArea(0, fy, width_, 2, BLACK);
        SetFont(titleFont, BLACK);
        DrawTextRect(margin_, fy, width_ / 3, footerH_, "‹", ALIGN_LEFT | VALIGN_MIDDLE);
        DrawTextRect(width_ - margin_ - width_ / 3, fy, width_ / 3, footerH_, "›", ALIGN_RIGHT | VALIGN_MIDDLE);
        char buf[32];
        std::snprintf(buf, sizeof buf, "%d / %d", pager_->page() + 1, pager_->pageCount());
        SetFont(rowFont, BLACK);
        DrawTextRect(0, fy, width_, footerH_, buf, ALIGN_CENTER | VALIGN_MIDDLE);
    }
    FullUpdate();
}

void App::busy(const std::string& text) {
    appLog("busy: %s", text.c_str());
    int w = ScreenWidth(), h = ScreenHeight();
    ClearScreen();
    if (!titleFont) titleFont = OpenFont(DEFAULTFONTB, h / 34, 1);
    if (!rowFont) rowFont = OpenFont(DEFAULTFONTB, h / 44, 1);
    SetFont(titleFont, BLACK);
    DrawTextRect(w / 25, 0, w - 2 * w / 25, h / 10, T("title"), ALIGN_LEFT | VALIGN_MIDDLE);
    FillArea(0, h / 10 - 3, w, 3, BLACK);
    SetFont(rowFont, BLACK);
    DrawTextRect(w / 10, h / 3, w * 8 / 10, h / 3, text.c_str(), ALIGN_CENTER | VALIGN_MIDDLE);
    FullUpdate();
}

void App::tap(int x, int y) {
    if (!pager_) return;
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
    int idx = pager_->itemAt(y);
    if (idx >= 0 && idx < static_cast<int>(rows_.size()) && rows_[idx].action) {
        auto action = rows_[idx].action;  // the action may rebuild rows_
        InvertAreaBW(0, headerH_ + (idx - pager_->first()) * rowH_, width_, rowH_);
        PartialUpdate(0, headerH_ + (idx - pager_->first()) * rowH_, width_, rowH_);
        action();
    }
}

void App::back() {
    if (screen_ == Screen::Main) {
        CloseApp();
        return;
    }
    show(Screen::Main);
}

int App::onEvent(int type, int par1, int par2) {
    switch (type) {
        case EVT_INIT:
            setLang(currentLang() ? currentLang() : "");
            SetPanelType(PANEL_DISABLED);
            appLog("start %s, lang %s", KN_VERSION, currentLang() ? currentLang() : "?");
            break;
        case EVT_SHOW:
            draw();
            if (!started_) {
                started_ = true;
                if (!settings_.hasLogin()) later([this] { askLogin(nullptr); });
            }
            break;
        case EVT_POINTERUP:
            tap(par1, par2);
            break;
        case EVT_KEYPRESS:
            if (par1 == IV_KEY_BACK) back();
            else if (par1 == IV_KEY_HOME) CloseApp();
            else if ((par1 == IV_KEY_PREV || par1 == IV_KEY_LEFT) && pager_) {
                pager_->prev();
                draw();
            } else if ((par1 == IV_KEY_NEXT || par1 == IV_KEY_RIGHT) && pager_) {
                pager_->next();
                draw();
            }
            break;
        case EVT_EXIT:
            appLog("exit");
            break;
        default:
            break;
    }
    return 0;
}

// --- actions ------------------------------------------------------------------------------

void App::askLogin(std::function<void()> then) {
    editText(T("email"), &settings_.email, false);
    auto afterEmail = std::move(keyboardDone);
    keyboardDone = [this, afterEmail, then](bool ok) {
        afterEmail(ok);
        if (!ok || settings_.email.empty()) return;
        editText(T("password"), &settings_.password, true);
        auto afterPassword = std::move(keyboardDone);
        keyboardDone = [this, afterPassword, then](bool ok2) {
            afterPassword(ok2);
            if (ok2 && settings_.hasLogin() && then) then();
        };
    };
}

// Keyboard for one setting; an empty or cancelled entry keeps the old value.
void App::editText(const char* title, std::string* value, bool password) {
    std::snprintf(kbdBuf, sizeof kbdBuf, "%s", password ? "" : value->c_str());
    keyboardDone = [this, value](bool ok) {
        std::string v = trim(kbdBuf);
        if (ok && !v.empty()) {
            *value = v;
            saveSettings();
        }
        draw();
    };
    OpenKeyboard(title, kbdBuf, sizeof kbdBuf - 1, password ? KBD_PASSWORD : KBD_ENTEXT, keyboardTrampoline);
}

bool App::online() {
    busy(T("connecting"));
    int rc = NetConnect(nullptr);
    appLog("NetConnect rc=%d", rc);
    if (rc == NET_OK) return true;
    const char* why = NetError(rc);
    draw();
    info(ICON_ERROR, std::string(T("no_network")) + (why ? std::string("\n") + why : ""));
    return false;
}

bool App::fetchLoans(std::string& err) {
    busy(T("loading"));
    Http http;
    PalmClient palm(http, settings_.email, settings_.password);
    std::vector<Rent> rents;
    if (!palm.login(err) || !palm.rents(rents, err)) return false;
    appLog("loans: %d", static_cast<int>(rents.size()));
    store_.merge(rents);
    saveBooks();
    return true;
}

void App::openLoans() {
    if (!settings_.hasLogin()) {
        askLogin([this] { openLoans(); });
        return;
    }
    if (!online()) return;
    std::string err;
    bool ok = fetchLoans(err);
    show(Screen::Loans);
    if (!ok) error(err);
}

void App::downloadNew() {
    if (!settings_.hasLogin()) {
        askLogin([this] { downloadNew(); });
        return;
    }
    if (!online()) return;
    std::string err;
    if (!fetchLoans(err)) {
        draw();
        error(err);
        return;
    }
    std::vector<long long> ids;
    for (Book* b : store_.toDownload(now())) ids.push_back(b->palmId);
    if (ids.empty()) {
        draw();
        info(ICON_INFORMATION, T("nothing_new"));
        return;
    }
    download(ids);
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
    if (!online()) return;
    busy(T("loading"));
    Http http;
    PalmClient palm(http, settings_.email, settings_.password);
    std::string err;
    if (!palm.login(err)) {
        draw();
        error(err);
        return;
    }
    int done = 0;
    std::string failed;
    int failedN = 0;
    for (size_t i = 0; i < ids.size(); ++i) {
        Book* b = store_.find(ids[i]);
        if (!b) continue;
        std::string title = b->title;
        busy(Tf("downloading", static_cast<int>(i + 1), static_cast<int>(ids.size()), title.c_str()));
        std::string filename;
        if (palm.download(*b, settings_.dir, filename, err)) {
            store_.markDownloaded(ids[i], filename, settings_.dir);
            saveBooks();
            BookReady((settings_.dir + "/" + filename).c_str());
            appLog("downloaded %lld -> %s", ids[i], filename.c_str());
            ++done;
        } else {
            appLog("download %lld failed: %s", ids[i], err.c_str());
            ++failedN;
            failed += title + ": " + (err == "pending" ? T("pending") : err) + "\n";
        }
    }
    std::string text = Tf("downloaded_n", done);
    if (failedN) text += "\n" + Tf("failed_n", failedN, failed.c_str());
    screen_ = Screen::Loans;
    draw();
    info(failedN ? ICON_WARNING : ICON_INFORMATION, text);
}

void App::bookDialog(long long palmId) {
    Book* b = store_.find(palmId);
    if (!b) return;
    std::string text = b->title;
    if (!b->authors.empty()) text += "\n" + b->authors;
    text += "\n" + bookStatus(store_, *b, now());
    if (store_.fileExists(*b)) {
        std::string path = store_.filePath(*b);
        dialog(ICON_QUESTION, text, T("open"), T("delete_file"), T("close"), [this, palmId, path](int button) {
            if (button == 1) {
                appLog("open %s", path.c_str());
                OpenBook(path.c_str(), "", 0);
            } else if (button == 2) {
                deleteBook(palmId);
            } else {
                draw();
            }
        });
    } else if (store_.isExpired(*b, now())) {
        draw();
        info(ICON_INFORMATION, text);
    } else {
        dialog(ICON_QUESTION, text, T("download"), T("close"), nullptr, [this, palmId](int button) {
            if (button == 1) download({palmId});
            else draw();
        });
    }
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

void App::chooseFolder() {
    std::snprintf(dirBuf, sizeof dirBuf, "%s", settings_.dir.c_str());
    folderDone = [this](const std::string& path) {
        std::string p = path;
        while (p.size() > 1 && p.back() == '/') p.pop_back();
        if (p.empty() || p == settings_.dir) {
            draw();
            return;
        }
        if (!dirWritable(p)) {
            appLog("folder not writable: %s", p.c_str());
            draw();
            info(ICON_WARNING, Tf("folder_not_writable", settings_.dir.c_str()));
            return;
        }
        settings_.dir = p;
        saveSettings();
        appLog("folder: %s", p.c_str());
        draw();
    };
    OpenDirectorySelector(T("folder"), dirBuf, sizeof dirBuf, folderTrampoline);
}

void App::about() { info(ICON_INFORMATION, Tf("about_text", KN_VERSION)); }

// --- helpers ------------------------------------------------------------------------------

void App::saveBooks() {
    makeDirs("/mnt/ext1/system/config");
    if (!writeFileAtomic(BOOKS_PATH, store_.save())) appLog("cannot save %s", BOOKS_PATH);
}

void App::saveSettings() {
    makeDirs("/mnt/ext1/system/config");
    if (!writeFileAtomic(SETTINGS_PATH, settings_.serialize())) appLog("cannot save %s", SETTINGS_PATH);
}

void App::error(const std::string& err) {
    appLog("error: %s", err.c_str());
    if (err == "bad_login") info(ICON_ERROR, T("bad_login"));
    else if (err.find("curl 28") == 0) info(ICON_ERROR, T("timeout"));
    else info(ICON_ERROR, Tf("error", err.c_str()));
}

}  // namespace kn
