#include "Line.hpp"

#include "../DrawTarget.hpp"

#include <cmath>
#include <numbers>

using namespace Hyprutils::Math;

CLine::CLine(const SAnnotationStyle& style, const Vector2D& start) : ITwoPointAnnotation(style, start) {
    ;
}

Vector2D CLine::constrain(const Vector2D& pos) const {
    constexpr double STEP = std::numbers::pi / 4;

    const auto       DELTA     = pos - m_start;
    const double     ANGLE     = std::round(std::atan2(DELTA.y, DELTA.x) / STEP) * STEP;
    const Vector2D   DIRECTION = {std::cos(ANGLE), std::sin(ANGLE)};

    return m_start + (DIRECTION * ((DELTA.x * DIRECTION.x) + (DELTA.y * DIRECTION.y)));
}

void CLine::draw(const SDrawTarget& target) const {
    target.setStyle(m_style);

    cairo_move_to(target.cairo, m_start.x, m_start.y);
    cairo_line_to(target.cairo, m_end.x, m_end.y);
    cairo_stroke(target.cairo);
}
