#include "Ellipse.hpp"

#include "../DrawTarget.hpp"

#include <numbers>

using namespace Hyprutils::Math;

// cairo can't scale to nothing
constexpr double MIN_RADIUS = 0.01;

CEllipse::CEllipse(const SAnnotationStyle& style, const Vector2D& start) : ITwoPointAnnotation(style, start) {
    ;
}

void CEllipse::draw(const SDrawTarget& target) const {
    const auto RADIUS = (box().size() / 2).getComponentMax({MIN_RADIUS, MIN_RADIUS});
    const auto CENTER = box().middle();

    target.setStyle(m_style);

    cairo_save(target.cairo);
    cairo_translate(target.cairo, CENTER.x, CENTER.y);
    cairo_scale(target.cairo, RADIUS.x, RADIUS.y);

    cairo_arc(target.cairo, 0, 0, 1, 0, std::numbers::pi * 2);
    cairo_close_path(target.cairo);

    // the width isn't scaled
    cairo_restore(target.cairo);
    cairo_stroke(target.cairo);
}
