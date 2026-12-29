#include "Cairo.hpp"

#include "../helpers/Memory.hpp"

#include <algorithm>

#include <hyprgraphics/image/PixelBuffer.hpp>
#include <hyprtoolkit/core/Screencopy.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr int         BYTES_PER_PIXEL = 4;

static Output::CCairo cairoForData(uint8_t* data, const Vector2D& size, int stride) {
    const auto SURFACE = cairo_image_surface_create_for_data(data, CAIRO_FORMAT_ARGB32, sc<int>(size.x), sc<int>(size.y), stride);
    const auto CAIRO   = cairo_create(SURFACE);

    // the context keeps it
    cairo_surface_destroy(SURFACE);

    return {CAIRO, &cairo_destroy};
}

Output::CCairo Output::cairoFor(SPixelBuffer& buffer) {
    return cairoForData(buffer.data.data(), buffer.size, sc<int>(buffer.size.x) * BYTES_PER_PIXEL);
}

Output::CCairo Output::cairoFor(Hyprgraphics::CPixelBuffer& buffer) {
    return cairoForData(buffer.data().data(), buffer.size(), sc<int>(buffer.stride()));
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
