#include "Toolbar.hpp"

#include "../i18n/Engine.hpp"

#include <hyprtoolkit/element/Button.hpp>

using namespace Hyprtoolkit;

static std::string labelFor(eToolbarAction action) {
    switch (action) {
        case TOOLBAR_ACTION_COPY: return I18n::engine()->localize(I18n::TXT_KEY_TOOLBAR_COPY);
        case TOOLBAR_ACTION_SAVE: return I18n::engine()->localize(I18n::TXT_KEY_TOOLBAR_SAVE);
        case TOOLBAR_ACTION_COPY_AND_SAVE: return I18n::engine()->localize(I18n::TXT_KEY_TOOLBAR_COPY_AND_SAVE);
        case TOOLBAR_ACTION_DONE: return I18n::engine()->localize(I18n::TXT_KEY_TOOLBAR_DONE);
    }

    return "";
}

CToolbar::CToolbar(SP<IBackend> backend, SP<IElement> parent, const std::vector<eToolbarAction>& actions) : m_bar(backend, parent, CFloatingBar::DIRECTION_HORIZONTAL) {
    for (const auto& a : actions) {
        addButton(a);
    }
}

CFloatingBar& CToolbar::bar() {
    return m_bar;
}

void CToolbar::addButton(eToolbarAction action) {
    m_bar.add(CButtonBuilder::begin()
                  ->label(labelFor(action))
                  ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                  ->onMainClick([this, action](auto) { m_events.action.emit(action); })
                  ->commence());
}
