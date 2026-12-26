#include "settings.h"
#include "test.h"

TEST(settings_defaults) {
    kn::Settings s;
    CHECK(s.parse(""));
    CHECK_EQ(s.dir, std::string("/mnt/ext1/Knihovnicek"));
    CHECK(s.email.empty());
    CHECK(!s.hasLogin());
}

TEST(settings_roundtrip) {
    kn::Settings s;
    s.email = "a@b.sk";
    s.password = "p=ss word #1\\";
    s.dir = "/mnt/ext2/Knihy";
    kn::Settings t;
    CHECK(t.parse(s.serialize()));
    CHECK_EQ(t.email, s.email);
    CHECK_EQ(t.password, s.password);
    CHECK_EQ(t.dir, s.dir);
    CHECK(t.hasLogin());
}

TEST(settings_newline_in_value) {
    kn::Settings s;
    s.password = "a\nb\r";
    kn::Settings t;
    t.parse(s.serialize());
    CHECK_EQ(t.password, std::string("a\nb\r"));
}

TEST(settings_ignores_junk_and_empty_dir) {
    kn::Settings t;
    t.parse("# comment\nnonsense\nemail=x@y.cz\r\ndir=\n");
    CHECK_EQ(t.email, std::string("x@y.cz"));
    CHECK_EQ(t.dir, std::string("/mnt/ext1/Knihovnicek"));
}

TEST(settings_start_actions) {
    kn::Settings s;
    CHECK(!s.autoDownload);  // nothing is downloaded at start unless asked for
    CHECK(!s.autoClean);     // files are never deleted unless asked for
    s.autoDownload = true;
    s.autoClean = true;
    kn::Settings t;
    t.parse(s.serialize());
    CHECK(t.autoDownload);
    CHECK(t.autoClean);
}

TEST(settings_loans_updated) {
    kn::Settings s;
    CHECK(s.parse("email=a@b.sk\n"));  // a file from an older version
    CHECK_EQ(s.loansUpdated, 0LL);
    s.loansUpdated = 1796119200LL;
    kn::Settings t;
    t.parse(s.serialize());
    CHECK_EQ(t.loansUpdated, 1796119200LL);
}

TEST(settings_catalog_roundtrip) {
    kn::Settings old;
    CHECK(old.parse("email=a@b.sk\npassword=x\n"));  // a file from v0.1.2
    CHECK(old.catUrl.empty());
    CHECK_EQ(old.catLogin(), std::string("a@b.sk"));
    CHECK(!old.hasCatLogin());
    old.catUrl = "https://katalog.tsk.sk/library/vkmr";
    old.catPassword = "p=1\n";
    kn::Settings t;
    t.parse(old.serialize());
    CHECK_EQ(t.catUrl, old.catUrl);
    CHECK_EQ(t.catLogin(), std::string("a@b.sk"));
    CHECK_EQ(t.catPassword, std::string("p=1\n"));
    CHECK(t.hasCatLogin());
    CHECK_EQ(t.email, std::string("a@b.sk"));
}

TEST(settings_catalog_login_is_the_email) {
    kn::Settings s;
    s.parse("email=a@b.sk\ncat_user=12345\ncat_pass=x\n");  // cat_user from a test build is ignored
    CHECK_EQ(s.catLogin(), std::string("a@b.sk"));
    CHECK(s.serialize().find("cat_user") == std::string::npos);
    s.email.clear();
    CHECK(!s.hasCatLogin());
}

