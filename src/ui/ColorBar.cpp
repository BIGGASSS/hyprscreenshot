#include "ColorBar.hpp"

#include "../annotation/Tools.hpp"

#include <numbers>

#include <hyprtoolkit/core/Backend.hpp>

using namespace Hyprtoolkit;

static void drawSwatch(cairo_t* cairo, const CHyprColor& color) {
    constexpr double OUTLINE = 0.06;

    cairo_arc(cairo, 0.5, 0.5, 0.5 - (OUTLINE / 2), 0, std::numbers::pi * 2);
    cairo_set_source_rgba(cairo, color.r, color.g, color.b, color.a);
    cairo_fill_preserve(cairo);

    // so that the dark ones can be seen
    cairo_set_source_rgba(cairo, 0.5, 0.5, 0.5, 0.8);
    cairo_set_line_width(cairo, OUTLINE);
    cairo_stroke(cairo);
}

CColorBar::CColorBar(SP<IBackend> backend, SP<IElement> parent, SP<CTools> tools) : m_tools(tools), m_bar(backend, parent, CFloatingBar::DIRECTION_HORIZONTAL) {
    for (size_t i = 0; i < CTools::COLORS.size(); ++i) {
        const auto& BUTTON =
            m_buttons.emplace_back(makeUnique<CBarButton>(backend, [i](cairo_t* cairo) { drawSwatch(cairo, CTools::COLORS[i]); }, [this, i] { m_tools->selectColor(i); }));

        m_bar.add(BUTTON->element());
    }

    m_listeners.changed = m_tools->m_events.changed.listen([this] { update(); });

    update();
}

CFloatingBar& CColorBar::bar() {
    return m_bar;
}

void CColorBar::update() {
    for (size_t i = 0; i < m_buttons.size(); ++i) {
        m_buttons[i]->setSelected(i == m_tools->selectedColor());
    }
}
