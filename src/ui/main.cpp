// Knihovníček for PocketBook: loans of e-books from Palmknihy.
#include <inkview.h>

#include <cstring>

#include "app.h"

namespace {

kn::App* app = nullptr;

int handler(int type, int par1, int par2) {
    if (!app) app = new kn::App();
    return app->onEvent(type, par1, par2);
}

}  // namespace

int main(int argc, char** argv) {
    if (argc == 2 && !std::strcmp(argv[1], "--check")) return 0;  // the launcher asks if the libraries load
    kn::appLog("main %s", KN_VERSION);  // a missing log line means the program never started
    InkViewMain(handler);
    return 0;
}