TEST(settings_dawinci_login_is_the_card) {
    kn::Settings s;
    s.email = "a@b.sk";
    s.catPassword = "x";
    s.setCatalog("https://kpoh.dawinci.sk");
    CHECK(!s.hasCatLogin());  // the e-mail and the password of the former library are not sent there
    s.catCard = "123=4";
    CHECK(!s.hasCatLogin());  // not even with a card number
    s.catPassword = "y";
    kn::Settings t;
    t.parse(s.serialize());
    CHECK_EQ(t.catLogin(), std::string("123=4"));
    CHECK(t.hasCatLogin());
    t.setCatalog("https://kpoh.dawinci.sk");
    CHECK(t.hasCatLogin());
    t.setCatalog("https://ttkjf.dawinci.sk");
    CHECK(!t.hasCatLogin());
    t.setCatalog("https://most.tritius.cz");
    CHECK_EQ(t.catLogin(), std::string("a@b.sk"));
}

TEST(settings_typed_dawinci_catalog) {
    kn::Settings s;
    s.email = "a@b.sk";
    s.setCatalog("https://katalog.example.sk", true);
    s.catCard = "123";
    kn::Settings t;
    t.parse(s.serialize());
    CHECK(t.dawinci());
    CHECK(kn::isDawinci(t.catalog()));
    CHECK_EQ(t.catLogin(), std::string("123"));
    t.setCatalog("https://katalog.example.sk");  // found to be Tritius later
    CHECK(!t.dawinci());
    CHECK_EQ(t.catLogin(), std::string("a@b.sk"));
    CHECK(!kn::Settings().dawinci());
    t.setCatalog("https://kpoh.dawinci.sk");  // known by its address
    CHECK(t.dawinci());
}

TEST(settings_cat_limit_roundtrip) {
    kn::Settings s;
    CHECK_EQ(s.catLimit, -1);
    s.catLimit = 10;
    s.catLimitUrl = "https://katalog.tsk.sk/library/vkmr";
    kn::Settings t;
    t.parse(s.serialize());
    CHECK_EQ(t.catLimit, 10);
    CHECK_EQ(t.catLimitUrl, s.catLimitUrl);
}

TEST(settings_search_history) {
    kn::Settings s;
    for (int i = 1; i <= 9; ++i) s.rememberSearch("q" + std::to_string(i));
    CHECK_EQ(s.searchHistory.size(), kn::SEARCH_HISTORY_SIZE);
    CHECK_EQ(s.searchHistory.front(), std::string("q9"));
    CHECK_EQ(s.searchHistory.back(), std::string("q2"));
    s.rememberSearch("  Q5 ");  // moves up, no duplicate
    CHECK_EQ(s.searchHistory.size(), kn::SEARCH_HISTORY_SIZE);
    CHECK_EQ(s.searchHistory[0], std::string("Q5"));
    CHECK_EQ(s.searchHistory[1], std::string("q9"));
    s.rememberSearch("   ");
    CHECK_EQ(s.searchHistory[0], std::string("Q5"));
}

TEST(settings_search_history_saved) {
    kn::Settings s, t;
    t.parse(s.serialize());
    CHECK(t.searchHistory.empty());
    s.rememberSearch("Karel \xC4\x8C" "apek");
    s.rememberSearch("a\\b=c");
    t.parse(s.serialize());
    CHECK(t.searchHistory == s.searchHistory);
}

// What a new list says about the chosen library applies at once, and stays when the library leaves the list.
TEST(settings_follow_the_list_of_libraries) {
    const std::vector<kn::KnownCatalog> before = kn::knownCatalogs();
    kn::KnownCatalog a, b;
    a.name = "A";
    a.url = "https://a.example.sk";
    b.name = "B";
    b.url = "https://b.example.sk";
    kn::setKnownCatalogs({a, b});
    kn::Settings s;
    CHECK(!s.syncCatalog());  // nothing is chosen
    s.setCatalog(a.url);
    s.catCard = "123";
    CHECK(!s.syncCatalog());
    CHECK(!s.dawinci() && !s.catWebOnly);

    a.dawinci = a.webOnly = true;
    kn::setKnownCatalogs({a, b});
    CHECK(s.syncCatalog());
    CHECK(s.dawinci() && s.catWebOnly);
    CHECK_EQ(s.catCard, std::string("123"));
    CHECK(!s.syncCatalog());

    kn::setKnownCatalogs({b});  // the app must not start to search or log in there
    CHECK(!s.syncCatalog());
    kn::Settings t;
    t.parse(s.serialize());
    CHECK_EQ(t.catUrl, a.url);
    CHECK(t.dawinci() && t.catWebOnly);
    t.setCatalog(b.url);
    CHECK(!t.dawinci() && !t.catWebOnly);
    kn::setKnownCatalogs(before);
    t.setCatalog("https://katalog.knihmil.cz");
    CHECK(t.catWebOnly);
}

