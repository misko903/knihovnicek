#include "fake_http.h"

#include "http.h"

namespace kt {

int FakeNet::count(const std::string& method, const std::string& part) const {
    int n = 0;
    for (const Call& c : calls)
        if (c.method == method && c.url.find(part) != std::string::npos) ++n;
    return n;
}

FakeNet& net() {
    static FakeNet n;
    return n;
}

FakeNet& resetNet() {
    net() = FakeNet();
    return net();
}

}  // namespace kt

namespace kn {

Http::Http() {}
Http::~Http() {}
void Http::enableCookies() {}
void Http::setCookie(const std::string& host, const std::string& name, const std::string& value) {
    kt::net().cookies.push_back(host + " " + name + "=" + value);
}

bool Http::request(const std::string& method, const std::string& url, const std::vector<std::string>& headers,
                   const std::string& body, long, HttpResponse& out, std::string& err) {
    std::string all;
    for (const auto& h : headers) all += h + "\n";
    kt::net().calls.push_back({method, url, body, all});
    out = HttpResponse();
    if (kt::net().answers.empty()) {
        err = "unexpected request: " + url;
        return false;
    }
    kt::FakeNet::Answer a = kt::net().answers.front();
    kt::net().answers.pop_front();
    if (!a.err.empty()) {
        err = a.err;
        return false;
    }
    out.code = a.code;
    out.body = a.body;
    out.location = a.location;
    return true;
}

bool Http::download(const std::string& url, const std::string& finalPathNoExt, long timeoutSec, std::string& ext,
                    std::string& err) {
    HttpResponse r;
    if (!request("DOWNLOAD", url, {}, finalPathNoExt, timeoutSec, r, err)) return false;
    ext = ".epub";
    return true;
}

}  // namespace kn
