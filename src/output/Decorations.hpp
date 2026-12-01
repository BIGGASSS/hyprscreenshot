#pragma once

#include <expected>
#include <optional>
#include <string>
#include <string_view>

namespace Hyprtoolkit {
    struct SPixelBuffer;
}

namespace Output {
    constexpr double DEFAULT_ROUNDING = 12;
    constexpr double DEFAULT_SHADOW   = 12;

    // sizes are in logical pixels
    struct SDecorations {
        std::optional<double> rounding;

        // how far it spreads (sigma)
        std::optional<double> shadow;
    };

    // e.g. "round,shadow=20"
    std::expected<SDecorations, std::string> parseDecorations(std::string_view str);

    // the image is premultiplied. A shadow makes it bigger.
    void decorate(Hyprtoolkit::SPixelBuffer& image, const SDecorations& decorations, double scale);
}
