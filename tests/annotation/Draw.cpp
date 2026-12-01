#include "annotation/Annotations.hpp"
#include "annotation/Draw.hpp"
#include "helpers/Memory.hpp"
#include "output/Cairo.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>

#include <array>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

using CPixel = std::array<uint8_t, 4>;

static const CBox EVERYTHING = {0, 0, 100, 100};

class CDrawTest : public testing::Test {
  protected:
    CPixel pixelAt(size_t x, size_t y) {
        CPixel     result = {};
        const auto OFFSET = ((y * 100) + x) * result.size();
        std::copy_n(m_buffer.data.begin() + OFFSET, result.size(), result.begin());
        return result;
    }

    void draw(const SStroke& stroke, const CBox& region = EVERYTHING, Annotation::eChannels channels = Annotation::CHANNELS_RGBA) {
        Annotation::draw(Output::cairoFor(m_buffer).get(), {stroke}, region, channels);
    }

    SPixelBuffer m_buffer = {.size = {100, 100}, .data = std::vector<uint8_t>(100 * 100 * 4)};
};

TEST_F(CDrawTest, line) {
    draw({.color = {1.F, 0.F, 0.F, 1.F}, .width = 4, .points = {{20, 50}, {80, 50}}});

    EXPECT_EQ(pixelAt(50, 48), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(50, 51), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(50, 47)[3], 0);
    EXPECT_EQ(pixelAt(50, 52)[3], 0);

    // round caps
    EXPECT_GT(pixelAt(18, 50)[3], 0);
    EXPECT_EQ(pixelAt(17, 50)[3], 0);
    EXPECT_LT(pixelAt(18, 48)[3], pixelAt(18, 50)[3]);
}

TEST_F(CDrawTest, dot) {
    draw({.color = {0.F, 0.F, 1.F, 1.F}, .width = 10, .points = {{50, 50}}});

    EXPECT_EQ(pixelAt(50, 50), (CPixel{0, 0, 255, 255}));
    EXPECT_EQ(pixelAt(46, 50)[3], 255);
    EXPECT_EQ(pixelAt(44, 50)[3], 0);
}

TEST_F(CDrawTest, channels) {
    draw({.color = {1.F, 0.F, 0.F, 1.F}, .width = 10, .points = {{50, 50}}}, EVERYTHING, Annotation::CHANNELS_BGRA);

    EXPECT_EQ(pixelAt(50, 50), (CPixel{0, 0, 255, 255}));
}

TEST_F(CDrawTest, outsideOfTheRegionIsSkipped) {
    draw({.color = {1.F, 0.F, 0.F, 1.F}, .width = 4, .points = {{20, 50}, {80, 50}}}, {0, 0, 100, 40});
    EXPECT_EQ(pixelAt(50, 50)[3], 0);

    draw({.color = {1.F, 0.F, 0.F, 1.F}, .width = 4, .points = {{20, 50}, {80, 50}}}, {0, 0, 100, 49});
    EXPECT_EQ(pixelAt(50, 50)[3], 255);
}
