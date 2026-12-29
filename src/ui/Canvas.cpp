#include "Canvas.hpp"

#include <hyprtoolkit/element/Canvas.hpp>

using namespace Hyprtoolkit;

Output::CCairo UI::cairoForCanvas(Hyprgraphics::CPixelBuffer& buffer, const SCanvasDrawDetails& details) {
    auto        cairo  = Output::cairoFor(buffer);
    const auto& REGION = details.region;

    cairo_rectangle(cairo.get(), REGION.x, REGION.y, REGION.w, REGION.h);
    cairo_clip(cairo.get());

    cairo_scale(cairo.get(), details.scale, details.scale);

    return cairo;
}
