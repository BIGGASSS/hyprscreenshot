#pragma once

namespace Hyprtoolkit {
    struct SPixelBuffer;
}

namespace OCR {
    // small text needs more pixels than a screen without scaling has. The scale is pixels per logical pixel
    Hyprtoolkit::SPixelBuffer scaleUp(Hyprtoolkit::SPixelBuffer&& image, double scale);
}
