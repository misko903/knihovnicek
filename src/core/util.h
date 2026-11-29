// Pure helpers ported from knihovnicek.koplugin/nk_util.lua.
#pragma once
#include <map>
#include <string>

namespace kn {

// ISO 8601 "YYYY-MM-DD[THH:MM[:SS[.fff]]][Z|+HH:MM|-HH:MM]" or "YYYYMMDD" -> Unix time (UTC).
bool parseTime(const std::string& iso, long long& epoch);
// File-system safe name; fallback when nothing usable is left.
std::string safeName(const std::string& s, const std::string& fallback);
std::string urlDecode(const std::string& s);
// "a=1&b=x%20y" -> {a: "1", b: "x y"}; the first value of a key wins.
std::map<std::string, std::string> parseQuery(const std::string& q);
// File extension of a download from its Content-Type / Content-Disposition (default ".epub").
std::string extensionFor(const std::string& contentType, const std::string& contentDisposition);
// Unix time -> "DD.MM.YYYY" (UTC).
std::string formatDate(long long epoch);
std::string toLower(std::string s);
std::string trim(const std::string& s);

}  // namespace kn
