#include "Cairo.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>

#include <hyprtoolkit/core/Screencopy.hpp>

using namespace Hyprtoolkit;

constexpr int  BYTES_PER_PIXEL = 4;

Output::CCairo Output::cairoFor(SPixelBuffer& buffer) {
    const int  WIDTH   = buffer.size.x;
    const auto SURFACE = cairo_image_surface_create_for_data(buffer.data.data(), CAIRO_FORMAT_ARGB32, WIDTH, sc<int>(buffer.size.y), WIDTH * BYTES_PER_PIXEL);
    const auto CAIRO   = cairo_create(SURFACE);

    // the context keeps it
    cairo_surface_destroy(SURFACE);

    return {CAIRO, &cairo_destroy};
}

void Output::unpremultiply(SPixelBuffer& buffer) {
    for (size_t i = 0; i < buffer.data.size(); i += BYTES_PER_PIXEL) {
        const uint32_t ALPHA = buffer.data[i + 3];
        if (ALPHA == 0 || ALPHA == 255)
            continue;

        for (size_t c = i; c < i + 3; ++c) {
            buffer.data[c] = std::min(((buffer.data[c] * 255) + (ALPHA / 2)) / ALPHA, 255U);
        }
    }
}
