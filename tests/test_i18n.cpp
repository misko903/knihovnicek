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

TEST(i18n_catalog_keys) {
    const char* const keys[] = {"search", "search_title", "searching", "no_results", "search_edit", "borrow_again", "no_ebooks_page", "results",
                                "next_page", "prev_page", "borrow", "borrowing", "borrowed_mark", "loan_waiting", "loan_ready", "loan_feedback", "let_know", "loan_works_text",
                                "for_later", "later_add", "later_remove", "later_full", "later_error", "later_logout",
                                "books_one", "books_few", "books_many", "desc_offline",
                                "borrow_not_yet", "borrow_unknown", "cat_url", "cat_find", "cat_find_title", "cat_find_none", "cat_find_many", "cat_slovak", "cat_czech", "cat_portal", "cat_custom", "cat_custom_info", "cat_address",
                                "cat_checking", "cat_unknown_system", "cat_not_checked", "cat_save_anyway",
                                "cat_pass", "no_cat_url", "bad_cat_url", "no_cat_login", "bad_cat_login",
                                "err_bot_check", "err_captcha", "err_country", "cat_web_only", "borrow_on_web", "cat_card", "cat_card_pass", "no_card_login", "bad_card_login", "borrow_ask", "borrow_notice",
                                "borrow_no_notice", "borrow_answer", "err_notice", "err_catalog", "err_no_catalog", "err_borrow"};
    for (const char* lang : {"en", "cs", "sk"}) {
        kn::setLang(lang);
        for (const char* k : keys) {
            if (std::string(kn::T(k)) == k) {
                std::cerr << "missing " << lang << ":" << k << "\n";
                CHECK(false);
            }
        }
    }
    for (const char* lang : {"en", "cs", "sk"}) {
        kn::setLang(lang);
        for (const char* k : {"cat_web_only", "borrow_on_web"})
            CHECK(kn::Tf(k, "https://tritius.kmo.cz").find("\nhttps://tritius.kmo.cz\n") != std::string::npos);
    }
    kn::setLang("sk");
    CHECK_EQ(kn::Tf("results", 6), std::string("V\xC3\xBDsledkov: 6"));
}

TEST(i18n_email_names_both_uses) {
    kn::setLang("sk");
    CHECK_EQ(std::string(kn::T("email")), std::string("E-mail (Palmknihy a mestsk\xC3\xA1 kni\xC5\xBEnica)"));
    CHECK_EQ(std::string(kn::T("cat_url")), std::string("Mestsk\xC3\xA1 kni\xC5\xBEnica \xE2\x80\x93 katal\xC3\xB3g"));
    CHECK_EQ(std::string(kn::T("cat_pass")),
             std::string("Heslo do kni\xC5\xBEnice (v\xC3\xA4\xC4\x8D\xC5\xA1inou rodn\xC3\xA9 \xC4\x8D\xC3\xADslo)"));
    kn::setLang("cs");
    CHECK_EQ(std::string(kn::T("email")), std::string("E-mail (Palmknihy a m\xC4\x9Bstsk\xC3\xA1 knihovna)"));
    kn::setLang("en");
    CHECK_EQ(std::string(kn::T("email")), std::string("E-mail (Palmknihy and city library)"));
}

TEST(i18n_about_reader) {
    kn::setLang("sk");
    CHECK_EQ(kn::Tf("about_device", "PB632"), std::string("Čítačka: PB632"));
    CHECK_EQ(kn::Tf("about_firmware", "U632.6.11.2001"), std::string("Firmvér U632.6.11.2001"));
    kn::setLang("cs");
    CHECK_EQ(kn::Tf("about_device", "PB632"), std::string("Čtečka: PB632"));
    kn::setLang("en");
    CHECK_EQ(kn::Tf("about_device", "PB632"), std::string("Reader: PB632"));
}
