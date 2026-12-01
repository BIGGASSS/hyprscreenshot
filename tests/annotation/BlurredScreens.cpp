#include "annotation/BlurredScreens.hpp"
#include "annotation/shapes/Blur.hpp"
#include "capture/Capturer.hpp"
#include "output/Cairo.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

using CPixel = std::array<uint8_t, 4>;
using CColor = std::function<CPixel(size_t x, size_t y)>;

constexpr size_t  SIZE = 200;

static const CBox SCREEN = {0, 0, SIZE, SIZE};

// a lot more than the noise can be
constexpr int TOLERANCE = 25;

class CColorFrame : public IScreencopyFrame {
  public:
    // can't be read without a color
    CColorFrame(const Vector2D& size, CColor color) : m_size(size), m_color(color) {
        ;
    }

    virtual Vector2D size() {
        return m_size;
    }

    virtual std::expected<SDMABUF, eScreencopyError> exportDMABUF() {
        return std::unexpected(SCREENCOPY_ERROR_UNSUPPORTED);
    }

    virtual std::expected<SPixelBuffer, eScreencopyError> readPixels(const std::optional<CBox>& region) {
        if (!m_color)
            return std::unexpected(SCREENCOPY_ERROR_FAILED);

        SPixelBuffer result = {.size = m_size};
        for (size_t y = 0; y < m_size.y; ++y) {
            for (size_t x = 0; x < m_size.x; ++x) {
                result.data.append_range(m_color(x, y));
            }
        }

        return result;
    }

  private:
    Vector2D m_size;
    CColor   m_color;
};

static SCapture capture(const CBox& box, CColor color, double scale = 1) {
    return {.output = nullptr, .frame = makeShared<CColorFrame>(box.size() * scale, color), .box = box};
}

static CColor solid(const CPixel& color) {
    return [color](size_t, size_t) { return color; };
}

static SP<CBlurredScreens> blurred(std::vector<SCapture>&& captures) {
    auto screens = makeShared<CBlurredScreens>(makeShared<std::vector<SCapture>>(std::move(captures)));
    screens->prepare();
    return screens;
}

static SPixelBuffer emptyBuffer() {
    return {.size = {sc<double>(SIZE), sc<double>(SIZE)}, .data = std::vector<uint8_t>(SIZE * SIZE * 4)};
}

static void drawOnto(SPixelBuffer& buffer, const SP<CBlurredScreens>& screens, const CBox& box, const CBox& clip = SCREEN, eChannels channels = CHANNELS_RGBA) {
    const auto CAIRO = Output::cairoFor(buffer);
    cairo_rectangle(CAIRO.get(), clip.x, clip.y, clip.w, clip.h);
    cairo_clip(CAIRO.get());

    CBlur blur{screens, box.pos()};
    blur.moveTo(box.extent(), false);
    blur.draw({.cairo = CAIRO.get(), .region = clip, .channels = channels});
}

static SPixelBuffer draw(const SP<CBlurredScreens>& screens, const CBox& box, eChannels channels = CHANNELS_RGBA) {
    auto buffer = emptyBuffer();
    drawOnto(buffer, screens, box, SCREEN, channels);
    return buffer;
}

static CPixel pixelAt(const SPixelBuffer& buffer, size_t x, size_t y) {
    CPixel result = {};
    std::copy_n(buffer.data.begin() + (((y * SIZE) + x) * result.size()), result.size(), result.begin());
    return result;
}

static void expectNear(const SPixelBuffer& buffer, size_t x, size_t y, const CPixel& color) {
    const auto PIXEL = pixelAt(buffer, x, y);

    for (size_t c = 0; c < color.size(); ++c) {
        EXPECT_NEAR(PIXEL[c], color[c], TOLERANCE) << x << " " << y << ": " << c;
    }
}

TEST(BlurredScreens, onlyCoversTheBox) {
    // the edges of the screen don't get darker, and the alpha of an output means nothing
    const auto IMAGE = draw(blurred({capture(SCREEN, solid({200, 100, 50, 0}))}), {0, 0, 100, 100});

    for (const auto& [x, y] : std::vector<std::pair<size_t, size_t>>{{0, 0}, {50, 50}, {99, 0}, {99, 99}}) {
        expectNear(IMAGE, x, y, {200, 100, 50, 255});
    }

    EXPECT_EQ(pixelAt(IMAGE, 50, 50)[3], 255);
    EXPECT_EQ(pixelAt(IMAGE, 100, 50), CPixel{});
    EXPECT_EQ(pixelAt(IMAGE, 50, 100), CPixel{});
}

