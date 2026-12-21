// Parsing of Palmknihy mobile-app API answers (see knihovnicek.koplugin/nk_palmknihy.lua).
#pragma once
#include <string>
#include <vector>

namespace kn {

extern const char* const PALM_BASE;  // "https://prodapp.palmknihy.cz"

struct Rent {
    long long palmId = 0;
    long long variantPalmId = 1;
    std::string title, authors, endTime;
    std::string formats;  // of the files lent: "EPUB", "EPUB, PDF"; "" = the answer does not say
    long long size = 0;   // bytes of the file when there is just one, 0 = not known
};

// Authors for display: each person once, even when Palmknihy lists several spellings of the name
// ("Arthur Conan Doyle, Sir Arthur Conan Doyle, Sir Doyle"); titles such as "Sir" are kept as
// written in the first spelling.
std::string joinAuthors(const std::vector<std::string>& names);

struct FileInfo {
    bool ready = false;
    std::string url, baseName;
};

// POST /users/login/ answer -> token.
bool parseLogin(const std::string& body, std::string& token, std::string& err);
// GET /rents/?refresh answer -> e-book loans (audiobooks and entries without palm_id are skipped).
bool parseRents(const std::string& body, std::vector<Rent>& out, std::string& err);
// GET /v3/books/file/<palm_id>/<variant>/ answer. ready == false: Palmknihy is still preparing the file.
bool parseFileInfo(const std::string& body, long long palmId, FileInfo& out, std::string& err);
// JSON body of the login request.
std::string loginBody(const std::string& email, const std::string& password);

}  // namespace kn
