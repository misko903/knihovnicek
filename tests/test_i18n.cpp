#include <cstring>

#include "i18n.h"
#include "test.h"

TEST(i18n_slovak) {
    kn::setLang("sk_SK");
    CHECK_EQ(std::string(kn::T("my_loans")), std::string("Moje výpožičky"));
}

TEST(i18n_czech) {
    kn::setLang("cs");
    CHECK_EQ(std::string(kn::T("my_loans")), std::string("Moje výpůjčky"));
}

TEST(i18n_fallback_english) {
    kn::setLang("de");
    CHECK_EQ(std::string(kn::T("my_loans")), std::string("My loans"));
    kn::setLang("");
    CHECK_EQ(std::string(kn::T("my_loans")), std::string("My loans"));
}

TEST(i18n_unknown_key) {
    kn::setLang("sk");
    CHECK_EQ(std::string(kn::T("no_such_key")), std::string("no_such_key"));
}

TEST(i18n_format) {
    kn::setLang("sk");
    CHECK_EQ(kn::Tf("probe_ok", 3), std::string("Prihlásenie do Palmknihy funguje. Výpožičky: 3"));
}

TEST(i18n_all_keys_in_all_languages) {
    for (const char* lang : {"sk", "cs", "en"}) {
        kn::setLang(lang);
        for (const char* const* k = kn::allKeys(); *k; ++k) {
            const char* v = kn::T(*k);
            if (v == nullptr || std::strlen(v) == 0) {
                std::cerr << "missing " << lang << ":" << *k << "\n";
                CHECK(false);
            }
        }
    }
}
