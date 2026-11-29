// Probe: logs in to Palmknihy and shows the number of loans. Checks the build, libcurl,
// HTTPS certificates and the network on the device before the full interface exists.
#include <inkview.h>

#include <cstring>
#include <string>
#include <vector>

#include "fsutil.h"
#include "i18n.h"
#include "palm_client.h"
#include "settings.h"

namespace {

kn::Settings settings;
char kbd[256];

void quit(int) { CloseApp(); }

void showResult(int icon, const std::string& text) {
    Dialog(icon, kn::T("title"), text.c_str(), kn::T("close"), nullptr, quit);
}

void run() {
    Message(ICON_WIFI, kn::T("title"), kn::T("connecting"), 1500);
    int rc = NetConnect(nullptr);
    if (rc != NET_OK) {
        const char* why = NetError(rc);
        showResult(ICON_ERROR, std::string(kn::T("no_network")) + (why ? std::string("\n") + why : ""));
        return;
    }
    ShowHourglass();
    kn::Http http;
    kn::PalmClient palm(http, settings.email, settings.password);
    std::string err;
    std::vector<kn::Rent> rents;
    bool ok = palm.login(err) && palm.rents(rents, err);
    HideHourglass();
    if (ok)
        showResult(ICON_INFORMATION, kn::Tf("probe_ok", static_cast<int>(rents.size())));
    else if (err == "bad_login")
        showResult(ICON_ERROR, kn::T("bad_login"));
    else
        showResult(ICON_ERROR, kn::Tf("error", err.c_str()));
}

void saveSettings() {
    kn::makeDirs("/mnt/ext1/system/config");
    kn::writeFileAtomic(kn::SETTINGS_PATH, settings.serialize());
}

void gotPassword(char* text) {
    if (!text || !*text) {
        CloseApp();
        return;
    }
    settings.password = text;
    saveSettings();
    run();
}

void gotEmail(char* text) {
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
    if (kn::readFile(kn::SETTINGS_PATH, text)) settings.parse(text);
    if (settings.hasLogin()) {
        run();
        return;
    }
    std::strncpy(kbd, settings.email.c_str(), sizeof kbd - 1);
    OpenKeyboard(kn::T("email"), kbd, sizeof kbd - 1, KBD_ENTEXT, gotEmail);
}

int handler(int type, int par1, int) {
    switch (type) {
        case EVT_INIT:
            kn::setLang(currentLang() ? currentLang() : "");
            break;
        case EVT_SHOW: {
            static bool started = false;
            ClearScreen();
            FullUpdate();
            if (!started) {
                started = true;
                start();
            }
            break;
        }
        case EVT_KEYPRESS:
            if (par1 == IV_KEY_BACK || par1 == IV_KEY_HOME) CloseApp();
            break;
        default:
            break;
    }
    return 0;
}

}  // namespace

int main() {
    InkViewMain(handler);
    return 0;
}
