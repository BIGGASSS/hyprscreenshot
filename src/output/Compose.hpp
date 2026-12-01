#pragma once

#include "../capture/Capturer.hpp"

#include <expected>
#include <string>
#include <vector>

#include <hyprutils/math/Box.hpp>

namespace Hyprtoolkit {
    struct SPixelBuffer;
}

namespace Output {
    // cut a box out of the captures. If they have different scales, the biggest one is used.
    // What's not on any output is transparent.
    std::expected<Hyprtoolkit::SPixelBuffer, std::string> compose(const Hyprutils::Math::CBox& box, const std::vector<SCapture>& captures);
}
