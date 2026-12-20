#include "qr.h"
#include "test.h"

// Read correctly by an independent decoder (zxing-cpp) on 2026-12-20, like codes of every length up to the limit.
TEST(qr_of_an_address) {
    const std::string expected =
        "#######..###..#######"
        "#.....#..####.#.....#"
        "#.###.#.#.....#.###.#"
        "#.###.#.####..#.###.#"
        "#.###.#.##.##.#.###.#"
        "#.....#.#.#.#.#.....#"
        "#######.#.#.#.#######"
        "........##.##........"
        "#.#####...#.#.#####.."
        ".##..#.###..#########"
        ".#....#..#.#.###..##."
        "#.##...##....#..###.."
        "#..##.#..###..#.##..#"
        "........#...#..####.#"
        "#######..#..##.#..##."
        "#.....#.#.##...####.."
        "#.###.#.###...####.##"
        "#.###.#.#....##.#.#.."
        "#.###.#.#.###.##..#.."
        "#.....#...##.#..###.."
        "#######.###.####.#.#.";
    kn::QrCode q;
    CHECK(kn::makeQr("https://a.sk", q));
    CHECK_EQ(q.size, 21);
    std::string got;
    for (bool b : q.dark) got += b ? '#' : '.';
    CHECK_EQ(got, expected);
}

TEST(qr_grows_with_the_text) {
    kn::QrCode q;
    CHECK(kn::makeQr(std::string(14, 'a'), q));
    CHECK_EQ(q.size, 21);
    CHECK(kn::makeQr(std::string(15, 'a'), q));
    CHECK_EQ(q.size, 25);
    CHECK(kn::makeQr(std::string(kn::QR_MAX_BYTES, 'a'), q));
    CHECK_EQ(q.size, 57);
}

TEST(qr_refuses_empty_and_too_long) {
    kn::QrCode q;
    CHECK(!kn::makeQr("", q));
    CHECK(!kn::makeQr(std::string(kn::QR_MAX_BYTES + 1, 'a'), q));
    CHECK_EQ(q.size, 0);
}
