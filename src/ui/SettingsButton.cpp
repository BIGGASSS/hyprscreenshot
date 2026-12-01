#include "SettingsButton.hpp"

#include <numbers>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Element.hpp>

using namespace Hyprtoolkit;

static void drawGear(cairo_t* cairo) {
    constexpr int    TEETH  = 8;
    constexpr double RADIUS = 0.27, TOOTH_END = 0.47;

    cairo_translate(cairo, 0.5, 0.5);

    cairo_set_line_width(cairo, 0.14);
    cairo_arc(cairo, 0, 0, RADIUS, 0, std::numbers::pi * 2);
    cairo_stroke(cairo);

    for (int i = 0; i < TEETH; ++i) {
        cairo_move_to(cairo, RADIUS, 0);
        cairo_line_to(cairo, TOOTH_END, 0);
        cairo_rotate(cairo, std::numbers::pi * 2 / TEETH);
    }

    cairo_stroke(cairo);
}

CSettingsButton::CSettingsButton(SP<IBackend> backend, SP<IElement> parent) :
    m_bar(backend, parent, CFloatingBar::DIRECTION_HORIZONTAL), m_button(backend, CBarButton::withTextColor(backend, drawGear), [this] { m_events.clicked.emit(); }) {
    m_bar.add(m_button.element());
}

void CSettingsButton::setSelected(bool selected) {
    m_button.setSelected(selected);
}

CFloatingBar& CSettingsButton::bar() {
    return m_bar;
}