TEST(settings_libraries_checked) {
    kn::Settings s, t;
    CHECK_EQ(s.librariesChecked, 0LL);
    s.librariesChecked = 1796119200LL;
    t.parse(s.serialize());
    CHECK_EQ(t.librariesChecked, 1796119200LL);
}

TEST(settings_every_library_has_its_own_login) {
    const std::string tsk = "https://katalog.tsk.sk/library/vkmr", po = "https://kpoh.dawinci.sk", most = "https://most.tritius.cz";
    kn::Settings s;
    s.email = "a@b.sk";
    s.setCatalog(tsk);
    s.catPassword = "p\\1\n\t=x";
    s.setCatalog(po);
    CHECK_EQ(s.catPassword, std::string(""));  // never sent to another library
    s.catCard = "123";
    s.catPassword = "p2";
    kn::Settings t;
    t.parse(s.serialize());
    CHECK_EQ(t.savedLibraries.size(), size_t(1));
    t.setCatalog(tsk);
    CHECK_EQ(t.catPassword, std::string("p\\1\n\t=x"));
    CHECK_EQ(t.catCard, std::string(""));
    CHECK_EQ(t.savedLibraries.size(), size_t(1));  // the other one now
    CHECK_EQ(t.savedLibraries[0].url, po);
    t.setCatalog(most);  // chosen by mistake, no password
    t.setCatalog(po);
    CHECK_EQ(t.catCard, std::string("123"));
    CHECK_EQ(t.catPassword, std::string("p2"));
    CHECK_EQ(t.savedLibraries.size(), size_t(1));

    t.forgetLibrary(t.savedLibraries[0]);
    CHECK(t.savedLibraries.empty());
    CHECK_EQ(t.catUrl, po);
    t.forgetLibrary(t.chosen());
    CHECK(t.catUrl.empty() && t.catCard.empty() && t.catPassword.empty() && !t.dawinci());
}

TEST(settings_saved_libraries_limit_and_logout) {
    kn::Settings s;
    for (int i = 0; i < 12; ++i) {
        s.setCatalog("https://k" + std::to_string(i) + ".example.sk");
        s.catPassword = "p";
    }
    CHECK_EQ(s.savedLibraries.size(), kn::SAVED_LIBRARIES_SIZE);
    CHECK_EQ(s.savedLibraries[0].url, std::string("https://k10.example.sk"));
    s.email = "a@b.sk";
    s.password = "x";
    s.forgetLogins();
    const std::string text = s.serialize();
    CHECK(text.find("saved_library") == std::string::npos);
    CHECK(!s.hasLogin() && s.catPassword.empty());
    CHECK_EQ(s.catUrl, std::string("https://k11.example.sk"));
}

TEST(settings_feedback_asked_once_for_each_library) {
    kn::Settings s;
    CHECK(!s.askFeedback(""));
    CHECK(s.askFeedback("https://a.dawinci.sk"));
    CHECK(!s.askFeedback("https://a.dawinci.sk"));
    CHECK(s.askFeedback("https://b.dawinci.sk"));
    kn::Settings t;
    t.parse(s.serialize());
    CHECK(t.feedbackAsked == s.feedbackAsked);
    CHECK(!t.askFeedback("https://a.dawinci.sk"));
    for (int i = 0; i < 30; ++i) t.askFeedback("https://k" + std::to_string(i) + ".dawinci.sk");
    CHECK_EQ(t.feedbackAsked.size(), kn::FEEDBACK_ASKED_SIZE);
    t.forgetLogins();
    CHECK(t.serialize().find("feedback_asked") == std::string::npos);
}

