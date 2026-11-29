// Small HTTPS client on top of libcurl.
#pragma once
#include <string>
#include <vector>

namespace kn {

struct HttpResponse {
    long code = 0;
    std::string body, contentType, contentDisposition;
};

class Http {
public:
    Http();
    ~Http();
    Http(const Http&) = delete;
    Http& operator=(const Http&) = delete;

    // method "GET" or "POST"; body is sent for POST. Follows redirects.
    bool request(const std::string& method, const std::string& url, const std::vector<std::string>& headers,
                 const std::string& body, long timeoutSec, HttpResponse& out, std::string& err);
    // Downloads url into finalPathNoExt + ".part", then renames it to finalPathNoExt + ext
    // (ext from the answer's headers). On failure the .part file is removed.
    bool download(const std::string& url, const std::string& finalPathNoExt, long timeoutSec, std::string& ext,
                  std::string& err);

private:
    // Runs the prepared handle; retries with a bundled CA file when the system one fails.
    int perform(void* curl, std::string& err);
    std::string caFile_;  // empty: system default
    bool caResolved_ = false;
};

}  // namespace kn
