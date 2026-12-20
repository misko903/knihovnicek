// Newer list of libraries (libraries.h) from the main branch on GitHub.
#pragma once
#include <string>
#include <vector>

#include "http.h"
#include "libraries.h"

namespace kn {

extern const char* const LIBRARIES_URL;  // the signature is at the same address with ".minisig"

struct LibrariesDownload {
    std::string json, minisig;  // to be kept in the reader
    LibraryList list;
};

enum class LibrariesCheck { Failed, Current, Updated };

// Asks for the small signature first and for the list only when its serial is higher than current.
// out is filled only when the answer is Updated, err when it is Failed.
LibrariesCheck fetchLibraries(Http& http, long long current, const std::vector<std::string>& keys,
                              LibrariesDownload& out, std::string& err);

}  // namespace kn
