#include "Geometry.hpp"

#include <algorithm>
#include <ranges>

#include <hyprtoolkit/core/Screencopy.hpp>

using namespace Hyprutils::Math;

Vector2D Output::SGeometry::origin() const {
    return reference.pos() + (pixels.pos() / scale);
}

CBox Output::SGeometry::toImage(const CBox& box) const {
    return toPixels(box, reference, scale).translate(-pixels.pos());
}

CBox Output::SGeometry::nudged(const Vector2D& start, const Vector2D& end) const {
    const auto START = reference.pos() + ((pixels.pos() + start) / scale);
    const auto END   = reference.pos() + ((pixels.extent() + end) / scale);

    return {START, END - START};
}

Vector2D Output::scaleOf(const SCapture& capture) {
    return capture.frame->size() / capture.box.size();
}

CBox Output::toPixels(const CBox& box, const CBox& output, const Vector2D& scale) {
    return box.copy().translate(-output.pos()).scale(scale).round();
}

std::optional<Output::SGeometry> Output::geometryOf(const CBox& box, const std::vector<SCapture>& captures) {
    auto       visible   = captures | std::views::filter([&box](const auto& c) { return !c.box.intersection(box).empty(); });
    const auto REFERENCE = std::ranges::max_element(visible, {}, [](const auto& c) { return scaleOf(c).x; });

    if (REFERENCE == visible.end())
        return std::nullopt;

    const auto SCALE = scaleOf(*REFERENCE);

    return SGeometry{
        .reference = REFERENCE->box,
        .scale     = SCALE,
        .pixels    = toPixels(box, REFERENCE->box, SCALE),
    };
}
