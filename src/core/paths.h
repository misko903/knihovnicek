// Path helpers for the folder browser.
#pragma once
#include <string>
#include <vector>

namespace kn {

std::string parentDir(const std::string& path);
std::string joinPath(const std::string& dir, const std::string& name);
// "/mnt/ext1" or "/mnt/ext2" the path lies on, else "".
std::string storageRoot(const std::string& path);
// A name for a new folder: not empty, no "/", not hidden (".x") or "..".
bool validFolderName(const std::string& name);
// Drops hidden entries and sorts case-insensitively.
void sortVisibleDirs(std::vector<std::string>& names);

}  // namespace kn