TEST(BlurredScreens, channels) {
    const auto SCREENS = blurred({capture(SCREEN, solid({200, 100, 50, 255}))});

    expectNear(draw(SCREENS, SCREEN, CHANNELS_RGBA), 100, 100, {200, 100, 50, 255});
    expectNear(draw(SCREENS, SCREEN, CHANNELS_BGRA), 100, 100, {50, 100, 200, 255});
}

TEST(BlurredScreens, detailsAreGone) {
    // as big as the strokes of some text
    const auto STRIPES = [](size_t x, size_t) { return x / 4 % 2 == 0 ? CPixel{0, 0, 0, 255} : CPixel{255, 255, 255, 255}; };
    const auto IMAGE   = draw(blurred({capture(SCREEN, STRIPES)}), SCREEN);

    for (size_t x = 0; x < SIZE; ++x) {
        expectNear(IMAGE, x, 100, {127, 127, 127, 255});
    }
}

TEST(BlurredScreens, bigThingsStayWhereTheyAre) {
    const auto HALVES = [](size_t x, size_t) { return x < SIZE ? CPixel{0, 0, 0, 255} : CPixel{255, 255, 255, 255}; };

    // a scale of 2
    const auto IMAGE = draw(blurred({capture(SCREEN, HALVES, 2)}), SCREEN);

    expectNear(IMAGE, 50, 100, {0, 0, 0, 255});
    expectNear(IMAGE, 100, 100, {127, 127, 127, 255});
    expectNear(IMAGE, 150, 100, {255, 255, 255, 255});
}

TEST(BlurredScreens, everyTimeIsDifferent) {
    const auto MAKE = [] { return draw(blurred({capture(SCREEN, solid({127, 127, 127, 255}))}), SCREEN); };

    EXPECT_NE(MAKE().data, MAKE().data);
}

TEST(BlurredScreens, partsAreTheSameAsTheWhole) {
    const auto SCREENS = blurred({capture(SCREEN, [](size_t x, size_t y) { return CPixel{sc<uint8_t>(x), sc<uint8_t>(y), 0, 255}; })});
    const CBox BOX     = {10, 10, 150, 150};
    const auto WHOLE   = draw(SCREENS, BOX);

    auto       parts = emptyBuffer();
    for (const auto& clip : std::vector<CBox>{{0, 0, 73, SIZE}, {73, 0, 127, 41}, {73, 41, 127, 159}}) {
        drawOnto(parts, SCREENS, BOX, clip);
    }

    for (size_t i = 0; i < WHOLE.data.size(); ++i) {
        ASSERT_NEAR(WHOLE.data[i], parts.data[i], 1) << i;
    }
}

TEST(BlurredScreens, spanning) {
    const auto IMAGE = draw(blurred({capture({0, 0, 100, SIZE}, solid({200, 0, 0, 255})), capture({100, 0, 100, SIZE}, solid({0, 0, 200, 255}))}), {50, 50, 100, 100});

    // without anything from the other one
    expectNear(IMAGE, 99, 100, {200, 0, 0, 255});
    expectNear(IMAGE, 100, 100, {0, 0, 200, 255});
}

TEST(BlurredScreens, neverShowsWhatIsBelow) {
    const CPixel BLACK = {0, 0, 0, 255};

    // can't be read
    EXPECT_EQ(pixelAt(draw(blurred({capture(SCREEN, nullptr)}), {0, 0, 100, 100}), 50, 50), BLACK);

    const auto UNPREPARED = makeShared<CBlurredScreens>(makeShared<std::vector<SCapture>>());
    EXPECT_EQ(pixelAt(draw(UNPREPARED, {0, 0, 100, 100}), 50, 50), BLACK);

    // only one of them can be
    const auto IMAGE = draw(blurred({capture({0, 0, 100, SIZE}, nullptr), capture({100, 0, 100, SIZE}, solid({0, 0, 200, 255}))}), {50, 50, 100, 100});
    EXPECT_EQ(pixelAt(IMAGE, 99, 100), BLACK);
    expectNear(IMAGE, 100, 100, {0, 0, 200, 255});
}

TEST(BlurredScreens, grainIsGrayAndAsFineAsThePixels) {
    const auto IMAGE   = draw(blurred({capture(SCREEN, solid({127, 127, 127, 255}))}), SCREEN);
    size_t     differs = 0;

    for (size_t y = 0; y < SIZE; ++y) {
        for (size_t x = 1; x < SIZE; ++x) {
            const auto PIXEL = pixelAt(IMAGE, x, y);

            EXPECT_EQ(PIXEL[0], PIXEL[1]);
            EXPECT_EQ(PIXEL[1], PIXEL[2]);

            if (PIXEL != pixelAt(IMAGE, x - 1, y))
                ++differs;
        }
    }

    EXPECT_GT(differs, SIZE * SIZE / 2);
}
