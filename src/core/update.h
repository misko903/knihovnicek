// Self-update from the latest GitHub release (asset "knihovnicek.bin" = the program); logic of
// knihovnicek.koplugin/nk_update.lua.
//
// applications/knihovnicek.app is a shell script (LAUNCHER_SCRIPT, assets/knihovnicek.app) that
// starts the program applications/knihovnicek/knihovnicek: firmware 6.11 and newer refuses
// libinkview.so in other applications unless GLIBC_TUNABLES allows its executable stack.
#pragma once
#include <string>

namespace kn {

extern const char* const UPDATE_API;    // GitHub API: latest release of misko903/knihovnicek
extern const char* const UPDATE_ASSET;  // "knihovnicek.bin"
extern const char* const APP_PATH;      // "/mnt/ext1/applications/knihovnicek.app" (the script)
extern const char* const PROGRAM_PATH;  // "/mnt/ext1/applications/knihovnicek/knihovnicek"
extern const char* const LAUNCHER_SCRIPT;

// An ELF program: knihovnicek.app that is still the program itself (installed before the
// launcher, or replaced by the self-update of an older version).
bool isProgramFile(const std::string& head);

struct Release {
    std::string version;  // tag, e.g. "v0.2.0"
    std::string url;      // download of the application; empty when the release has none
};

// "v0.1.0" / "0.1" style version (a development build such as "dev" is not one).
bool isReleaseVersion(const std::string& v);
// True when latest is strictly newer than current (missing parts count as 0).
bool isNewer(const std::string& latest, const std::string& current);
bool parseRelease(const std::string& json, Release& out, std::string& err);
// At most one automatic check a day.
bool updateDue(long long lastCheck, long long now);
// A downloaded application: an ELF program of a plausible size (not an error page).
bool looksLikeApp(const std::string& head, long long size);

}  // namespace kn
