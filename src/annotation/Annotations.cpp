#include "Annotations.hpp"

#include <algorithm>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

// a mouse can report a lot more than anyone can see
constexpr double MIN_DISTANCE = 0.5;

CBox             SStroke::bounds(size_t fromPoint) const {
    Vector2D min = points.back();
    Vector2D max = points.back();

    for (size_t i = fromPoint; i < points.size(); ++i) {
        min = {std::min(min.x, points[i].x), std::min(min.y, points[i].y)};
        max = max.getComponentMax(points[i]);
    }

    return CBox{min, max - min}.expand(width / 2);
}

void CAnnotations::begin(const CHyprColor& color, double width, const Vector2D& pos) {
    const auto& STROKE = m_strokes.emplace_back(SStroke{.color = color, .width = width, .points = {pos}});
    m_drawing          = true;

    m_events.changed.emit(STROKE.bounds());
}

void CAnnotations::move(const Vector2D& pos) {
    if (!m_drawing)
        return;

    auto& stroke = m_strokes.back();
    if (stroke.points.back().distance(pos) < MIN_DISTANCE)
        return;

    stroke.points.emplace_back(pos);

    // the last segment, and the one before because they're joined
    m_events.changed.emit(stroke.bounds(stroke.points.size() - std::min<size_t>(stroke.points.size(), 3)));
}

void CAnnotations::end() {
    if (!m_drawing)
        return;

    m_drawing = false;
    m_undone.clear();
}

bool CAnnotations::cancel() {
    if (!m_drawing)
        return false;

    const auto BOUNDS = m_strokes.back().bounds();
    m_strokes.pop_back();
    m_drawing = false;

    m_events.changed.emit(BOUNDS);
    return true;
}

void CAnnotations::undo() {
    if (m_strokes.empty() || m_drawing)
        return;

    const auto& STROKE = m_undone.emplace_back(std::move(m_strokes.back()));
    m_strokes.pop_back();

    m_events.changed.emit(STROKE.bounds());
}

void CAnnotations::redo() {
    if (m_undone.empty() || m_drawing)
        return;

    const auto& STROKE = m_strokes.emplace_back(std::move(m_undone.back()));
    m_undone.pop_back();

    m_events.changed.emit(STROKE.bounds());
}

bool CAnnotations::drawing() const {
    return m_drawing;
}

const std::vector<SStroke>& CAnnotations::strokes() const {
    return m_strokes;
}
