#include "cJSON.h"
#include "palm.h"
#include "test.h"

static const char* RENTS = R"({"count":3,"results":[
 {"palm_id":101,"variant_palm_id":5,"title":"Kniha A","item_type":"ebook","end_time":"2026-12-01T10:00:00Z",
  "persons":[{"type":"author","author":{"firstname":"Jana","surname":"Nová"}},
             {"type":"translator","author":{"firstname":"Ivan","surname":"Prekladateľ"}},
             {"type":"author","author":{"firstname":"Peter","surname":"Starý"}},
             {"type":"author","author":{"firstname":"Jana","surname":"Nová"}}]},
 {"palm_id":102,"title":"Audio","item_type":"audiobook"},
 {"title":"Bez ID","item_type":"ebook"}
]})";

TEST(login_token) {
    std::string token, err;
    CHECK(kn::parseLogin(R"({"token":"abc123"})", token, err));
    CHECK_EQ(token, std::string("abc123"));
}

TEST(login_without_token) {
    std::string token, err;
    CHECK(!kn::parseLogin(R"({"detail":"bad"})", token, err));
    CHECK(!err.empty());
}

TEST(login_garbage) {
    std::string token, err;
    CHECK(!kn::parseLogin("<html>", token, err));
}

TEST(rents_skip_audio_and_no_id) {
    std::vector<kn::Rent> r;
    std::string err;
    CHECK(kn::parseRents(RENTS, r, err));
    CHECK_EQ(r.size(), size_t(1));
    CHECK_EQ(r[0].palmId, 101LL);
    CHECK_EQ(r[0].variantPalmId, 5LL);
    CHECK_EQ(r[0].title, std::string("Kniha A"));
    CHECK_EQ(r[0].endTime, std::string("2026-12-01T10:00:00Z"));
}

TEST(rents_authors_unique) {
    std::vector<kn::Rent> r;
    std::string err;
    kn::parseRents(RENTS, r, err);
    CHECK_EQ(r[0].authors, std::string("Jana Nová, Peter Starý"));
}

TEST(rents_variant_defaults_to_1) {
    std::vector<kn::Rent> r;
    std::string err;
    CHECK(kn::parseRents(R"({"results":[{"palm_id":7,"title":"X"}]})", r, err));
    CHECK_EQ(r.size(), size_t(1));
    CHECK_EQ(r[0].variantPalmId, 1LL);
    CHECK_EQ(r[0].endTime, std::string(""));
}

TEST(rents_string_ids) {
    std::vector<kn::Rent> r;
    std::string err;
    CHECK(kn::parseRents(R"({"results":[{"palm_id":"8","variant_palm_id":"2","title":"X"}]})", r, err));
    CHECK_EQ(r[0].palmId, 8LL);
    CHECK_EQ(r[0].variantPalmId, 2LL);
}

TEST(rents_garbage) {
    std::vector<kn::Rent> r;
    std::string err;
    CHECK(!kn::parseRents("nope", r, err));
}

