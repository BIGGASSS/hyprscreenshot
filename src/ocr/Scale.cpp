#include "Scale.hpp"

#include "../helpers/Memory.hpp"
#include "../output/Cairo.hpp"

#include <utility>

#include <hyprtoolkit/core/Screencopy.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

// more takes a lot longer, and doesn't help
constexpr double MIN_SCALE = 1.5;

constexpr size_t BYTES_PER_PIXEL = 4;

SPixelBuffer     OCR::scaleUp(SPixelBuffer&& image, double scale) {
    if (scale >= MIN_SCALE)
        return std::move(image);

    const auto   SIZE = (image.size * MIN_SCALE / scale).round();

    SPixelBuffer result = {
        .size = SIZE,
        .data = std::vector<uint8_t>(sc<size_t>(SIZE.x) * sc<size_t>(SIZE.y) * BYTES_PER_PIXEL),
    };

    const auto FROM = Output::cairoFor(image);
    const auto TO   = Output::cairoFor(result);

    cairo_scale(TO.get(), SIZE.x / image.size.x, SIZE.y / image.size.y);
    cairo_set_operator(TO.get(), CAIRO_OPERATOR_SOURCE);
    cairo_set_source_surface(TO.get(), cairo_get_target(FROM.get()), 0, 0);

    const auto PATTERN = cairo_get_source(TO.get());
    cairo_pattern_set_filter(PATTERN, CAIRO_FILTER_BILINEAR);
    cairo_pattern_set_extend(PATTERN, CAIRO_EXTEND_PAD);

    cairo_paint(TO.get());

    return result;
}
