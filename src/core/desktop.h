// Registers the application with its icon in the PocketBook desktop (config/desktop/view.json).
//
// The firmware lists every program in /mnt/ext1/applications among the user's own applications,
// but does not accept an icon for those entries ("UR_<name>": it reports an error). An icon needs
// an own entry "U_knihovnicek", which is shown in a group with the PocketBook applications
// ("@Services", see addDesktopEntry) and needs the absolute path of the program (a relative one cannot be started).
#pragma once
#include <string>
#include <vector>

namespace kn {

extern const char* const VIEW_JSON_PATH;  // "/mnt/ext1/system/config/desktop/view.json"

// The icons of the desktop entry. The self-update replaces only the program, so the program carries
// them and writes them to the disk when they differ (App::installIcons).
struct IconFile {
    std::string path;  // absolute
    std::string data;  // the BMP file, the same as in assets/ (a test checks it)
};
std::vector<IconFile> desktopIcons();

// Writes "U_knihovnicek" (absolute path, title, icons) to "applications" and lists it in "@Services" (Cloud, Dropbox...),
// without that group in "@General" or the first one; fixes an entry with another path and removes "UR_knihovnicek". Returns
// true and the new JSON in out when something changed; false when everything is in place or the
// file does not have the expected shape (then nothing is written).
// sort: up to 0.8.0 the entry was in "@General"; true moves it from there and becomes false when it is done. It is done
// only once (Settings::desktopSort), the user may have moved the entry back.
bool addDesktopEntry(const std::string& viewJson, std::string& out, bool& sort);

}  // namespace kn
