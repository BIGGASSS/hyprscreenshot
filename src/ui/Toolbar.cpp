#include "Toolbar.hpp"

#include <hyprtoolkit/element/Button.hpp>

using namespace Hyprtoolkit;

CToolbar::CToolbar(SP<IBackend> backend, SP<IElement> parent) : m_bar(backend, parent, CFloatingBar::DIRECTION_HORIZONTAL) {
    addButton("Copy", TOOLBAR_ACTION_COPY);
    addButton("Save", TOOLBAR_ACTION_SAVE);
    addButton("Copy and save", TOOLBAR_ACTION_COPY_AND_SAVE);
}

CFloatingBar& CToolbar::bar() {
    return m_bar;
}

void CToolbar::addButton(std::string&& label, eToolbarAction action) {
    m_bar.add(CButtonBuilder::begin()
                  ->label(std::move(label))
                  ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                  ->onMainClick([this, action](auto) { m_events.action.emit(action); })
                  ->commence());
}
