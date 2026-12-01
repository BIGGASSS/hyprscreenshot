#pragma once

#include "BarButton.hpp"
#include "FloatingBar.hpp"

#include "../annotation/Tools.hpp"
#include "../helpers/Memory.hpp"

#include <hyprutils/signal/Listener.hpp>

class CToolsBar {
  public:
    CToolsBar(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent, SP<CTools> tools);
    ~CToolsBar() = default;

    CFloatingBar& bar();

  private:
    void         update();

    SP<CTools>   m_tools;
    CFloatingBar m_bar;
    CBarButton   m_pointer;
    CBarButton   m_pencil;

    struct {
        Hyprutils::Signal::CHyprSignalListener changed;
    } m_listeners;
};
