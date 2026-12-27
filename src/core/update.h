// Self-update from the latest GitHub release: one package for every reader, "knihovnicek-pocketbook.zip", the
// same one people install by hand, signed with minisign in "knihovnicek-pocketbook.zip.minisig" (see
// docs/podpisovanie.md). Versions up to 0.8.2 took the program alone, "knihovnicek.bin" or "knihovnicek-rk3566.bin".
//
// applications/knihovnicek.app is a shell script (LAUNCHER_SCRIPT, assets/knihovnicek.app) that
// starts the program applications/knihovnicek/knihovnicek: firmware 6.11 and newer refuses
// libinkview.so in other applications unless GLIBC_TUNABLES allows its executable stack.
//
// Readers with RK3566 cannot run that program (hard-float libraries). They have their own one, built with
// KN_RK3566: applications/knihovnicek/knihovnicek-rk3566. The package holds both and the script picks one; an
// update takes out of it and replaces only the program that runs.
#pragma once
#include <string>
#include <vector>

namespace kn {

extern const char* const UPDATE_API;    // GitHub API: latest release of misko903/knihovnicek
extern const char* const UPDATE_ASSET;  // "knihovnicek-pocketbook.zip"
extern const char* const UPDATE_SIGNATURE;  // UPDATE_ASSET + ".minisig"
extern const char* const APP_PATH;      // "/mnt/ext1/applications/knihovnicek.app" (the script)
extern const char* const PROGRAM_PATH;  // ".../applications/knihovnicek/knihovnicek" or "...-rk3566"
extern const char* const LAUNCHER_SCRIPT;
// State of an update, next to the program (the launcher script works with the same files):
extern const char* const BACKUP_PATH;   // PROGRAM_PATH + ".old": the previous program
extern const char* const PENDING_PATH;  // update.pending: version that has not confirmed its start yet
extern const char* const TRIED_PATH;    // update.tried: the launcher has already started it once
extern const char* const FAILED_PATH;   // update.failed: version the launcher replaced with the backup

// An ELF program: knihovnicek.app that is still the program itself (installed before the
// launcher, or replaced by the self-update of an older version).
bool isProgramFile(const std::string& head);

struct Release {
    std::string version;  // tag, e.g. "v0.2.0"
    std::string url;      // download of the package; empty when the release has none
    std::string signatureUrl;  // its minisign signature; empty when the release is not signed
    std::string sha256;   // its SHA-256 (lower-case hex); empty when GitHub does not state it
    std::vector<std::string> notes;  // what is new (releaseNotes of its description)
};

const size_t RELEASE_NOTES_MAX = 8;  // items; one more says that the list goes on
// The items of the first list in the description of a release (Markdown, "- **Lead:** text"): the bold lead
// alone where an item has one, else the item without formatting, shortened. Stops at the notes GitHub
// generates ("## What's Changed", "**Full Changelog**").
std::vector<std::string> releaseNotes(const std::string& body);

// "v0.1.0" / "0.1" style version (a development build such as "dev" is not one).
bool isReleaseVersion(const std::string& v);
// True when latest is strictly newer than current (missing parts count as 0).
bool isNewer(const std::string& latest, const std::string& current);
bool parseRelease(const std::string& json, Release& out, std::string& err);
// At most one automatic check a day.
bool updateDue(long long lastCheck, long long now);
// Only a package signed with one of these keys may be installed (src/core/update_keys.inc) ...
std::vector<std::string> updateKeys();
// ... and with this signed comment, so that an old package cannot be offered as a new version.
std::string updateComment(const std::string& version);
// The program for this reader out of a downloaded package; false (and program empty) when the package is damaged
// or has none.
bool programFromPackage(const std::string& zip, std::string& program);
// The program of a package: an ELF program of a plausible size (not an error page).
bool looksLikeApp(const std::string& head, long long size);

// What the running program finds after its first screen is drawn.
enum class UpdateState {
    None,
    Confirm,       // this is the new version and it works: drop the marks and the backup
    OldStillRuns,  // the reader still starts the old program (until a restart): not a failed try
    Leftover,      // an interrupted update: nothing was replaced, drop the marks
    RolledBack,    // the launcher brought this version back: tell the user
};
UpdateState updateState(const std::string& pending, const std::string& failed, bool hasBackup,
                        const std::string& current);

}  // namespace kn
