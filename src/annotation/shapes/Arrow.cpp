#include "Arrow.hpp"

#include "../DrawTarget.hpp"

#include <algorithm>

using namespace Hyprutils::Math;

// times the width
constexpr double HEAD_SIZE = 5;

CArrow::CArrow(const SAnnotationStyle& style, const Vector2D& start) : CLine(style, start) {
    ;
}

double CArrow::headSize() const {
    return std::min(m_style.width * HEAD_SIZE, length());
}

double CArrow::overhang() const {
    return std::max(m_style.width, headSize()) / 2;
}

void CArrow::draw(const SDrawTarget& target) const {
    if (empty())
        return;

    const double HEAD      = headSize();
    const auto   DIRECTION = (m_end - m_start) / length();
    const auto   BASE      = m_end - (DIRECTION * HEAD);
    const auto   SIDE      = Vector2D{-DIRECTION.y, DIRECTION.x} * (HEAD / 2);

    // ends within the head, otherwise it would stick out of the tip
    const auto SHAFT_END = m_end - (DIRECTION * (HEAD / 2));

    target.setStyle(m_style);

    // thinner if the head is cut short, it wouldn't fit into it
    cairo_set_line_width(target.cairo, std::min(m_style.width, HEAD / 4));

    cairo_move_to(target.cairo, m_start.x, m_start.y);
    cairo_line_to(target.cairo, SHAFT_END.x, SHAFT_END.y);
    cairo_stroke(target.cairo);

    cairo_move_to(target.cairo, m_end.x, m_end.y);
    cairo_line_to(target.cairo, BASE.x + SIDE.x, BASE.y + SIDE.y);
    cairo_line_to(target.cairo, BASE.x - SIDE.x, BASE.y - SIDE.y);
    cairo_close_path(target.cairo);
    cairo_fill(target.cairo);
}
