#include "annotation/DrawTarget.hpp"
#include "annotation/shapes/Arrow.hpp"
#include "annotation/shapes/Cover.hpp"
#include "annotation/shapes/Ellipse.hpp"
#include "annotation/shapes/Freehand.hpp"
#include "annotation/shapes/Line.hpp"
#include "annotation/shapes/Rectangle.hpp"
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
        result.moveTo(end, false);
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

TEST_F(CShapesTest, line) {
    draw(drag<CLine>(RED, {80, 50}, {20, 50}));

    EXPECT_EQ(pixelAt(50, 48), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(50, 47)[3], 0);
}

TEST_F(CShapesTest, movingChangesWhatIsNotCoveredAnymore) {
    CLine line{RED, {50, 50}};

    EXPECT_EQ(line.moveTo({80, 60}, false), CBox(48, 48, 34, 14));
    EXPECT_EQ(line.moveTo({40, 30}, false), CBox(38, 28, 44, 34));
    EXPECT_EQ(line.bounds(), CBox(38, 28, 14, 24));
}

TEST_F(CShapesTest, rectangle) {
    // whichever way it was dragged
    draw(drag<CRectangle>(RED, {80, 70}, {20, 30}));

    for (const auto& [x, y] : std::vector<std::pair<size_t, size_t>>{{20, 50}, {79, 50}, {50, 30}, {50, 69}, {19, 31}, {80, 68}}) {
        EXPECT_EQ(pixelAt(x, y), (CPixel{255, 0, 0, 255})) << x << " " << y;
    }

    EXPECT_EQ(pixelAt(50, 50)[3], 0);
    EXPECT_EQ(pixelAt(17, 50)[3], 0);
    EXPECT_EQ(pixelAt(82, 50)[3], 0);
}

TEST_F(CShapesTest, ellipse) {
    draw(drag<CEllipse>(RED, {80, 70}, {20, 30}));

    for (const auto& [x, y] : std::vector<std::pair<size_t, size_t>>{{20, 50}, {79, 50}, {50, 30}, {50, 69}}) {
        EXPECT_EQ(pixelAt(x, y), (CPixel{255, 0, 0, 255})) << x << " " << y;
    }

    EXPECT_EQ(pixelAt(50, 50)[3], 0);
    EXPECT_EQ(pixelAt(22, 32)[3], 0);
}

TEST_F(CShapesTest, flatEllipseIsALine) {
    draw(drag<CEllipse>(RED, {20, 50}, {80, 50}));

    EXPECT_EQ(pixelAt(50, 50), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(50, 46)[3], 0);
}

TEST_F(CShapesTest, arrow) {
    draw(drag<CArrow>(RED, {10, 50}, {80, 50}));

    // the shaft
    EXPECT_EQ(pixelAt(30, 50), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(30, 45)[3], 0);

    // the head gets narrower
    EXPECT_EQ(pixelAt(61, 42)[3], 255);
    EXPECT_EQ(pixelAt(61, 57)[3], 255);
    EXPECT_EQ(pixelAt(75, 42)[3], 0);

    // and ends at the tip
    EXPECT_GT(pixelAt(79, 50)[3], 0);
    EXPECT_EQ(pixelAt(81, 50)[3], 0);
}

TEST_F(CShapesTest, arrowsStayWithinTheirBounds) {
    for (const auto& end : std::vector<Vector2D>{{50, 50}, {51, 50}, {45, 58}, {80, 70}, {50, 15}, {30, 80}}) {
        const auto ARROW  = drag<CArrow>(RED, {50, 50}, end);
        const auto BOUNDS = ARROW.bounds().expand(1);

        std::ranges::fill(m_buffer.data, 0);
        draw(ARROW);

        for (size_t y = 0; y < 100; ++y) {
            for (size_t x = 0; x < 100; ++x) {
                const Vector2D POS = {x + 0.5, y + 0.5};
                EXPECT_TRUE(pixelAt(x, y)[3] == 0 || BOUNDS.containsPoint(POS)) << end.x << " " << end.y << ": " << x << " " << y;
            }
        }
    }
}

TEST_F(CShapesTest, cover) {
    draw(drag<CCover>(RED, {80.4, 70.6}, {20.4, 30.6}));

    // no half transparent edges
    for (size_t y = 0; y < 100; ++y) {
        for (size_t x = 0; x < 100; ++x) {
            const bool COVERED = x >= 20 && x < 80 && y >= 31 && y < 71;
            EXPECT_EQ(pixelAt(x, y), (COVERED ? CPixel{255, 0, 0, 255} : CPixel{})) << x << " " << y;
        }
    }
}

TEST_F(CShapesTest, transparentFreehandDoesNotAddUp) {
    CFreehand freehand{{.color = {1.F, 0.F, 0.F, 0.4F}, .width = 20}, {20, 50}};
    freehand.moveTo({80, 50}, false);
    freehand.moveTo({20, 50}, false);
    freehand.moveTo({80, 50}, false);
    draw(freehand);

    EXPECT_NEAR(pixelAt(50, 50)[3], 102, 1);
}

TEST_F(CShapesTest, constrainedRectanglesAreSquares) {
    CCover cover{RED, {50, 50}};

    cover.moveTo({80, 60}, true);
    EXPECT_EQ(cover.bounds(), CBox(50, 50, 30, 30));

    cover.moveTo({40, 30}, true);
    EXPECT_EQ(cover.bounds(), CBox(30, 30, 20, 20));

    // not anymore
    cover.moveTo({40, 30}, false);
    EXPECT_EQ(cover.bounds(), CBox(40, 30, 10, 20));
}

TEST_F(CShapesTest, constrainedLinesAreStraight) {
    const auto END_OF = [](const Vector2D& pos) {
        CLine line{RED, {0, 0}};
        line.moveTo(pos, true);
        return line.bounds().extent() - Vector2D{RED.width, RED.width} / 2;
    };

    const auto EXPECT_END = [&](const Vector2D& pos, const Vector2D& end) {
        EXPECT_NEAR(END_OF(pos).x, end.x, 0.001);
        EXPECT_NEAR(END_OF(pos).y, end.y, 0.001);
    };

    EXPECT_END({50, 10}, {50, 0});
    EXPECT_END({10, 50}, {0, 50});
    EXPECT_END({50, 40}, {45, 45});
}
