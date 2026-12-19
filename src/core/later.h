// Books saved for later ("Na neskôr"): library records the reader may want to borrow one day.
// Kept only in the reader, as a JSON list, the newest first.
#pragma once
#include <string>
#include <vector>

#include "katalog.h"

namespace kn {

const size_t LATER_SIZE = 100;  // books of all libraries together

extern const char* const LATER_PATH;  // "/mnt/ext1/system/config/knihovnicek-later.json"

class LaterList {
public:
    bool load(const std::string& json);  // false (and empty) when the text is broken
    std::string save() const;

    // catalog is the address of the library: record numbers of two libraries may be equal.
    bool has(const std::string& catalog, long long workId) const;
    // Puts the book first (once). False when the list is full; nothing is dropped.
    bool add(const std::string& catalog, const Work& w);
    bool remove(const std::string& catalog, long long workId);  // false when it is not there
    void clear() { items_.clear(); }
    std::vector<Work> of(const std::string& catalog) const;  // books of one library
    bool empty() const { return items_.empty(); }

private:
    struct Item {
        std::string catalog;
        Work work;
    };
    std::vector<Item> items_;
};

}  // namespace kn
