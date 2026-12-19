// Http without a network for the tests of src/net: fake_http.cpp is linked instead of http.cpp.
// A test queues the answers, the client gets them in that order, and every request is recorded.
#pragma once
#include <deque>
#include <string>
#include <vector>

namespace kt {

struct FakeNet {
    struct Answer {
        long code;
        std::string body, location;
        std::string err;  // not empty: the transfer fails
    };
    struct Call {
        std::string method, url, body, headers;
    };
    std::deque<Answer> answers;
    std::vector<Call> calls;
    std::vector<std::string> cookies;  // "host name=value"

    void page(const std::string& body) { answers.push_back({200, body, "", ""}); }
    void redirect(const std::string& to) { answers.push_back({302, "", to, ""}); }
    void status(long code) { answers.push_back({code, "", "", ""}); }
    void fail(const std::string& err) { answers.push_back({0, "", "", err}); }
    // How many requests had this method and a URL containing part.
    int count(const std::string& method, const std::string& part) const;
};

FakeNet& net();       // the one the fake Http uses
FakeNet& resetNet();  // empties it first

}  // namespace kt
