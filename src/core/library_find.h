// Finding a library in the list of known catalogues by its town or name (Settings), without a network.
#pragma once
#include <string>
#include <vector>

#include "katalog.h"

namespace kn {

// Lower case without Slovak and Czech diacritics; everything but letters and digits is a space.
std::string foldText(const std::string& s);
// Known catalogues where every word of the query starts a word of the name or of the town: "zil", "BRNO".
// Pointers into knownCatalogs(), in its order; none for an empty query.
std::vector<const KnownCatalog*> findLibraries(const std::string& query);

}  // namespace kn
