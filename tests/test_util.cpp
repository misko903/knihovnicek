#include "test.h"
#include "util.h"

static long long T(const char* s) {
    long long t = -1;
    return kn::parseTime(s, t) ? t : -1;
}

TEST(parseTime_utc) { CHECK_EQ(T("2026-12-01T10:00:00Z"), 1796119200LL); }
TEST(parseTime_offset) { CHECK_EQ(T("2026-12-01T11:00:00+01:00"), 1796119200LL); }
TEST(parseTime_negative_offset) { CHECK_EQ(T("2026-12-01T05:00:00-05:00"), 1796119200LL); }
TEST(parseTime_fraction) { CHECK_EQ(T("2026-12-01T10:00:00.123456Z"), 1796119200LL); }
TEST(parseTime_fraction_offset) { CHECK_EQ(T("2026-12-01T12:00:00.5+02:00"), 1796119200LL); }
TEST(parseTime_no_zone_is_utc) { CHECK_EQ(T("2026-12-01T10:00:00"), 1796119200LL); }
TEST(parseTime_date_only) { CHECK_EQ(T("2026-01-31"), 1769817600LL); }
TEST(parseTime_compact) { CHECK_EQ(T("20260131"), 1769817600LL); }
TEST(parseTime_plugin_value) { CHECK_EQ(T("2026-01-31T14:00:00+02:00"), 1769860800LL); }
TEST(parseTime_empty) { CHECK_EQ(T(""), -1LL); }
TEST(parseTime_junk) { CHECK_EQ(T("nonsense"), -1LL); }

TEST(safeName_fallback) { CHECK_EQ(kn::safeName("", "book-7"), std::string("book-7")); }
TEST(safeName_only_spaces) { CHECK_EQ(kn::safeName("   ", "book-7"), std::string("book-7")); }
TEST(safeName_bad_chars) { CHECK_EQ(kn::safeName("a/b:c?", "x"), std::string("a_b_c_")); }
TEST(safeName_more_bad_chars) { CHECK_EQ(kn::safeName("a\\b*c\"d<e>f|g", "x"), std::string("a_b_c_d_e_f_g")); }
TEST(safeName_control) { CHECK_EQ(kn::safeName("a\tb", "x"), std::string("a_b")); }
TEST(safeName_leading_dots) { CHECK_EQ(kn::safeName("..hidden", "x"), std::string("hidden")); }
TEST(safeName_only_dots) { CHECK_EQ(kn::safeName("...", "x"), std::string("x")); }
TEST(safeName_keeps_diacritics) { CHECK_EQ(kn::safeName(" Žltý kôň ", "x"), std::string("Žltý kôň")); }

TEST(urlDecode_basic) { CHECK_EQ(kn::urlDecode("a%20b+c%C4%8D"), std::string("a b cč")); }
TEST(urlDecode_bad_escape) { CHECK_EQ(kn::urlDecode("100%zz%"), std::string("100%zz%")); }
TEST(parseQuery_values) {
    auto q = kn::parseQuery("a=1&filename=Kniha%20x&url=https%3A%2F%2Fcdn.palmknihy.cz%2Fx");
    CHECK_EQ(q["url"], std::string("https://cdn.palmknihy.cz/x"));
    CHECK_EQ(q["filename"], std::string("Kniha x"));
    CHECK_EQ(q["a"], std::string("1"));
}
TEST(parseQuery_first_wins) { CHECK_EQ(kn::parseQuery("a=1&a=2")["a"], std::string("1")); }
TEST(parseQuery_no_value) { CHECK(kn::parseQuery("flag&b=2").count("flag") == 1); }

TEST(extension_epub) { CHECK_EQ(kn::extensionFor("application/epub+zip", ""), std::string(".epub")); }
TEST(extension_pdf) { CHECK_EQ(kn::extensionFor("application/pdf", ""), std::string(".pdf")); }
TEST(extension_disposition) {
    CHECK_EQ(kn::extensionFor("application/octet-stream", "attachment; filename=\"a.MOBI\""), std::string(".mobi"));
}
TEST(extension_disposition_unquoted) {
    CHECK_EQ(kn::extensionFor("", "attachment; filename=kniha.v2.pdf"), std::string(".pdf"));
}
TEST(extension_default) { CHECK_EQ(kn::extensionFor("", ""), std::string(".epub")); }

TEST(formatDate) { CHECK_EQ(kn::formatDate(1796119200LL), std::string("01.12.2026")); }
