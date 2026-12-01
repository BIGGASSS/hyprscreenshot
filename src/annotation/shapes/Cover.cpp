#include "Cover.hpp"

#include "../DrawTarget.hpp"

using namespace Hyprutils::Math;

CCover::CCover(const SAnnotationStyle& style, const Vector2D& start) : ITwoPointAnnotation(style, start) {
    ;
}

double CCover::overhang() const {
    return 0;
}

void CCover::draw(const SDrawTarget& target) const {
    const auto BOX = box();

    target.setColor(m_style.color);

    // what's below would shine through the edges
    cairo_set_antialias(target.cairo, CAIRO_ANTIALIAS_NONE);

    cairo_rectangle(target.cairo, BOX.x, BOX.y, BOX.w, BOX.h);
    cairo_fill(target.cairo);
}
