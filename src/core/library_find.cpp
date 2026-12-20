#include "library_find.h"

#include <cctype>
#include <cstring>
#include <sstream>

namespace kn {

namespace {

struct Letter {
    const char* from;
    char to;
};
const Letter LETTERS[] = {
    {"á", 'a'}, {"ä", 'a'}, {"č", 'c'}, {"ď", 'd'}, {"é", 'e'}, {"ě", 'e'}, {"í", 'i'}, {"ĺ", 'l'}, {"ľ", 'l'},
    {"ň", 'n'}, {"ó", 'o'}, {"ô", 'o'}, {"ö", 'o'}, {"ŕ", 'r'}, {"ř", 'r'}, {"š", 's'}, {"ť", 't'}, {"ú", 'u'},
    {"ů", 'u'}, {"ü", 'u'}, {"ý", 'y'}, {"ž", 'z'}, {"Á", 'a'}, {"Ä", 'a'}, {"Č", 'c'}, {"Ď", 'd'}, {"É", 'e'},
    {"Ě", 'e'}, {"Í", 'i'}, {"Ĺ", 'l'}, {"Ľ", 'l'}, {"Ň", 'n'}, {"Ó", 'o'}, {"Ô", 'o'}, {"Ö", 'o'}, {"Ŕ", 'r'},
    {"Ř", 'r'}, {"Š", 's'}, {"Ť", 't'}, {"Ú", 'u'}, {"Ů", 'u'}, {"Ü", 'u'}, {"Ý", 'y'}, {"Ž", 'z'}};

// The town where the name of the library has it inflected, shortened or not at all.
struct Town {
    const char* url;
    const char* town;
};
const Town TOWNS[] = {{"https://opac.mestskakniznica.sk", "Bratislava"},
                      {"https://nmnv.dawinci.sk", "Nové Mesto nad Váhom"},
                      {"https://zsk.tritius.sk", "Žilina"},
                      {"https://zsk.tritius.sk/library/cadca", "Čadca"},
                      {"https://vthk.dawinci.sk", "Vranov nad Topľou"},
                      {"https://katalog.cbvk.cz/arl-cbvk", "České Budějovice"},
                      {"https://ckrumlov.tritius.cz", "Český Krumlov"},
                      {"https://katalog.kjm.cz/arl-kjm", "Brno"},
                      {"https://ipac.kvkli.cz/arl-li", "Liberec"},
                      {"https://kpbo.tritius.cz", "Opava"},
                      {"https://tritius.kmo.cz", "Ostrava"},
                      {"https://kkpce.tritius.cz", "Pardubice"},
                      {"https://ipac.svkkl.cz/arl-kl", "Kladno"},
                      {"https://chomutovskaknihovna.tritius.cz", "Chomutov"}};

std::vector<std::string> splitWords(const std::string& folded) {
    std::istringstream in(folded);
    std::vector<std::string> list;
    for (std::string w; in >> w;) list.push_back(w);
    return list;
}

bool matches(const std::vector<std::string>& query, const std::vector<std::string>& own) {
    for (const std::string& q : query) {
        bool found = false;
        for (const std::string& w : own) found = found || w.compare(0, q.size(), q) == 0;
        if (!found) return false;
    }
    return true;
}

}  // namespace

std::string foldText(const std::string& s) {
    std::string out;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) {
            out += std::isalnum(c) ? static_cast<char>(std::tolower(c)) : ' ';
            ++i;
            continue;
        }
        const Letter* known = nullptr;
        for (const Letter& l : LETTERS)
            if (s.compare(i, std::strlen(l.from), l.from) == 0) known = &l;
        if (known) {
            out += known->to;
            i += std::strlen(known->from);
        } else {
            out += s[i++];  // another letter stays as it is
        }
    }
    return out;
}

std::vector<const KnownCatalog*> findLibraries(const std::string& query) {
    std::vector<const KnownCatalog*> found;
    const std::vector<std::string> wanted = splitWords(foldText(query));
    if (wanted.empty()) return found;
    for (const KnownCatalog& c : knownCatalogs()) {
        std::string text = c.name;
        for (const Town& t : TOWNS)
            if (std::strcmp(t.url, c.url) == 0) text += std::string(" ") + t.town;
        if (matches(wanted, splitWords(foldText(text)))) found.push_back(&c);
    }
    return found;
}

}  // namespace kn
