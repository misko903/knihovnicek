#include "palm_session.h"
#include "test.h"

TEST(palm_session_same_account_for_a_while) {
    kn::PalmSession s;
    CHECK_EQ(s.token("", "", 0), std::string(""));
    s.set("a@b", "p", "T", 1000);
    CHECK_EQ(s.token("a@b", "p", 1000), std::string("T"));
    CHECK_EQ(s.token("a@b", "p", 1000 + kn::PALM_SESSION_S), std::string("T"));
    CHECK_EQ(s.token("a@b", "p", 1001 + kn::PALM_SESSION_S), std::string(""));
    CHECK_EQ(s.token("a@b", "p", 999), std::string(""));  // the clock was set back
}

TEST(palm_session_other_account_or_cleared) {
    kn::PalmSession s;
    s.set("a@b", "p", "T", 1000);
    CHECK_EQ(s.token("a@b", "other", 1000), std::string(""));
    CHECK_EQ(s.token("c@d", "p", 1000), std::string(""));
    s.clear();
    CHECK_EQ(s.token("a@b", "p", 1000), std::string(""));
}
