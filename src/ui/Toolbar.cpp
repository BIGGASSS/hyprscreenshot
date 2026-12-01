#include "Toolbar.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Button.hpp>
#include <hyprtoolkit/element/Rectangle.hpp>
#include <hyprtoolkit/element/RowLayout.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr double PADDING = 6;
constexpr size_t GAP     = 6;

CToolbar::CToolbar(SP<IBackend> backend, SP<IElement> parent) : m_parent(parent) {
    const auto WEAK = WP<IBackend>{backend};

    m_background = CRectangleBuilder::begin()
                       ->color([WEAK] { return WEAK->getPalette()->m_colors.background; })
                       ->borderColor([WEAK] { return WEAK->getPalette()->m_colors.alternateBase; })
                       ->borderThickness(1)
                       ->rounding(backend->getPalette()->m_vars.bigRounding)
                       ->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, {0, 0}})
                       ->commence();

    m_background->setPositionMode(IElement::HT_POSITION_ABSOLUTE);

    // clicks next to the buttons aren't for what's below
    m_background->setReceivesMouse(true);

    m_layout = CRowLayoutBuilder::begin()->gap(GAP)->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();
    m_layout->setPositionMode(IElement::HT_POSITION_ABSOLUTE);
    m_layout->setPositionFlag(IElement::HT_POSITION_FLAG_CENTER, true);

    addButton("Copy", TOOLBAR_ACTION_COPY);
    addButton("Save", TOOLBAR_ACTION_SAVE);
    addButton("Copy and save", TOOLBAR_ACTION_COPY_AND_SAVE);

    m_background->addChild(m_layout);
}

void CToolbar::addButton(std::string&& label, eToolbarAction action) {
    m_layout->addChild(CButtonBuilder::begin()
                           ->label(std::move(label))
                           ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                           ->onMainClick([this, action](auto) { m_events.action.emit(action); })
                           ->commence());
}

Vector2D CToolbar::size() const {
    return m_layout->measure() + Vector2D{PADDING, PADDING} * 2;
}

void CToolbar::show(const Vector2D& pos) {
    m_background->rebuild()->size({CDynamicSize::HT_SIZE_ABSOLUTE, CDynamicSize::HT_SIZE_ABSOLUTE, size()})->commence();
    m_background->setAbsolutePosition(pos);
    m_parent->addChild(m_background);
}

void CToolbar::hide() {
    // not setVisible, buttons ignore whether their parents are visible
    m_parent->removeChild(m_background);
}
