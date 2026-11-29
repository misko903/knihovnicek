#include "paths.h"

#include <algorithm>

#include "util.h"

namespace kn {

std::string parentDir(const std::string& path) {
    std::string p = path;
    while (p.size() > 1 && p.back() == '/') p.pop_back();
    size_t slash = p.rfind('/');
    if (slash == std::string::npos || slash == 0) return "/";
    return p.substr(0, slash);
}

std::string joinPath(const std::string& dir, const std::string& name) {
    if (!dir.empty() && dir.back() == '/') return dir + name;
    return dir + "/" + name;
}

std::string storageRoot(const std::string& path) {
    for (const char* root : {"/mnt/ext1", "/mnt/ext2"}) {
        std::string r = root;
        if (path == r || path.compare(0, r.size() + 1, r + "/") == 0) return r;
    }
    return "";
}

bool validFolderName(const std::string& name) {
    std::string n = trim(name);
    return !n.empty() && n[0] != '.' && n.find('/') == std::string::npos;
}

void sortVisibleDirs(std::vector<std::string>& names) {
    names.erase(std::remove_if(names.begin(), names.end(),
                               [](const std::string& n) { return n.empty() || n[0] == '.'; }),
                names.end());
    std::sort(names.begin(), names.end(),
              [](const std::string& a, const std::string& b) { return toLower(a) < toLower(b); });
}

}  // namespace kn
