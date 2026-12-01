#include "annotation/DrawTarget.hpp"
#include "annotation/shapes/Freehand.hpp"
#include "helpers/Memory.hpp"
#include "output/Cairo.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>

#include <array>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

using CPixel = std::array<uint8_t, 4>;

static const SAnnotationStyle RED = {.color = {1.F, 0.F, 0.F, 1.F}, .width = 4};

class CShapesTest : public testing::Test {
  protected:
    CPixel pixelAt(size_t x, size_t y) {
        CPixel     result = {};
        const auto OFFSET = ((y * 100) + x) * result.size();
        std::copy_n(m_buffer.data.begin() + OFFSET, result.size(), result.begin());
        return result;
    }

    void draw(const IAnnotation& annotation, eChannels channels = CHANNELS_RGBA) {
        annotation.draw({.cairo = Output::cairoFor(m_buffer).get(), .region = {0, 0, 100, 100}, .channels = channels});
    }

    // from a start to an end
    template <typename T>
    static T drag(const SAnnotationStyle& style, const Vector2D& start, const Vector2D& end) {
        T result{style, start};
        result.moveTo(end);
        return result;
    }

    SPixelBuffer m_buffer = {.size = {100, 100}, .data = std::vector<uint8_t>(100 * 100 * 4)};
};

TEST_F(CShapesTest, freehand) {
    draw(drag<CFreehand>(RED, {20, 50}, {80, 50}));

    EXPECT_EQ(pixelAt(50, 48), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(50, 51), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(50, 47)[3], 0);
    EXPECT_EQ(pixelAt(50, 52)[3], 0);

    // round caps
    EXPECT_GT(pixelAt(18, 50)[3], 0);
    EXPECT_EQ(pixelAt(17, 50)[3], 0);
    EXPECT_LT(pixelAt(18, 48)[3], pixelAt(18, 50)[3]);
}

TEST_F(CShapesTest, dot) {
    draw(CFreehand{{.color = {0.F, 0.F, 1.F, 1.F}, .width = 10}, {50, 50}});

    EXPECT_EQ(pixelAt(50, 50), (CPixel{0, 0, 255, 255}));
    EXPECT_EQ(pixelAt(46, 50)[3], 255);
    EXPECT_EQ(pixelAt(44, 50)[3], 0);
}

TEST_F(CShapesTest, channels) {
    draw(CFreehand{RED, {50, 50}}, CHANNELS_BGRA);

    EXPECT_EQ(pixelAt(50, 50), (CPixel{0, 0, 255, 255}));
}
