#include "Rectangle.hpp"

#include "../DrawTarget.hpp"

using namespace Hyprutils::Math;

CRectangle::CRectangle(const SAnnotationStyle& style, const Vector2D& start) : ITwoPointAnnotation(style, start) {
    ;
}

void CRectangle::draw(const SDrawTarget& target) const {
    const auto BOX = box();

    target.setStyle(m_style);

    cairo_rectangle(target.cairo, BOX.x, BOX.y, BOX.w, BOX.h);
    cairo_stroke(target.cairo);
}
