#pragma once

#include "BarButton.hpp"
#include "FloatingBar.hpp"

#include "../helpers/Memory.hpp"

#include <hyprutils/signal/Signal.hpp>

class CSettingsButton {
  public:
    CSettingsButton(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent);
    ~CSettingsButton() = default;

    void          setSelected(bool selected);

    CFloatingBar& bar();

    struct {
        Hyprutils::Signal::CSignalT<> clicked;
    } m_events;

  private:
    CFloatingBar m_bar;
    CBarButton   m_button;
};
