#include "output/Cairo.hpp"
#include "output/Decorations.hpp"
#include "helpers/Memory.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>

#include <array>
#include <cmath>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;
using namespace Output;

using CPixel = std::array<uint8_t, 4>;

constexpr CPixel    COLOR = {10, 120, 250, 255};

static SPixelBuffer makeImage(const Vector2D& size) {
    SPixelBuffer result = {.size = size};
    for (int i = 0; i < size.x * size.y; ++i) {
        result.data.append_range(COLOR);
    }

    return result;
}

static CPixel pixelAt(const SPixelBuffer& buffer, size_t x, size_t y) {
    CPixel     result = {};
    const auto OFFSET = ((y * sc<size_t>(buffer.size.x)) + x) * result.size();
    std::copy_n(buffer.data.begin() + OFFSET, result.size(), result.begin());
    return result;
}

TEST(Decorations, parse) {
    const auto BOTH = parseDecorations("shadow,round");
    ASSERT_TRUE(BOTH);
    EXPECT_EQ(BOTH->rounding, 12);
    EXPECT_EQ(BOTH->shadow, 12);

    const auto SIZES = parseDecorations(" round=8.5 , shadow=20");
    ASSERT_TRUE(SIZES);
    EXPECT_EQ(SIZES->rounding, 8.5);
    EXPECT_EQ(SIZES->shadow, 20);

    const auto NONE = parseDecorations("");
    ASSERT_TRUE(NONE);
    EXPECT_FALSE(NONE->rounding);
    EXPECT_FALSE(NONE->shadow);

    const auto ONE = parseDecorations("round=0");
    ASSERT_TRUE(ONE);
    EXPECT_EQ(ONE->rounding, 0);
    EXPECT_FALSE(ONE->shadow);
}

TEST(Decorations, parseInvalid) {
    for (const auto& s : {"rounding", "round,", "round,,shadow", "round=", "round=a", "round=5px", "round=-1", "round=nan", "round=inf", "round=100000"}) {
        EXPECT_FALSE(parseDecorations(s)) << s;
    }
}

TEST(Decorations, nothing) {
    auto image = makeImage({20, 10});
    decorate(image, {}, 1);
    EXPECT_EQ(image.data, makeImage({20, 10}).data);

    decorate(image, {.rounding = 0, .shadow = 0}, 1);
    EXPECT_EQ(image.data, makeImage({20, 10}).data);
}

TEST(Decorations, rounding) {
    auto image = makeImage({60, 40});
    decorate(image, {.rounding = 5}, 2);

    EXPECT_EQ(image.size, Vector2D(60, 40));

    for (const auto& [x, y] : std::vector<std::pair<int, int>>{{0, 0}, {59, 0}, {0, 39}, {59, 39}}) {
        EXPECT_EQ(pixelAt(image, x, y), (CPixel{0, 0, 0, 0}));
    }

    // the radius is scaled
    EXPECT_LT(pixelAt(image, 5, 0)[3], 255);
    EXPECT_EQ(pixelAt(image, 10, 0), COLOR);
    EXPECT_EQ(pixelAt(image, 0, 10), COLOR);
    EXPECT_EQ(pixelAt(image, 4, 4), COLOR);
    EXPECT_EQ(pixelAt(image, 30, 20), COLOR);
}

TEST(Decorations, roundingIsLimitedByTheSize) {
    auto image = makeImage({20, 20});
    decorate(image, {.rounding = 100}, 1);

    EXPECT_EQ(pixelAt(image, 0, 0)[3], 0);
    EXPECT_EQ(pixelAt(image, 10, 10), COLOR);
    EXPECT_GT(pixelAt(image, 10, 0)[3], 200);
}

TEST(Decorations, shadowIsGaussian) {
    constexpr double SIGMA = 12;

    auto             image = makeImage({300, 200});
    decorate(image, {.shadow = SIGMA / 2}, 2);

    // 2 * sigma on every side, moved by the offset
    EXPECT_EQ(image.size, Vector2D(348, 248));
    EXPECT_EQ(pixelAt(image, 20, 20), COLOR);
    EXPECT_EQ(pixelAt(image, 319, 219), COLOR);
    EXPECT_NE(pixelAt(image, 19, 20), COLOR);
    EXPECT_NE(pixelAt(image, 320, 219), COLOR);

    // along the middle of the left edge, the shadow's own edge is at 24
    for (int x = 0; x < 20; ++x) {
        const double EXPECTED = 255 * 0.8 * 0.5 * std::erfc((24 - (x + 0.5)) / (SIGMA * std::sqrt(2)));
        const auto   PIXEL    = pixelAt(image, x, 120);

        EXPECT_NEAR(PIXEL[3], EXPECTED, 3) << x;
        EXPECT_EQ(PIXEL[0] + PIXEL[1] + PIXEL[2], 0);
    }

    // further down than up
    EXPECT_GT(pixelAt(image, 170, 220)[3], pixelAt(image, 170, 19)[3]);
}

TEST(Decorations, shadowFollowsRoundedCorners) {
    auto square  = makeImage({100, 100});
    auto rounded = makeImage({100, 100});
    decorate(square, {.shadow = 6}, 1);
    decorate(rounded, {.rounding = 30, .shadow = 6}, 1);

    EXPECT_EQ(square.size, rounded.size);
    EXPECT_LT(pixelAt(rounded, 8, 8)[3], pixelAt(square, 8, 8)[3]);
    EXPECT_EQ(pixelAt(rounded, 60, 60), COLOR);
}

TEST(Cairo, unpremultiply) {
    SPixelBuffer image = {.size = {4, 1}, .data = {10, 20, 30, 255, 0, 0, 0, 0, 50, 100, 0, 100, 128, 64, 0, 128}};
    unpremultiply(image);

    EXPECT_EQ(image.data, (std::vector<uint8_t>{10, 20, 30, 255, 0, 0, 0, 0, 128, 255, 0, 100, 255, 128, 0, 128}));
}
