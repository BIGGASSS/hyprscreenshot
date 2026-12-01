#include "output/Compose.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>

#include <array>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

using CPixel = std::array<uint8_t, 4>;

// every pixel is {x, y, id, alpha}
class CTestFrame : public IScreencopyFrame {
  public:
    CTestFrame(const Vector2D& size, uint8_t id, uint8_t alpha = 255) : m_size(size), m_id(id), m_alpha(alpha) {
        ;
    }

    virtual Vector2D size() {
        return m_size;
    }

    virtual std::expected<SDMABUF, eScreencopyError> exportDMABUF() {
        return std::unexpected(SCREENCOPY_ERROR_UNSUPPORTED);
    }

    virtual std::expected<SPixelBuffer, eScreencopyError> readPixels(const std::optional<CBox>& region) {
        const auto BOX = region->copy().round().intersection({{}, m_size});
        if (BOX.empty())
            return std::unexpected(SCREENCOPY_ERROR_FAILED);

        SPixelBuffer result = {.size = BOX.size()};
        for (int y = BOX.y; y < BOX.y + BOX.h; ++y) {
            for (int x = BOX.x; x < BOX.x + BOX.w; ++x) {
                result.data.append_range(CPixel{sc<uint8_t>(x), sc<uint8_t>(y), m_id, m_alpha});
            }
        }

        return result;
    }

  private:
    Vector2D m_size;
    uint8_t  m_id    = 0;
    uint8_t  m_alpha = 255;
};

static SCapture capture(const CBox& box, double scale, uint8_t id, uint8_t alpha = 255) {
    return {.output = nullptr, .frame = makeShared<CTestFrame>(box.size() * scale, id, alpha), .box = box};
}

static CPixel pixelAt(const SPixelBuffer& buffer, size_t x, size_t y) {
    CPixel     result = {};
    const auto OFFSET = ((y * sc<size_t>(buffer.size.x)) + x) * result.size();
    std::copy_n(buffer.data.begin() + OFFSET, result.size(), result.begin());
    return result;
}

TEST(Compose, nothing) {
    EXPECT_FALSE(Output::compose({200, 200, 10, 10}, {capture({0, 0, 100, 100}, 1, 1)}));
}

TEST(Compose, oneScreen) {
    const auto IMAGE = Output::compose({1010, 520, 30, 40}, {capture({1000, 500, 100, 100}, 1, 7)});

    ASSERT_TRUE(IMAGE);
    EXPECT_EQ(IMAGE->image.size, Vector2D(30, 40));
    EXPECT_EQ(pixelAt(IMAGE->image, 0, 0), (CPixel{10, 20, 7, 255}));
    EXPECT_EQ(pixelAt(IMAGE->image, 29, 39), (CPixel{39, 59, 7, 255}));
}

TEST(Compose, fractionalScaleIsNotResampled) {
    // the position is fractional in pixels, too
    const auto IMAGE = Output::compose({1011, 501, 30, 20}, {capture({1001, 501, 80, 80}, 1.25, 7)});

    ASSERT_TRUE(IMAGE);
    EXPECT_EQ(IMAGE->image.size, Vector2D(37, 25));

    for (size_t y = 0; y < 25; ++y) {
        for (size_t x = 0; x < 37; ++x) {
            ASSERT_EQ(pixelAt(IMAGE->image, x, y), (CPixel{sc<uint8_t>(x + 13), sc<uint8_t>(y), 7, 255}));
        }
    }
}

TEST(Compose, originAndScale) {
    const std::vector<SCapture> CAPTURES = {capture({0, 0, 100, 100}, 1, 1), capture({100, 0, 80, 80}, 1.25, 2)};

    const auto                  ONE = Output::compose({10, 20, 30, 40}, CAPTURES);
    ASSERT_TRUE(ONE);
    EXPECT_EQ(ONE->origin, Vector2D(10, 20));
    EXPECT_EQ(ONE->scale, 1);

    // the first pixel starts at 1 / 1.25
    const auto FRACTIONAL = Output::compose({101, 0, 30, 40}, CAPTURES);
    ASSERT_TRUE(FRACTIONAL);
    EXPECT_EQ(FRACTIONAL->origin, Vector2D(100.8, 0.0));
    EXPECT_EQ(FRACTIONAL->scale, 1.25);

    const auto SPANNING = Output::compose({80, 20, 40, 40}, CAPTURES);
    ASSERT_TRUE(SPANNING);
    EXPECT_EQ(SPANNING->origin, Vector2D(80, 20));
    EXPECT_EQ(SPANNING->scale, 1.25);
}

TEST(Compose, alphaIsIgnored) {
    const auto IMAGE = Output::compose({0, 0, 10, 10}, {capture({0, 0, 100, 100}, 1, 7, 0)});

    ASSERT_TRUE(IMAGE);
    EXPECT_EQ(pixelAt(IMAGE->image, 3, 4), (CPixel{3, 4, 7, 255}));
}

TEST(Compose, spanningUsesTheBiggestScale) {
    const auto IMAGE = Output::compose({90, 0, 20, 10}, {capture({0, 0, 100, 100}, 1, 1), capture({100, 0, 100, 100}, 2, 2)});

    ASSERT_TRUE(IMAGE);
    EXPECT_EQ(IMAGE->image.size, Vector2D(40, 20));

    // upscaled
    EXPECT_EQ(pixelAt(IMAGE->image, 0, 0), (CPixel{90, 0, 1, 255}));
    EXPECT_EQ(pixelAt(IMAGE->image, 19, 19), (CPixel{99, 9, 1, 255}));

    // untouched
    EXPECT_EQ(pixelAt(IMAGE->image, 20, 0), (CPixel{0, 0, 2, 255}));
    EXPECT_EQ(pixelAt(IMAGE->image, 39, 19), (CPixel{19, 19, 2, 255}));
}

TEST(Compose, gapsAreTransparent) {
    const auto IMAGE = Output::compose({90, 90, 20, 20}, {capture({0, 0, 100, 100}, 1, 1), capture({100, 50, 100, 100}, 1, 2)});

    ASSERT_TRUE(IMAGE);
    EXPECT_EQ(pixelAt(IMAGE->image, 9, 9), (CPixel{99, 99, 1, 255}));
    EXPECT_EQ(pixelAt(IMAGE->image, 10, 10), (CPixel{0, 50, 2, 255}));
    EXPECT_EQ(pixelAt(IMAGE->image, 9, 10), (CPixel{0, 0, 0, 0}));
}
