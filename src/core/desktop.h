// Entries of the application in the PocketBook desktop (config/desktop/view.json).
//
// The firmware lists every program in /mnt/ext1/applications among the user's own applications
// by itself. Earlier versions tried to give it an icon: "U_knihovnicek" (a relative path the
// launcher could not start, put among the PocketBook applications) and "UR_knihovnicek" (the
// firmware does not accept icons for user apps and reports an error). Both are removed.
#pragma once
#include <string>

namespace kn {

extern const char* const VIEW_JSON_PATH;  // "/mnt/ext1/system/config/desktop/view.json"

// Removes "U_knihovnicek" (also from the groups) and "UR_knihovnicek". Returns true and the new
// JSON in out when something changed; false when there is nothing to remove or the file cannot
// be parsed (then nothing is written).
bool removeDesktopEntries(const std::string& viewJson, std::string& out);

}  // namespace kn