TEST(settings_two_accounts_in_one_library) {
    const std::string url = "https://katalog.tsk.sk/library/vkmr";
    kn::Settings s;
    s.setPalmLogin("a@b.sk", "pa");
    s.setCatalog(url);
    s.catPassword = "la";
    kn::SavedLibrary b{url, "", "lb", false, {"b@b.sk", "p\\b\n"}};
    CHECK(!s.hasAccount(b));
    s.choose(b);
    CHECK(s.hasAccount(b));
    kn::Settings t;
    t.parse(s.serialize());
    CHECK_EQ(t.catUrl, url);
    CHECK_EQ(t.catLogin(), std::string("b@b.sk"));
    CHECK_EQ(t.catPassword, std::string("lb"));
    CHECK_EQ(t.password, std::string("p\\b\n"));
    CHECK_EQ(t.savedLibraries.size(), size_t(1));
    CHECK_EQ(t.palmLogins().size(), size_t(2));
    CHECK_EQ(t.palmLogin("A@b.sk").password, std::string("pa"));
    CHECK_EQ(t.palmLogin("gone@b.sk").email, std::string("b@b.sk"));  // the one in use

    t.choose(t.savedLibraries[0]);
    CHECK_EQ(t.catLogin(), std::string("a@b.sk"));
    CHECK_EQ(t.catPassword, std::string("la"));
    CHECK_EQ(t.password, std::string("pa"));
    CHECK_EQ(t.savedLibraries.size(), size_t(1));

    t.setCatalog("https://most.tritius.cz");  // the same reader elsewhere
    CHECK_EQ(t.email, std::string("a@b.sk"));
    CHECK_EQ(t.savedLibraries.size(), size_t(2));
    t.setCatalog(url);  // the last used account there
    CHECK_EQ(t.catPassword, std::string("la"));

    t.forgetLibrary(t.chosen());
    CHECK_EQ(t.catUrl, url);  // the other account there
    CHECK_EQ(t.email, std::string("b@b.sk"));
    CHECK_EQ(t.catPassword, std::string("lb"));
    CHECK(t.savedLibraries.empty());
    t.forgetLibrary(t.chosen());
    CHECK(t.catUrl.empty() && t.catPassword.empty());
}

TEST(settings_two_cards_with_one_palmknihy_account) {
    const std::string url = "https://kpoh.dawinci.sk";
    kn::Settings s;
    s.setPalmLogin("a@b.sk", "pa");
    s.setCatalog(url);
    s.catCard = "1";
    s.catPassword = "l1";
    s.choose({url, "2", "l2", true, {"a@b.sk", "pa"}});
    CHECK_EQ(s.catLogin(), std::string("2"));
    CHECK_EQ(s.palmLogins().size(), size_t(1));
    s.setPalmLogin("new@b.sk", "pn");  // both share it
    s.choose(s.savedLibraries[0]);
    CHECK_EQ(s.catLogin(), std::string("1"));
    CHECK_EQ(s.email, std::string("new@b.sk"));
    CHECK_EQ(s.password, std::string("pn"));
}

TEST(settings_saved_library_from_an_older_version) {
    kn::Settings s;  // four fields, one Palmknihy account for all
    s.parse("saved_library=https://a.example.sk\\n\\nx\\n0\nemail=a@b.sk\npassword=pa\n");
    CHECK_EQ(s.savedLibraries.size(), size_t(1));
    CHECK_EQ(s.savedLibraries[0].password, std::string("x"));
    CHECK_EQ(s.savedLibraries[0].palm.email, std::string("a@b.sk"));
    CHECK_EQ(s.savedLibraries[0].palm.password, std::string("pa"));
}
