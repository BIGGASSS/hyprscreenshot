#include "StyleBar.hpp"

#include "../annotation/Tools.hpp"

#include <numbers>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Element.hpp>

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

static void drawWidth(cairo_t* cairo, double width) {
    constexpr double SCALE = 0.7 / CTools::WIDTHS.back();

    cairo_arc(cairo, 0.5, 0.5, width * SCALE / 2, 0, std::numbers::pi * 2);
    cairo_fill(cairo);
}

CStyleBar::CStyleBar(SP<IBackend> backend, SP<IElement> parent, SP<CTools> tools) : m_tools(tools), m_bar(backend, parent, CFloatingBar::DIRECTION_HORIZONTAL) {
    for (size_t i = 0; i < CTools::COLORS.size(); ++i) {
        const auto& BUTTON =
            m_colors.emplace_back(makeUnique<CBarButton>(backend, [i](cairo_t* cairo) { drawSwatch(cairo, CTools::COLORS[i]); }, [this, i] { m_tools->selectColor(i); }));

        m_bar.add(BUTTON->element());
    }

    for (size_t i = 0; i < CTools::WIDTHS.size(); ++i) {
        const auto& BUTTON = m_widths.emplace_back(makeUnique<CBarButton>(backend, CBarButton::withTextColor(backend, [i](cairo_t* cairo) { drawWidth(cairo, CTools::WIDTHS[i]); }),
                                                                          [this, i] { m_tools->selectWidth(i); }));

        m_bar.add(BUTTON->element());
    }

    m_listeners.changed = m_tools->m_events.changed.listen([this] { update(); });

    update();
}

CFloatingBar& CStyleBar::bar() {
    return m_bar;
}

void CStyleBar::update() {
    for (size_t i = 0; i < m_colors.size(); ++i) {
        m_colors[i]->setSelected(i == m_tools->selectedColor());
    }

    for (size_t i = 0; i < m_widths.size(); ++i) {
        m_widths[i]->setSelected(i == m_tools->selectedWidth());
        m_widths[i]->element()->setVisible(m_tools->usesWidth());
    }
}
