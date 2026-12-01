#include "Selection.hpp"

#include <algorithm>
#include <cmath>

using namespace Hyprutils::Math;

constexpr double DRAG_THRESHOLD = 5;
constexpr double MIN_SIZE       = 1;

static CBox      boundsOf(const std::vector<CBox>& boxes) {
    if (boxes.empty())
        return {};

    Vector2D min = boxes.front().pos();
    Vector2D max = boxes.front().extent();

    for (const auto& b : boxes) {
        min = {std::min(min.x, b.x), std::min(min.y, b.y)};
        max = max.getComponentMax(b.extent());
    }

    return {min, max - min};
}

void CSelection::setScreens(std::vector<CBox>&& screens) {
    m_screens = std::move(screens);
    m_bounds  = boundsOf(m_screens);
    m_drag    = {};
    m_box.reset();

    m_events.changed.emit();
}

const std::vector<CBox>& CSelection::screens() const {
    return m_screens;
}

const std::optional<CBox>& CSelection::box() const {
    return m_box;
}

bool CSelection::dragging() const {
    return m_drag.mode != DRAG_NONE && m_drag.mode != DRAG_PENDING;
}

void CSelection::press(const Vector2D& pos) {
    m_drag = {.mode = DRAG_PENDING, .start = pos, .anchor = pos};
}

void CSelection::move(const Vector2D& pos) {
    if (m_drag.mode == DRAG_PENDING && m_drag.start.distance(pos) >= DRAG_THRESHOLD)
        m_drag.mode = DRAG_RESIZE;

    if (!dragging())
        return;

    resizeTo(pos);

    m_events.changed.emit();
}

void CSelection::release() {
    if (m_drag.mode == DRAG_NONE)
        return;

    if (m_drag.mode == DRAG_PENDING)
        selectScreenAt(m_drag.start);

    m_drag = {};

    m_events.changed.emit();
}

// dragging past the anchor flips the box
static void resizeAxis(double& pos, double& size, double anchor, double to, double min, double max) {
    to   = std::clamp(to, min, max);
    size = std::max(std::abs(to - anchor), MIN_SIZE);
    pos  = std::min({anchor, to, max - size});
}

void CSelection::resizeTo(const Vector2D& pos) {
    const auto MAX = m_bounds.extent();
    CBox       box = m_box.value_or({});

    resizeAxis(box.x, box.w, m_drag.anchor.x, pos.x, m_bounds.x, MAX.x);
    resizeAxis(box.y, box.h, m_drag.anchor.y, pos.y, m_bounds.y, MAX.y);

    m_box = box;
}

void CSelection::selectScreenAt(const Vector2D& pos) {
    const auto IT = std::ranges::find_if(m_screens, [&pos](const auto& s) { return s.containsPoint(pos); });
    if (IT != m_screens.end())
        m_box = *IT;
}
