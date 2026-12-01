#include "Freehand.hpp"

#include "../DrawTarget.hpp"

#include <algorithm>

using namespace Hyprutils::Math;

CFreehand::CFreehand(const SAnnotationStyle& style, const Vector2D& start) : m_style(style), m_points({start}) {
    ;
}

CBox CFreehand::moveTo(const Vector2D& pos, bool constrained) {
    m_points.emplace_back(pos);

    // the last segment, and the one before because they're joined
    return boundsFrom(m_points.size() - std::min<size_t>(m_points.size(), 3));
}

CBox CFreehand::bounds() const {
    return boundsFrom(0);
}

// a dot is fine
bool CFreehand::empty() const {
    return false;
}

CBox CFreehand::boundsFrom(size_t point) const {
    Vector2D min = m_points.back();
    Vector2D max = m_points.back();

    for (size_t i = point; i < m_points.size(); ++i) {
        min = {std::min(min.x, m_points[i].x), std::min(min.y, m_points[i].y)};
        max = max.getComponentMax(m_points[i]);
    }

    return CBox{min, max - min}.expand(m_style.width / 2);
}

void CFreehand::draw(const SDrawTarget& target) const {
    target.setStyle(m_style);

    // one that goes nowhere is a dot
    cairo_move_to(target.cairo, m_points.front().x, m_points.front().y);
    for (const auto& p : m_points) {
        cairo_line_to(target.cairo, p.x, p.y);
    }

    cairo_stroke(target.cairo);
}
