#pragma once

#include "FloatingBar.hpp"

#include "../helpers/Memory.hpp"

#include <cstdint>
#include <string>

#include <hyprutils/signal/Signal.hpp>

enum eToolbarAction : uint8_t {
    TOOLBAR_ACTION_COPY = 0,
    TOOLBAR_ACTION_SAVE,
    TOOLBAR_ACTION_COPY_AND_SAVE,
};

class CToolbar {
  public:
    CToolbar(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent);
    ~CToolbar() = default;

    CFloatingBar& bar();

    struct {
        Hyprutils::Signal::CSignalT<eToolbarAction> action;
    } m_events;

  private:
    void         addButton(std::string&& label, eToolbarAction action);

    CFloatingBar m_bar;
};
