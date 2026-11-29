// Probe: logs in to Palmknihy and shows the number of loans. Checks the build, libcurl,
// HTTPS certificates and the network on the device before the full interface exists.
// Every step is written on the screen and into /mnt/ext1/system/knihovnicek-probe.log.
#include <inkview.h>

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>

#include "fsutil.h"
#include "i18n.h"
#include "palm_client.h"
#include "settings.h"

namespace {

const char* const LOG_PATH = "/mnt/ext1/system/knihovnicek-probe.log";

kn::Settings settings;
char kbd[256];
FILE* logFile = nullptr;
ifont* font = nullptr;
std::string screenLog;

void logf(const char* fmt, ...) {
    if (!logFile) return;
    std::time_t now = std::time(nullptr);
    char stamp[32];
    std::strftime(stamp, sizeof stamp, "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    std::fprintf(logFile, "[%s] ", stamp);
    va_list ap;
    va_start(ap, fmt);
    std::vfprintf(logFile, fmt, ap);
    va_end(ap);
    std::fputc('\n', logFile);
    std::fflush(logFile);
}

// Appends a line to the on-screen log and repaints it.
void status(const std::string& line) {
    logf("status: %s", line.c_str());
    screenLog += line + "\n";
    ClearScreen();
    if (!font) font = OpenFont("LiberationSans", 28, 1);
    SetFont(font, BLACK);
    DrawTextRect(30, 30, ScreenWidth() - 60, ScreenHeight() - 60,
                 (std::string("Knihovníček – sonda " KN_VERSION "\n\n") + screenLog).c_str(), ALIGN_LEFT | VALIGN_TOP);
    FullUpdate();
}

void quit(int) {
    logf("quit");
    CloseApp();
}

void showResult(int icon, const std::string& text) {
    status(text);
    Dialog(icon, kn::T("title"), text.c_str(), kn::T("close"), nullptr, quit);
}

void run() {
    logf("run: start");
    status(kn::T("connecting"));
    int rc = NetConnect(nullptr);
    logf("NetConnect rc=%d", rc);
    if (rc != NET_OK) {
        const char* why = NetError(rc);
        showResult(ICON_ERROR, std::string(kn::T("no_network")) + (why ? std::string("\n") + why : ""));
        return;
    }
    status("Wi-Fi OK, Palmknihy: login…");
    kn::Http http;
    http.setDebugFile(logFile);
    kn::PalmClient palm(http, settings.email, settings.password);
    std::string err;
    if (!palm.login(err)) {
        logf("login failed: %s", err.c_str());
        showResult(ICON_ERROR, err == "bad_login" ? kn::T("bad_login") : kn::Tf("error", err.c_str()));
        return;
    }
    status(std::string("Login OK. ") + kn::T("loading"));
    std::vector<kn::Rent> rents;
    if (!palm.rents(rents, err)) {
        logf("rents failed: %s", err.c_str());
        showResult(ICON_ERROR, kn::Tf("error", err.c_str()));
        return;
    }
    logf("rents: %d", static_cast<int>(rents.size()));
    for (const auto& r : rents) logf("  %lld %s (%s) %s", r.palmId, r.title.c_str(), r.authors.c_str(), r.endTime.c_str());
    showResult(ICON_INFORMATION, kn::Tf("probe_ok", static_cast<int>(rents.size())));
}

// Runs outside the keyboard callback, after the keyboard has closed and the screen is free.
void runLater() { SetHardTimer("kn_probe_run", run, 500); }

void saveSettings() {
    bool ok = kn::makeDirs("/mnt/ext1/system/config") && kn::writeFileAtomic(kn::SETTINGS_PATH, settings.serialize());
    logf("settings saved: %s", ok ? "yes" : "NO");
}

void gotPassword(char* text) {
    logf("keyboard: password %s", text && *text ? "entered" : "cancelled");
    if (!text || !*text) {
        CloseApp();
        return;
    }
    settings.password = text;
    saveSettings();
    runLater();
}

void gotEmail(char* text) {
    logf("keyboard: e-mail %s", text && *text ? "entered" : "cancelled");
    if (!text || !*text) {
        CloseApp();
        return;
    }
    settings.email = text;
    kbd[0] = '\0';
    OpenKeyboard(kn::T("password"), kbd, sizeof kbd - 1, KBD_PASSWORD, gotPassword);
}

void start() {
    std::string text;
    bool read = kn::readFile(kn::SETTINGS_PATH, text);
    if (read) settings.parse(text);
    logf("settings: file %s, login %s", read ? "found" : "missing", settings.hasLogin() ? "set" : "not set");
    if (settings.hasLogin()) {
        runLater();
        return;
    }
    std::strncpy(kbd, settings.email.c_str(), sizeof kbd - 1);
    OpenKeyboard(kn::T("email"), kbd, sizeof kbd - 1, KBD_ENTEXT, gotEmail);
}

int handler(int type, int par1, int par2) {
    logf("event %d (%d, %d)", type, par1, par2);
    switch (type) {
        case EVT_INIT:
            kn::setLang(currentLang() ? currentLang() : "");
            logf("init: lang=%s", currentLang() ? currentLang() : "(null)");
            break;
        case EVT_SHOW: {
            static bool started = false;
            if (!started) {
                started = true;
                status("start");
                start();
            }
            break;
        }
        case EVT_KEYPRESS:
            if (par1 == IV_KEY_BACK || par1 == IV_KEY_HOME) quit(0);
            break;
        default:
            break;
    }
    return 0;
}

}  // namespace

int main() {
    logFile = std::fopen(LOG_PATH, "a");
    logf("==== probe %s ====", KN_VERSION);
    kn::Http::globalInit();
    InkViewMain(handler);
    return 0;
}
