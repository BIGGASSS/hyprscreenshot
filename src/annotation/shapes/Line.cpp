#include "Line.hpp"

#include "../DrawTarget.hpp"

using namespace Hyprutils::Math;

CLine::CLine(const SAnnotationStyle& style, const Vector2D& start) : ITwoPointAnnotation(style, start) {
    ;
}

void CLine::draw(const SDrawTarget& target) const {
    target.setStyle(m_style);

    cairo_move_to(target.cairo, m_start.x, m_start.y);
    cairo_line_to(target.cairo, m_end.x, m_end.y);
    cairo_stroke(target.cairo);
}
