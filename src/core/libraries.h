// The list of libraries, assets/kniznice.json. A copy of it is built in (tools/gen_libraries.py); a newer one comes
// from GitHub, so that a library can be added without a new version of the application.
#pragma once
#include <string>
#include <vector>

#include "katalog.h"

namespace kn {

extern const char* const LIBRARIES_PATH;  // the downloaded list in the reader ...
extern const char* const LIBRARIES_SIGNATURE_PATH;  // ... and its signature, checked at every start

struct LibraryList {
    long long serial = 0;  // grows with every published list
    std::vector<KnownCatalog> catalogs;
};

// false, and out untouched, when anything in the list is wrong: it decides where the reader's password is sent.
// Libraries of a system this version does not know are left out, unless the app only downloads their books (webOnly).
bool parseLibraries(const std::string& json, LibraryList& out);
std::string builtInLibrariesJson();

// The serial from the signed comment "kniznice.json <serial>" of a minisign signature; -1 when there is none.
long long signedSerial(const std::string& minisig);
// A list signed with one of the keys (updateKeys()) and newer than the serial newerThan; otherwise false.
bool openLibraries(const std::string& json, const std::string& minisig, const std::vector<std::string>& keys,
                   long long newerThan, LibraryList& out);

}  // namespace kn
