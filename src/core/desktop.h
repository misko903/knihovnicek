// Registers the application with its icon in the PocketBook desktop (config/desktop/view.json).
#pragma once
#include <string>

namespace kn {

extern const char* const VIEW_JSON_PATH;  // "/mnt/ext1/system/config/desktop/view.json"

// Sets the title and icons of the user application "UR_knihovnicek" (and removes the entry
// "U_knihovnicek" written by version 1). Returns true and the new JSON in out when something changed; false when
// the entry is already there or the file does not have the expected shape (then nothing is written).
bool addDesktopEntry(const std::string& viewJson, std::string& out);

}  // namespace kn
