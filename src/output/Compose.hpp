#pragma once

#include "../capture/Capturer.hpp"

#include <expected>
#include <string>
#include <vector>

#include <hyprtoolkit/core/Screencopy.hpp>
#include <hyprutils/math/Box.hpp>
#include <hyprutils/math/Vector2D.hpp>

namespace Output {
    struct SComposition {
        // premultiplied
        Hyprtoolkit::SPixelBuffer image;

        // of the top left pixel, in the layout of all outputs
        Hyprutils::Math::Vector2D origin;

        // pixels per logical pixel
        double scale = 1;
    };

    // cut a box out of the captures. If they have different scales, the biggest one is used.
    // What's not on any output is transparent.
    std::expected<SComposition, std::string> compose(const Hyprutils::Math::CBox& box, const std::vector<SCapture>& captures);
}
