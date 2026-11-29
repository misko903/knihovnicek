#include "paths.h"
#include "test.h"

TEST(parent_dir) {
    CHECK_EQ(kn::parentDir("/mnt/ext1/Knihy/Nove"), std::string("/mnt/ext1/Knihy"));
    CHECK_EQ(kn::parentDir("/mnt/ext1/Knihy/"), std::string("/mnt/ext1"));
    CHECK_EQ(kn::parentDir("/mnt"), std::string("/"));
    CHECK_EQ(kn::parentDir("/"), std::string("/"));
}

TEST(join_path) {
    CHECK_EQ(kn::joinPath("/mnt/ext1", "Knihy"), std::string("/mnt/ext1/Knihy"));
    CHECK_EQ(kn::joinPath("/mnt/ext1/", "Knihy"), std::string("/mnt/ext1/Knihy"));
}

TEST(storage_root) {
    CHECK_EQ(kn::storageRoot("/mnt/ext1/Knihy/a"), std::string("/mnt/ext1"));
    CHECK_EQ(kn::storageRoot("/mnt/ext2"), std::string("/mnt/ext2"));
    CHECK_EQ(kn::storageRoot("/mnt/ext10/x"), std::string(""));
    CHECK_EQ(kn::storageRoot("/etc"), std::string(""));
}

TEST(valid_folder_name) {
    CHECK(kn::validFolderName("Knihy z knižnice"));
    CHECK(!kn::validFolderName(""));
    CHECK(!kn::validFolderName("   "));
    CHECK(!kn::validFolderName("a/b"));
    CHECK(!kn::validFolderName(".."));
    CHECK(!kn::validFolderName(".skryty"));
}

TEST(sort_dirs) {
    std::vector<std::string> d = {"zeta", "Alfa", ".hidden", "beta"};
    kn::sortVisibleDirs(d);
    CHECK_EQ(d.size(), size_t(3));
    CHECK_EQ(d[0], std::string("Alfa"));
    CHECK_EQ(d[1], std::string("beta"));
    CHECK_EQ(d[2], std::string("zeta"));
}
