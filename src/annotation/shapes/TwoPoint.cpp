#include "TwoPoint.hpp"

#include <algorithm>
#include <cmath>

using namespace Hyprutils::Math;

// anything smaller was a click
constexpr double MIN_LENGTH = 1;

ITwoPointAnnotation::ITwoPointAnnotation(const SAnnotationStyle& style, const Vector2D& start) : m_style(style), m_start(start), m_end(start) {
    ;
}

CBox ITwoPointAnnotation::moveTo(const Vector2D& pos, bool constrained) {
    const auto BEFORE = bounds();
    m_end             = constrained ? constrain(pos) : pos;
    const auto AFTER  = bounds();

    // what's not covered anymore, too
    const Vector2D MIN = {std::min(BEFORE.x, AFTER.x), std::min(BEFORE.y, AFTER.y)};

    return {MIN, BEFORE.extent().getComponentMax(AFTER.extent()) - MIN};
}

CBox ITwoPointAnnotation::bounds() const {
    return box().expand(overhang());
}

bool ITwoPointAnnotation::empty() const {
    return length() < MIN_LENGTH;
}

CBox ITwoPointAnnotation::box() const {
    return {std::min(m_start.x, m_end.x), std::min(m_start.y, m_end.y), std::abs(m_start.x - m_end.x), std::abs(m_start.y - m_end.y)};
}

double ITwoPointAnnotation::length() const {
    return m_start.distance(m_end);
}

Vector2D ITwoPointAnnotation::constrain(const Vector2D& pos) const {
    const auto   DELTA = pos - m_start;
    const double SIDE  = std::max(std::abs(DELTA.x), std::abs(DELTA.y));

    return m_start + Vector2D{std::copysign(SIDE, DELTA.x), std::copysign(SIDE, DELTA.y)};
}

double ITwoPointAnnotation::overhang() const {
    return m_style.width / 2;
}
