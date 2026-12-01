#pragma once

#include "../capture/Capturer.hpp"

#include <optional>
#include <vector>

#include <hyprutils/math/Box.hpp>
#include <hyprutils/math/Vector2D.hpp>

namespace Output {
    // how a box in the layout of all outputs becomes an image
    struct SGeometry {
        // the output with the biggest scale. Everything is relative to it, so that its pixels aren't resampled
        Hyprutils::Math::CBox     reference;
        Hyprutils::Math::Vector2D scale;

        // in pixels of the reference
        Hyprutils::Math::CBox pixels;

        // of the top left pixel, in the layout
        Hyprutils::Math::Vector2D origin() const;

        // from the layout to the image
        Hyprutils::Math::CBox toImage(const Hyprutils::Math::CBox& box) const;

        // the box with its pixels moved, on both ends. Whole pixels, so that moving them by one is one in the image
        Hyprutils::Math::CBox nudged(const Hyprutils::Math::Vector2D& start, const Hyprutils::Math::Vector2D& end) const;
    };

    Hyprutils::Math::Vector2D scaleOf(const SCapture& capture);

    // relative to an output with a scale
    Hyprutils::Math::CBox toPixels(const Hyprutils::Math::CBox& box, const Hyprutils::Math::CBox& output, const Hyprutils::Math::Vector2D& scale);

    // nullopt if it's on no output
    std::optional<SGeometry> geometryOf(const Hyprutils::Math::CBox& box, const std::vector<SCapture>& captures);
}
