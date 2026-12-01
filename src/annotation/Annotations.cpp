#include "Annotations.hpp"
#include "Annotation.hpp"
#include "DrawTarget.hpp"

using namespace Hyprutils::Math;

// a mouse can report a lot more than anyone can see
constexpr double MIN_DISTANCE = 0.5;

CAnnotations::CAnnotations()  = default;
CAnnotations::~CAnnotations() = default;

void CAnnotations::begin(UP<IAnnotation>&& annotation, const Vector2D& pos) {
    const auto& ITEM = m_items.emplace_back(std::move(annotation));
    m_drawing        = true;
    m_pos            = pos;

    m_events.changed.emit(ITEM->bounds());
}

void CAnnotations::move(const Vector2D& pos, bool constrained) {
    if (!m_drawing || m_pos.distance(pos) < MIN_DISTANCE)
        return;

    m_pos = pos;

    m_events.changed.emit(m_items.back()->moveTo(pos, constrained));
}

void CAnnotations::end() {
    if (!m_drawing)
        return;

    if (m_items.back()->empty()) {
        cancel();
        return;
    }

    m_drawing = false;
    m_undone.clear();
}

bool CAnnotations::cancel() {
    if (!m_drawing)
        return false;

    const auto BOUNDS = m_items.back()->bounds();
    m_items.pop_back();
    m_drawing = false;

    m_events.changed.emit(BOUNDS);
    return true;
}

void CAnnotations::undo() {
    if (m_items.empty() || m_drawing)
        return;

    const auto& ITEM = m_undone.emplace_back(std::move(m_items.back()));
    m_items.pop_back();

    m_events.changed.emit(ITEM->bounds());
}

void CAnnotations::redo() {
    if (m_undone.empty() || m_drawing)
        return;

    const auto& ITEM = m_items.emplace_back(std::move(m_undone.back()));
    m_undone.pop_back();

    m_events.changed.emit(ITEM->bounds());
}

bool CAnnotations::drawing() const {
    return m_drawing;
}

const std::vector<UP<IAnnotation>>& CAnnotations::items() const {
    return m_items;
}

void CAnnotations::draw(const SDrawTarget& target) const {
    for (const auto& item : m_items) {
        if (!item->bounds().overlaps(target.region))
            continue;

        cairo_save(target.cairo);
        item->draw(target);
        cairo_restore(target.cairo);
    }
}
