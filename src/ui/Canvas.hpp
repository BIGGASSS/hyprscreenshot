#pragma once

#include "../output/Cairo.hpp"

namespace Hyprtoolkit {
    struct SCanvasDrawDetails;
}

namespace UI {
    // for drawing a region of a canvas in logical coordinates, clipped to it
    Output::CCairo cairoForCanvas(Hyprgraphics::CPixelBuffer& buffer, const Hyprtoolkit::SCanvasDrawDetails& details);
}
