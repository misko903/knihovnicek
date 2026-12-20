#include "libraries_client.h"

#include <utility>

namespace kn {

const char* const LIBRARIES_URL = "https://raw.githubusercontent.com/misko903/knihovnicek/main/assets/kniznice.json";

namespace {

const size_t MAX_SIZE = 256 * 1024;  // the list has about 11 kB

bool get(Http& http, const std::string& url, std::string& body, std::string& err) {
    HttpResponse r;
    if (!http.request("GET", url, {}, "", 30, r, err)) return false;
    if (r.code != 200) {
        err = "GitHub: HTTP " + std::to_string(r.code);
        return false;
    }
    if (r.body.size() > MAX_SIZE) {
        err = "invalid download";
        return false;
    }
    body = std::move(r.body);
    return true;
}

}  // namespace

LibrariesCheck fetchLibraries(Http& http, long long current, const std::vector<std::string>& keys,
                              LibrariesDownload& out, std::string& err) {
    LibrariesDownload d;
    if (!get(http, std::string(LIBRARIES_URL) + ".minisig", d.minisig, err)) return LibrariesCheck::Failed;
    const long long serial = signedSerial(d.minisig);
    if (serial < 0) {
        err = "invalid download";
        return LibrariesCheck::Failed;
    }
    if (serial <= current) return LibrariesCheck::Current;
    if (!get(http, LIBRARIES_URL, d.json, err)) return LibrariesCheck::Failed;
    // also when GitHub's cache gives only one of the two files in the new version: the next check succeeds
    if (!openLibraries(d.json, d.minisig, keys, current, d.list)) {
        err = "bad signature";
        return LibrariesCheck::Failed;
    }
    out = std::move(d);
    return LibrariesCheck::Updated;
}

}  // namespace kn
