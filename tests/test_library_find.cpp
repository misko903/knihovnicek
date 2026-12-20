// Finding a library by its town or name.
#include <string>

#include "library_find.h"
#include "portal.h"
#include "test.h"

namespace {
// Addresses of the found libraries, one per line.
std::string found(const std::string& query) {
    std::string s;
    for (const kn::KnownCatalog* c : kn::findLibraries(query)) s += std::string(c->url) + "\n";
    return s;
}
}  // namespace

TEST(fold_text) {
    CHECK_EQ(kn::foldText("Žilina, ĽUBOVŇA-Třebíč"), std::string("zilina  lubovna trebic"));
    CHECK_EQ(kn::foldText("Příliš žluťoučký kůň úpěl ďábelské ódy"), std::string("prilis zlutoucky kun upel dabelske ody"));
    CHECK_EQ(kn::foldText("Kŕdeľ ďatľov učí koňa žrať kôru, vĺča, mäso"),
             std::string("krdel datlov uci kona zrat koru  vlca  maso"));
}

TEST(find_libraries) {
    CHECK_EQ(found("zil"), std::string("https://zsk.tritius.sk\n"));
    CHECK_EQ(found("Žilina"), std::string("https://zsk.tritius.sk\n"));
    CHECK_EQ(found(" BRNO "), std::string("https://katalog.kjm.cz/arl-kjm\n"));
    CHECK_EQ(found("Brně"), std::string("https://katalog.kjm.cz/arl-kjm\n"));
    CHECK_EQ(found("kladno"), std::string("https://mkkl.tritius.cz\nhttps://ipac.svkkl.cz/arl-kl\n"));
    CHECK_EQ(found("ceske bud"), std::string("https://katalog.cbvk.cz/arl-cbvk\n"));
    CHECK_EQ(found("nove mesto nad vahom"), std::string("https://nmnv.dawinci.sk\n"));
    CHECK_EQ(found("most"), std::string("https://most.tritius.cz\n"));
    CHECK_EQ(found("knihovny.cz"), std::string("https://www.knihovny.cz\n"));
    CHECK_EQ(kn::findLibraries("bratislava").size(), size_t(5));
    CHECK(kn::findLibraries("knihovna").size() > 20);  // the app asks for a more exact name
    CHECK_EQ(found(""), std::string());
    CHECK_EQ(found(" ., "), std::string());
    CHECK_EQ(found("xyzabc"), std::string());
}

// The basic form of every town, as people type it: a name that inflects it needs an entry in TOWNS.
TEST(find_every_town) {
    for (const char* town :
         {"Bratislava", "Petržalka", "Ružinov", "Malacky", "Pezinok", "Trnava", "Senica", "Trenčín", "Prievidza",
          "Považská Bystrica", "Nové Mesto nad Váhom", "Nitra", "Nové Zámky", "Levice", "Topoľčany", "Žilina", "Čadca",
          "Dolný Kubín", "Ružomberok", "Banská Bystrica", "Zvolen", "Lučenec", "Rimavská Sobota", "Veľký Krtíš",
          "Kremnica", "Prešov", "Poprad", "Bardejov", "Levoča", "Humenné", "Stará Ľubovňa", "Svidník",
          "Vranov nad Topľou", "Spišská Nová Ves", "Michalovce", "Trebišov", "Rožňava", "České Budějovice",
          "Český Krumlov", "Milevsko", "Neznašov", "Vimperk", "Volyně", "Brno", "Moravský Krumlov", "Vyškov", "Karlovy Vary",
          "Havlíčkův Brod", "Pelhřimov", "Telč", "Třebíč", "Dobruška", "Náchod", "Jilemnice", "Liberec", "Nový Bor",
          "Český Těšín", "Opava", "Ostrava", "Třinec", "Litovel", "Olomouc", "Pardubice", "Horní Bříza", "Kladno",
          "Kolín", "Mělník", "Nymburk", "Poděbrady", "Sedlčany", "Bílina", "Chomutov", "Děčín", "Jílové", "Most",
          "Teplice", "Ústí nad Labem", "Uherské Hradiště", "Brandýs nad Labem", "Bojkovice", "Dačice", "Frýdek-Místek",
          "Hradec Králové", "Kadaň", "Kalek", "Kroměříž", "Malé Březno", "Místo", "Plzeň", "Písek", "Přerov", "Příbram", "Rozdrojovice", "Říčany",
          "Slaná", "Slavkov u Brna", "Svijany", "Svitavy", "Tatobity", "Velké Březno", "Všehrdy", "Vysoká Pec", "Znojmo", "Žacléř"}) {
        size_t n = kn::findLibraries(town).size();
        if (n < 1 || n > 5) std::cerr << town << ": " << n << "\n";
        CHECK(n >= 1 && n <= 5);
    }
}

// One menu shows 10 found libraries; with more of them the app asks for a more exact name.
TEST(find_every_library_by_its_name) {
    for (const kn::KnownCatalog& c : kn::knownCatalogs()) {
        const std::vector<const kn::KnownCatalog*> list = kn::findLibraries(c.name);
        if (list.empty() || list.size() > 10) std::cerr << c.name << ": " << list.size() << "\n";
        CHECK(!list.empty() && list.size() <= 10);
    }
    CHECK_EQ(kn::findLibraries("Praha").size(), size_t(8));
}

TEST(portal_is_in_no_region) {
    CHECK_EQ(kn::catalogRegion(kn::PORTAL_URL), std::string());
    CHECK_EQ(kn::catalogName(kn::PORTAL_URL), std::string("Knihovny.cz"));
}
