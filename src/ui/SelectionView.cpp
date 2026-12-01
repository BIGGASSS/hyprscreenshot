#include "SelectionView.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr double             BORDER_SIZE = 2;
constexpr float              DIM_ALPHA   = 0.5F;

static SP<CRectangleElement> makeRect(const SP<IElement>& parent, colorFn&& color) {
    auto rect = CRectangleBuilder::begin()->color(std::move(color))->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {0, 0}})->commence();
    rect->setPositionMode(IElement::HT_POSITION_ABSOLUTE);
    rect->setVisible(false);

    parent->addChild(rect);
    return rect;
}

CSelectionView::CSelectionView(SP<IBackend> backend, SP<IElement> parent, const CBox& screen) : m_screen(screen) {
    for (auto& d : m_dim) {
        d = makeRect(parent, [] { return CHyprColor{0.F, 0.F, 0.F, DIM_ALPHA}; });
    }

    for (auto& b : m_border) {
        b = makeRect(parent, [backend = WP<IBackend>{backend}] { return backend->getPalette()->m_colors.accent; });
    }

    update(std::nullopt);
}

void CSelectionView::update(const std::optional<CBox>& selection) {
    // without one, everything is above it
    const CBox SEL = selection.value_or(CBox{Vector2D{m_screen.x, m_screen.y + m_screen.h}, Vector2D{}});

    const auto SCREEN_END = m_screen.extent();
    const auto END        = SEL.extent();

    // the left and right ones are only as tall as the selection
    place(m_dim[0], {m_screen.x, m_screen.y, m_screen.w, SEL.y - m_screen.y});
    place(m_dim[1], {m_screen.x, END.y, m_screen.w, SCREEN_END.y - END.y});
    place(m_dim[2], {m_screen.x, SEL.y, SEL.x - m_screen.x, SEL.h});
    place(m_dim[3], {END.x, SEL.y, SCREEN_END.x - END.x, SEL.h});

    place(m_border[0], {SEL.x, SEL.y, SEL.w, BORDER_SIZE});
    place(m_border[1], {SEL.x, END.y - BORDER_SIZE, SEL.w, BORDER_SIZE});
    place(m_border[2], {SEL.x, SEL.y, BORDER_SIZE, SEL.h});
    place(m_border[3], {END.x - BORDER_SIZE, SEL.y, BORDER_SIZE, SEL.h});
}

void CSelectionView::place(const SP<CRectangleElement>& rect, const CBox& box) {
    const auto VISIBLE = box.intersection(m_screen);

    rect->setVisible(!VISIBLE.empty());
    if (VISIBLE.empty())
        return;

    rect->rebuild()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, VISIBLE.size()})->commence();
    rect->setAbsolutePosition(VISIBLE.pos() - m_screen.pos());
}
