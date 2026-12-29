#pragma once

#include <memory>

#include <cairo/cairo.h>

namespace Hyprtoolkit {
    struct SPixelBuffer;
}

namespace Hyprgraphics {
    class CPixelBuffer;
}

namespace Output {
    using CCairo = std::unique_ptr<cairo_t, decltype(&cairo_destroy)>;

    // draws straight onto a premultiplied buffer, which has to outlive it.
    // Cairo thinks it's BGRA, so red and blue have to be swapped.
    CCairo cairoFor(Hyprtoolkit::SPixelBuffer& buffer);
    CCairo cairoFor(Hyprgraphics::CPixelBuffer& buffer);

    // pngs aren't premultiplied
    void unpremultiply(Hyprtoolkit::SPixelBuffer& buffer);
}
