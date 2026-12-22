#include <fstream>
#include <sstream>

#include "libraries.h"
#include "test.h"

namespace {

std::string readText(const char* path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream os;
    os << in.rdbuf();
    return os.str();
}

std::string list(const std::string& entries, const std::string& serial = "7") {
    return "{\"serial\":" + serial + ",\"slovak\":[{\"region\":\"Žilinský kraj\",\"libraries\":[" + entries + "]}]}";
}

std::string entry(const std::string& name, const std::string& url, const std::string& system,
                  const std::string& more = "") {
    return "{\"name\":\"" + name + "\",\"url\":\"" + url + "\",\"system\":\"" + system + "\"" + more + "}";
}

}  // namespace

TEST(libraries_built_in_is_the_asset) {
    CHECK(kn::builtInLibrariesJson() == readText("assets/kniznice.json"));  // else run tools/gen_libraries.py
    kn::LibraryList l;
    CHECK(kn::parseLibraries(kn::builtInLibrariesJson(), l));
    CHECK_EQ(l.catalogs.size(), kn::knownCatalogs().size());
    CHECK(l.serial >= 1);
}

TEST(libraries_parse) {
    kn::LibraryList l;
    CHECK(kn::parseLibraries(list(entry("A", "https://a.example.sk", "dawinci")), l));
    CHECK_EQ(l.serial, 7LL);
    CHECK_EQ(l.catalogs.size(), size_t(1));
    CHECK_EQ(l.catalogs[0].name, std::string("A"));
    CHECK_EQ(l.catalogs[0].region, std::string("Žilinský kraj"));
    CHECK(l.catalogs[0].dawinci && !l.catalogs[0].czech && !l.catalogs[0].webOnly);
    CHECK(kn::parseLibraries("{\"serial\":8,\"czech\":[{\"region\":\"\",\"libraries\":[" +
                                 entry("B", "https://www.library.sk/arl-b", "arl", ",\"webOnly\":true") + "]}]}", l));
    CHECK_EQ(l.catalogs.size(), size_t(1));
    CHECK(l.catalogs[0].czech && l.catalogs[0].webOnly && !l.catalogs[0].dawinci);
}

TEST(libraries_eloan_limit) {
    auto limit = [](const std::string& more) {
        kn::LibraryList l;
        CHECK(kn::parseLibraries(list(entry("A", "https://a.example.sk", "dawinci", more)), l));
        return l.catalogs.empty() ? -2 : l.catalogs[0].eloanLimit;
    };
    CHECK_EQ(limit(""), -1);
    CHECK_EQ(limit(",\"eloanLimit\":3"), 3);
    // a wrong one is only left out, the library stays
    for (const char* bad : {"0", "-1", "2.5", "100", "1e300", "\"3\"", "true", "null"})
        CHECK_EQ(limit(std::string(",\"eloanLimit\":") + bad), -1);
    CHECK_EQ(kn::catalogEloanLimit("https://opac.mestskakniznica.sk"), 3);
    CHECK_EQ(kn::catalogEloanLimit("https://ttkjf.dawinci.sk"), -1);
    CHECK_EQ(kn::catalogEloanLimit("https://unknown.example.sk"), -1);
}

TEST(libraries_unknown_system_is_skipped) {
    const std::string known = entry("A", "https://a.example.sk", "tritius");
    kn::LibraryList l;
    CHECK(kn::parseLibraries(list(entry("N", "https://n.example.sk", "new") + "," + known), l));
    CHECK_EQ(l.catalogs.size(), size_t(1));
    CHECK_EQ(l.catalogs[0].name, std::string("A"));
    CHECK(kn::parseLibraries(list(entry("N", "https://n.example.sk", "new", ",\"webOnly\":true") + "," + known), l));
    CHECK_EQ(l.catalogs.size(), size_t(2));
}

TEST(libraries_refused) {
    const std::string good = entry("A", "https://a.example.sk", "tritius");
    for (const std::string& json : {
             std::string(), std::string("[]"), std::string("<html>404"), list(good, "0"), list(good, "-3"),
             list(good, "1.5"), list(good, "\"7\""), list(""), std::string("{\"serial\":7}"),
             list(entry("A", "http://a.example.sk", "tritius")),    // the password would go unencrypted
             list(entry("A", "https://a.example.sk/", "tritius")),  // not as CatalogUrl::text()
             list(entry("A", "https://A.example.sk", "tritius")),
             list(good + "," + good),
             list(entry("", "https://a.example.sk", "tritius")),
             list("{\"name\":\"A\",\"url\":\"https://a.example.sk\"}"),
             list(entry("A", "https://a.example.sk", "arl")),
             list(entry("A", "https://a.example.sk", "portal")),
             list(entry("A", "https://www.library.sk/arl-ruz", "tritius")),
             list(entry("A", "https://a.example.sk", "new")),  // nothing is left
         }) {
        kn::LibraryList l;
        l.serial = 3;
        CHECK(!kn::parseLibraries(json, l));
        CHECK_EQ(l.serial, 3LL);
    }
}

TEST(libraries_replaced) {
    const std::vector<kn::KnownCatalog> before = kn::knownCatalogs();
    kn::KnownCatalog a;
    a.name = "A";
    a.url = "https://a.example.sk";
    a.region = "Žilinský kraj";
    a.dawinci = true;
    kn::setKnownCatalogs({a});
    CHECK_EQ(kn::catalogName(a.url), std::string("A"));
    CHECK(kn::catalogDawinci(a.url));
    CHECK_EQ(kn::catalogRegions(false).size(), size_t(1));
    CHECK_EQ(kn::catalogLabel("https://most.tritius.cz"), std::string("most.tritius.cz"));  // no longer listed
    CHECK(kn::catalogCzech("https://most.tritius.cz"));
    kn::setKnownCatalogs(before);
    CHECK(!kn::catalogName("https://most.tritius.cz").empty());
    CHECK(kn::catalogCzech("https://www.library.sk/arl-vy"));
}
