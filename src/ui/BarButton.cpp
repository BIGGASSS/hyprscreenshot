#include "BarButton.hpp"
#include "Canvas.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Canvas.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr double   SIZE   = 30;
constexpr double   MARGIN = 6;

CBarButton::DrawFn CBarButton::withTextColor(SP<IBackend> backend, DrawFn&& draw) {
    return [weak = WP<IBackend>{backend}, draw = std::move(draw)](cairo_t* cairo) {
        const auto COLOR = weak->getPalette()->m_colors.text;
        cairo_set_source_rgba(cairo, COLOR.r, COLOR.g, COLOR.b, COLOR.a);
        draw(cairo);
    };
}

CBarButton::CBarButton(SP<IBackend> backend, DrawFn&& draw, std::function<void()>&& onClick) {
    const auto WEAK = WP<IBackend>{backend};

    m_background = CRectangleBuilder::begin()
                       ->color([this, WEAK] {
                           const auto BASE = WEAK->getPalette()->m_colors.base;
                           return m_hovered ? BASE.brighten(0.11F) : BASE;
                       })
                       ->borderColor([this, WEAK] {
                           const auto& COLORS = WEAK->getPalette()->m_colors;
                           return m_selected ? COLORS.accent : COLORS.alternateBase;
                       })
                       ->borderThickness(1)
                       ->rounding(backend->getPalette()->m_vars.smallRounding)
                       ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {SIZE, SIZE}})
                       ->commence();

    auto canvas = CCanvasBuilder::begin()
                      ->draw([draw = std::move(draw)](Hyprgraphics::CPixelBuffer& buffer, const SCanvasDrawDetails& details) {
                          constexpr double CONTENT = SIZE - (MARGIN * 2);
                          const auto       CAIRO   = UI::cairoForCanvas(buffer, details);
                          cairo_scale(CAIRO.get(), CONTENT, CONTENT);
                          draw(CAIRO.get());
                      })
                      ->commence();

    canvas->setMargin(MARGIN);
    m_background->addChild(canvas);

    m_background->setReceivesMouse(true);
    m_background->setPointerShape(HT_POINTER_POINTER);

    m_background->setMouseEnter([this](const Vector2D&) {
        m_hovered = true;
        m_background->refreshColors();
    });

    m_background->setMouseLeave([this] {
        m_hovered = false;
        m_background->refreshColors();
    });

    m_background->setMouseButton([onClick = std::move(onClick)](Input::eMouseButton button, bool down) {
        if (button == Input::MOUSE_BUTTON_LEFT && down)
            onClick();
    });
}

SP<IElement> CBarButton::element() const {
    return m_background;
}

void CBarButton::setSelected(bool selected) {
    if (m_selected == selected)
        return;

    m_selected = selected;
    m_background->refreshColors();
}
