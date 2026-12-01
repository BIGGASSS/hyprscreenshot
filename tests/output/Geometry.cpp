#include "output/Geometry.hpp"
#include "helpers/Memory.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

class CSizedFrame : public IScreencopyFrame {
  public:
    CSizedFrame(const Vector2D& size) : m_size(size) {
        ;
    }

    virtual Vector2D size() {
        return m_size;
    }

    virtual std::expected<SDMABUF, eScreencopyError> exportDMABUF() {
        return std::unexpected(SCREENCOPY_ERROR_UNSUPPORTED);
    }

    virtual std::expected<SPixelBuffer, eScreencopyError> readPixels(const std::optional<CBox>& region) {
        return std::unexpected(SCREENCOPY_ERROR_UNSUPPORTED);
    }

  private:
    Vector2D m_size;
};

static SCapture capture(const CBox& box, double scale) {
    return {.output = nullptr, .frame = makeShared<CSizedFrame>(box.size() * scale), .box = box};
}

static const std::vector<SCapture> CAPTURES = {capture({0, 0, 100, 100}, 1), capture({100, 0, 80, 80}, 1.25)};

TEST(Geometry, onNoOutput) {
    EXPECT_FALSE(Output::geometryOf({500, 500, 10, 10}, CAPTURES));
    EXPECT_FALSE(Output::geometryOf({0, 0, 10, 10}, {}));
}

TEST(Geometry, biggestScaleIsTheReference) {
    const auto ONE = Output::geometryOf({10, 20, 30, 40}, CAPTURES);
    ASSERT_TRUE(ONE);
    EXPECT_EQ(ONE->pixels.size(), Vector2D(30, 40));
    EXPECT_EQ(ONE->scale, Vector2D(1, 1));
    EXPECT_EQ(ONE->origin(), Vector2D(10, 20));

    const auto BOTH = Output::geometryOf({60, 0, 80, 80}, CAPTURES);
    ASSERT_TRUE(BOTH);
    EXPECT_EQ(BOTH->reference, CAPTURES[1].box);
    EXPECT_EQ(BOTH->pixels.size(), Vector2D(100, 100));
    EXPECT_EQ(BOTH->origin(), Vector2D(60, 0));
    EXPECT_EQ(BOTH->toImage({100, 0, 40, 80}), CBox(50, 0, 50, 100));
}

TEST(Geometry, nudgingIsExactlyOnePixel) {
    const std::vector<SCapture> SCREENS = {capture({0, 100, 2048, 1152}, 1.25), capture({2048, 0, 2560, 1440}, 1.5)};

    for (const auto& start : std::vector<CBox>{{101, 201, 33, 45}, {2101, 201, 33, 45}, {2100.33, 200.5, 1, 1}, {2000, 300, 101, 99}}) {
        auto       box    = start;
        const auto BEFORE = Output::geometryOf(box, SCREENS)->pixels;

        for (int i = 1; i <= 20; ++i) {
            box = Output::geometryOf(box, SCREENS)->nudged({1, -1}, {1, -1});
            EXPECT_EQ(Output::geometryOf(box, SCREENS)->pixels, BEFORE.copy().translate({i, -i})) << i;
        }

        for (int i = 1; i <= 20; ++i) {
            box = Output::geometryOf(box, SCREENS)->nudged({0, 0}, {1, 0});
            EXPECT_EQ(Output::geometryOf(box, SCREENS)->pixels.size(), BEFORE.size() + Vector2D(i, 0)) << i;
        }
    }
}
