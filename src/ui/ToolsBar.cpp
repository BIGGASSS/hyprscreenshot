#include "ToolsBar.hpp"

#include <array>
#include <numbers>
#include <span>
#include <vector>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

static void fillPolygon(cairo_t* cairo, std::span<const Vector2D> points) {
    for (const auto& p : points) {
        cairo_line_to(cairo, p.x, p.y);
    }

    cairo_close_path(cairo);
    cairo_fill(cairo);
}

static void drawPointer(cairo_t* cairo) {
    static const std::vector<Vector2D> ARROW = {{0.2, 0.05}, {0.2, 0.83}, {0.39, 0.66}, {0.52, 0.95}, {0.65, 0.89}, {0.52, 0.61}, {0.77, 0.59}};
    fillPolygon(cairo, ARROW);
}

static void drawPencil(cairo_t* cairo) {
    static const std::vector<Vector2D> TIP    = {{0.05, 0.95}, {0.11, 0.7}, {0.3, 0.89}};
    static const std::vector<Vector2D> BODY   = {{0.16, 0.65}, {0.62, 0.19}, {0.81, 0.38}, {0.35, 0.84}};
    static const std::vector<Vector2D> ERASER = {{0.67, 0.14}, {0.76, 0.05}, {0.95, 0.24}, {0.86, 0.33}};

    fillPolygon(cairo, TIP);
    fillPolygon(cairo, BODY);
    fillPolygon(cairo, ERASER);
}

static void strokeOutline(cairo_t* cairo) {
    cairo_set_line_width(cairo, 0.1);
    cairo_set_line_cap(cairo, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_join(cairo, CAIRO_LINE_JOIN_ROUND);
    cairo_stroke(cairo);
}

static void drawLine(cairo_t* cairo) {
    cairo_move_to(cairo, 0.1, 0.9);
    cairo_line_to(cairo, 0.9, 0.1);
    strokeOutline(cairo);
}

static void drawArrow(cairo_t* cairo) {
    cairo_move_to(cairo, 0.1, 0.9);
    cairo_line_to(cairo, 0.9, 0.1);

    cairo_move_to(cairo, 0.4, 0.1);
    cairo_line_to(cairo, 0.9, 0.1);
    cairo_line_to(cairo, 0.9, 0.6);
    strokeOutline(cairo);
}

static void drawRectangle(cairo_t* cairo) {
    cairo_rectangle(cairo, 0.1, 0.2, 0.8, 0.6);
    strokeOutline(cairo);
}

static void drawEllipse(cairo_t* cairo) {
    cairo_arc(cairo, 0.5, 0.5, 0.4, 0, std::numbers::pi * 2);
    strokeOutline(cairo);
}

static void drawCover(cairo_t* cairo) {
    cairo_rectangle(cairo, 0.05, 0.15, 0.9, 0.7);
    cairo_fill(cairo);
}

static CBarButton::DrawFn withTextColor(const SP<IBackend>& backend, void (*draw)(cairo_t*)) {
    return [weak = WP<IBackend>{backend}, draw](cairo_t* cairo) {
        const auto COLOR = weak->getPalette()->m_colors.text;
        cairo_set_source_rgba(cairo, COLOR.r, COLOR.g, COLOR.b, COLOR.a);
        draw(cairo);
    };
}

struct SToolIcon {
    eTool tool             = TOOL_POINTER;
    void (*draw)(cairo_t*) = nullptr;
};

// from top to bottom
constexpr std::array ICONS = {
    SToolIcon{TOOL_POINTER, drawPointer},     SToolIcon{TOOL_PENCIL, drawPencil},   SToolIcon{TOOL_LINE, drawLine},   SToolIcon{TOOL_ARROW, drawArrow},
    SToolIcon{TOOL_RECTANGLE, drawRectangle}, SToolIcon{TOOL_ELLIPSE, drawEllipse}, SToolIcon{TOOL_COVER, drawCover},
};

CToolsBar::CToolsBar(SP<IBackend> backend, SP<IElement> parent, SP<CTools> tools) : m_tools(tools), m_bar(backend, parent, CFloatingBar::DIRECTION_VERTICAL) {
    for (const auto& [tool, draw] : ICONS) {
        auto button = makeUnique<CBarButton>(backend, withTextColor(backend, draw), [this, tool] { m_tools->select(tool); });

        m_bar.add(button->element());
        m_buttons.emplace_back(SToolButton{.tool = tool, .button = std::move(button)});
    }

    m_listeners.changed = m_tools->m_events.changed.listen([this] { update(); });

    update();
}

CFloatingBar& CToolsBar::bar() {
    return m_bar;
}

void CToolsBar::update() {
    for (const auto& [tool, button] : m_buttons) {
        button->setSelected(m_tools->selected() == tool);
    }
}
