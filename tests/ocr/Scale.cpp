#include "ocr/Scale.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

// one row
static const std::vector<uint8_t> PIXELS = {10, 20, 30, 255, 10, 20, 30, 255};

TEST(Scale, small) {
    const auto SCALED = OCR::scaleUp({.size = {2, 1}, .data = PIXELS}, 1);

    EXPECT_EQ(SCALED.size, Vector2D(3, 2));
    ASSERT_EQ(SCALED.data.size(), 3 * 2 * 4);

    for (size_t i = 0; i < SCALED.data.size(); ++i) {
        EXPECT_EQ(SCALED.data[i], PIXELS[i % 4]) << i;
    }
}

TEST(Scale, bigEnough) {
    for (const auto& scale : {1.5, 2.0}) {
        const auto SCALED = OCR::scaleUp({.size = {2, 1}, .data = PIXELS}, scale);

        EXPECT_EQ(SCALED.size, Vector2D(2, 1));
        EXPECT_EQ(SCALED.data, PIXELS);
    }
}
