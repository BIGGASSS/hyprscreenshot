#pragma once

#include "FloatingBar.hpp"

#include "../helpers/Memory.hpp"

#include <cstdint>
#include <vector>

#include <hyprutils/signal/Signal.hpp>

enum eToolbarAction : uint8_t {
    TOOLBAR_ACTION_COPY = 0,
    TOOLBAR_ACTION_SAVE,
    TOOLBAR_ACTION_COPY_AND_SAVE,
    TOOLBAR_ACTION_DONE,
};

class CToolbar {
  public:
    CToolbar(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent, const std::vector<eToolbarAction>& actions);
    ~CToolbar() = default;

    CFloatingBar& bar();

    struct {
        Hyprutils::Signal::CSignalT<eToolbarAction> action;
    } m_events;

  private:
    void         addButton(eToolbarAction action);

    CFloatingBar m_bar;
};
