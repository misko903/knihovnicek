// Self-update from the latest GitHub release (asset "knihovnicek.bin" = knihovnicek.app); logic of
// knihovnicek.koplugin/nk_update.lua.
#pragma once
#include <string>

namespace kn {

extern const char* const UPDATE_API;    // GitHub API: latest release of misko903/knihovnicek
extern const char* const UPDATE_ASSET;  // "knihovnicek.bin"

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
