// The list of libraries, assets/kniznice.json. A copy of it is built in (tools/gen_libraries.py); a newer one comes
// from GitHub, so that a library can be added without a new version of the application.
#pragma once
#include <string>
#include <vector>

#include "katalog.h"

namespace kn {

struct LibraryList {
    long long serial = 0;  // grows with every published list
    std::vector<KnownCatalog> catalogs;
};

// false, and out untouched, when anything in the list is wrong: it decides where the reader's password is sent.
// Libraries of a system this version does not know are left out, unless the app only downloads their books (webOnly).
bool parseLibraries(const std::string& json, LibraryList& out);
std::string builtInLibrariesJson();

}  // namespace kn
