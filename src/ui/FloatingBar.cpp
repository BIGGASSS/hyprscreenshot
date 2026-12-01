#include "FloatingBar.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr double    PADDING = 6;
constexpr size_t    GAP     = 6;

static SP<IElement> makeLayout(CFloatingBar::eDirection direction, eLayoutAlign align) {
    if (direction == CFloatingBar::DIRECTION_VERTICAL)
        return CColumnLayoutBuilder::begin()->gap(GAP)->align(align)->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    return CRowLayoutBuilder::begin()->gap(GAP)->align(align)->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
}

CFloatingBar::CFloatingBar(SP<IBackend> backend, SP<IElement> parent, eDirection direction, eLayoutAlign align) : m_layout(makeLayout(direction, align)) {
    const auto WEAK = WP<IBackend>{backend};

    m_background = CRectangleBuilder::begin()
                       ->color([WEAK] { return WEAK->getPalette()->m_colors.background; })
                       ->borderColor([WEAK] { return WEAK->getPalette()->m_colors.alternateBase; })
                       ->borderThickness(1)
                       ->rounding(backend->getPalette()->m_vars.bigRounding)
                       ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {0, 0}})
                       ->commence();

    m_background->setPositionMode(IElement::HT_POSITION_ABSOLUTE);
    m_background->setVisible(false);

    // clicks next to what's in it aren't for what's below
    m_background->setReceivesMouse(true);

    m_layout->setPositionMode(IElement::HT_POSITION_ABSOLUTE);
    m_layout->setPositionFlag(IElement::HT_POSITION_FLAG_CENTER, true);

    m_background->addChild(m_layout);
    parent->addChild(m_background);
}

void CFloatingBar::add(SP<IElement> element) {
    m_layout->addChild(element);
}

void CFloatingBar::setClickThrough() {
    m_background->setReceivesMouse(false);
}

Vector2D CFloatingBar::size() const {
    return m_layout->measure() + Vector2D{PADDING, PADDING} * 2;
}

void CFloatingBar::show(const Vector2D& pos) {
    m_background->rebuild()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, size()})->commence();
    m_background->setAbsolutePosition(pos);
    m_background->setVisible(true);
}

void CFloatingBar::hide() {
    m_background->setVisible(false);
}