TEST(fileinfo_cdn_url) {
    kn::FileInfo fi;
    std::string err;
    CHECK(kn::parseFileInfo(
        R"({"status":true,"file":"https://x/y?filename=Kniha&url=https%3A%2F%2Fcdn.palmknihy.cz%2Fa.epub"})", 9, fi, err));
    CHECK(fi.ready);
    CHECK_EQ(fi.url, std::string("https://cdn.palmknihy.cz/a.epub"));
    CHECK_EQ(fi.baseName, std::string("Kniha"));
}

TEST(fileinfo_foreign_url_ignored) {
    kn::FileInfo fi;
    std::string err;
    CHECK(kn::parseFileInfo(R"({"status":true,"file":"https://x/y?url=https%3A%2F%2Fevil.example%2Fa"})", 9, fi, err));
    CHECK_EQ(fi.url, std::string("https://x/y?url=https%3A%2F%2Fevil.example%2Fa"));
    CHECK_EQ(fi.baseName, std::string("book-9"));
}

TEST(fileinfo_cdn_case_insensitive) {
    kn::FileInfo fi;
    std::string err;
    kn::parseFileInfo(R"({"status":true,"file":"https://x/?url=HTTPS%3A%2F%2FCDN.palmknihy.cz%2Fa"})", 9, fi, err);
    CHECK_EQ(fi.url, std::string("HTTPS://CDN.palmknihy.cz/a"));
}

TEST(fileinfo_pending) {
    kn::FileInfo fi;
    std::string err;
    CHECK(kn::parseFileInfo(R"({"status":false})", 9, fi, err));
    CHECK(!fi.ready);
    CHECK(kn::parseFileInfo(R"({"status":true})", 9, fi, err));
    CHECK(!fi.ready);
}

TEST(login_body_escaped) {
    std::string body = kn::loginBody("a\"b@x.sk", "p\\w");
    cJSON* j = cJSON_Parse(body.c_str());
    CHECK(j != nullptr);
    if (j) {
        CHECK_EQ(std::string(cJSON_GetObjectItem(j, "email")->valuestring), std::string("a\"b@x.sk"));
        CHECK_EQ(std::string(cJSON_GetObjectItem(j, "password")->valuestring), std::string("p\\w"));
        cJSON_Delete(j);
    }
}

TEST(authors_one_person_many_spellings) {
    CHECK_EQ(kn::joinAuthors({"Arthur Conan Doyle", "Sir Artur Conan Doyle", "Sir Arthur Conan Doyle", "Sir Doyle",
                              "Artur Conan Doyle"}),
             std::string("Arthur Conan Doyle"));
    CHECK_EQ(kn::joinAuthors({"Agatha Christie", "Agatha Christie\xC2\xA0", "Agatha Christie Mallowanov\xC3\xA1"}),
             std::string("Agatha Christie"));
    CHECK_EQ(kn::joinAuthors({"Arthur Conan Doyle", "Sir Arthur Conan Doyle", "Gilbert Keith Chesterton",
                              "Edgar Wallace"}),
             std::string("Arthur Conan Doyle, Gilbert Keith Chesterton, Edgar Wallace"));
}

TEST(authors_same_surname_different_people) {
    CHECK_EQ(kn::joinAuthors({"Karel \xC4\x8C" "apek", "Josef \xC4\x8C" "apek"}),
             std::string("Karel \xC4\x8C" "apek, Josef \xC4\x8C" "apek"));
    CHECK_EQ(kn::joinAuthors({" Jana  Nov\xC3\xA1 ", "", "Jana Nov\xC3\xA1"}), std::string("Jana Nov\xC3\xA1"));
}

TEST(rents_format_and_size) {
    std::vector<kn::Rent> r;
    std::string err;
    CHECK(kn::parseRents(R"({"results":[
        {"palm_id":1,"files":[{"id":67863,"mime":"application/pdf","size":20294828}]},
        {"palm_id":2,"files":[{"mime":"application/pdf","size":5},{"mime":"application/epub+zip","size":6}]},
        {"palm_id":3,"files":[]}, {"palm_id":4,"files":null}, {"palm_id":5},
        {"palm_id":6,"files":[{"mime":"text/plain","size":7}]},
        {"palm_id":7,"files":[{"mime":"application/epub+zip","size":-1}]}]})", r, err));
    CHECK_EQ(r.size(), size_t(7));
    CHECK_EQ(r[0].formats, std::string("PDF"));
    CHECK_EQ(r[0].size, 20294828LL);
    CHECK_EQ(r[1].formats, std::string("EPUB, PDF"));
    CHECK_EQ(r[1].size, 0LL);  // which one comes is not known
    for (int i = 2; i < 6; ++i) {
        CHECK_EQ(r[i].formats, std::string(""));
        CHECK_EQ(r[i].size, 0LL);
    }
    CHECK_EQ(r[6].formats, std::string("EPUB"));
    CHECK_EQ(r[6].size, 0LL);
}
