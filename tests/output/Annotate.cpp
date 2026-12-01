#include "annotation/Annotations.hpp"
#include "annotation/shapes/Freehand.hpp"
#include "helpers/Memory.hpp"
#include "output/Annotate.hpp"
#include "output/Compose.hpp"

#include <gtest/gtest.h>

#include <array>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

using CPixel = std::array<uint8_t, 4>;

// opaque white, with a transparent right half
static Output::SComposition makeComposition(const Vector2D& origin, double scale) {
    Output::SComposition result = {.image = {.size = {100, 100}}, .origin = origin, .scale = scale};

    for (int i = 0; i < 100 * 100; ++i) {
        result.image.data.append_range(i % 100 < 50 ? CPixel{255, 255, 255, 255} : CPixel{0, 0, 0, 0});
    }

    return result;
}

static CPixel pixelAt(const Output::SComposition& composition, size_t x, size_t y) {
    CPixel     result = {};
    const auto OFFSET = ((y * 100) + x) * result.size();
    std::copy_n(composition.image.data.begin() + OFFSET, result.size(), result.begin());
    return result;
}

static void annotate(Output::SComposition& composition, double width, const Vector2D& start, const Vector2D& end) {
    CAnnotations annotations;
    annotations.begin(makeUnique<CFreehand>(SAnnotationStyle{.color = {1.F, 0.F, 0.F, 1.F}, .width = width}, start), start);
    annotations.move(end);
    annotations.end();

    Output::annotate(composition, annotations);
}

TEST(Annotate, annotationsArePlacedInTheLayout) {
    auto composition = makeComposition({1000, 500}, 2);
    annotate(composition, 4, {990, 510}, {1100, 510});

    EXPECT_EQ(pixelAt(composition, 0, 16), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(composition, 49, 23), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(composition, 0, 15), (CPixel{255, 255, 255, 255}));
    EXPECT_EQ(pixelAt(composition, 0, 24), (CPixel{255, 255, 255, 255}));
}

TEST(Annotate, gapsStayTransparent) {
    auto composition = makeComposition({0, 0}, 1);
    annotate(composition, 10, {0, 50}, {100, 50});

    EXPECT_EQ(pixelAt(composition, 49, 50), (CPixel{255, 0, 0, 255}));
    EXPECT_EQ(pixelAt(composition, 50, 50), (CPixel{0, 0, 0, 0}));
}
