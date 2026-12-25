// The application: start, events, background tasks, dialogs and the keyboard. The other parts of App:
// app_screens.cpp, app_loans.cpp, app_update.cpp, app_catalog.cpp, app_borrow.cpp.
#include "app.h"

#include <dlfcn.h>
#include <sys/stat.h>

#include <cstdarg>
#include <cstdio>
#include <ctime>
#include <mutex>

#include "app_internal.h"
#include "fsutil.h"
#include "i18n.h"
#include "katalog_client.h"
#include "util.h"

namespace kn {

namespace {

const char* const LOG_PATH = "/mnt/ext1/system/knihovnicek.log";
const long MAX_LOG = 256 * 1024;

FILE* logFile = nullptr;
std::function<void()> laterFn;
std::function<void(bool)> keyboardDone;  // argument: false when the keyboard was cancelled
std::function<void(int)> dialogDone;
bool dialogOpen = false;  // a Dialog is on screen
char kbdBuf[512];

void laterTrampoline() {
    auto fn = std::move(laterFn);
    laterFn = nullptr;
    if (fn) fn();
}

void taskTimer() {
    if (theApp) theApp->pollTask();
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

void dialogTrampoline(int button) {
    appLog("dialog button %d", button);
    dialogOpen = false;
    auto fn = std::move(dialogDone);
    dialogDone = nullptr;
    if (fn) later([fn, button] { fn(button); });
}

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

// The buttons for turning pages: 1 forward, -1 back, 0 another button. Some readers have a second pair.
int pageStep(int key) {
    switch (key) {
        case IV_KEY_NEXT: case IV_KEY_NEXT2: case IV_KEY_RIGHT: return 1;
        case IV_KEY_PREV: case IV_KEY_PREV2: case IV_KEY_LEFT: return -1;
        default: return 0;
    }
}

}  // namespace

App* theApp = nullptr;
ifont* titleFont = nullptr;
ifont* rowFont = nullptr;
ifont* boldFont = nullptr;
ifont* subFont = nullptr;

bool windowOpen() { return dialogOpen || keyboardDone || menuDone; }

void openTimer() {
    if (theApp) theApp->tryOpen();
}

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

void fonts(int h) {
    if (titleFont) return;
    std::string medium = mediumFont();
    appLog("fonts: using %s", medium.c_str());
    titleFont = OpenFont(medium.c_str(), h / 25, 1);
    rowFont = OpenFont(medium.c_str(), h / 32, 1);
    boldFont = OpenFont(DEFAULTFONTB, h / 32, 1);
    subFont = OpenFont(DEFAULTFONT, h / 40, 1);
}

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
            } else if (const int step = pageStep(par1)) {
                turnPage(step);
            } else if (par1 == IV_KEY_MENU) {
                if (screen_ == Screen::Main) show(Screen::Settings);
            } else {
                appLog("key %d is not used", par1);  // for reports of a button that does nothing
            }
            break;
        case EVT_EXIT:
            appLog("exit");
            if (bookJob_) bookJob_->cancel = true;  // its thread is detached
            if (formatsJob_) formatsJob_->cancel = true;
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

void App::saveBooks() {
    makeDirs(CONFIG_DIR);
    if (!writeFileAtomic(BOOKS_PATH, store_.save())) appLog("cannot save %s", BOOKS_PATH);
}

void App::saveSettings() {
    makeDirs(CONFIG_DIR);
    if (!writeFileAtomic(SETTINGS_PATH, settings_.serialize())) appLog("cannot save %s", SETTINGS_PATH);
}

void App::error(const std::string& err) {
    appLog("error: %s", err.c_str());
    info(ICON_ERROR, errorText(err));
}

}  // namespace kn
