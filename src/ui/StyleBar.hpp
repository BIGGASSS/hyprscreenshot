#pragma once

#include "BarButton.hpp"
#include "FloatingBar.hpp"

#include "../helpers/Memory.hpp"

#include <vector>

#include <hyprutils/signal/Listener.hpp>

class CTools;

// colors and widths
class CStyleBar {
  public:
    CStyleBar(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent, SP<CTools> tools);
    ~CStyleBar() = default;

    CFloatingBar& bar();

  private:
    void         update();

    SP<CTools>   m_tools;
    CFloatingBar m_bar;

    // same order as the colors
    std::vector<UP<CBarButton>> m_colors;

    // same order as the widths
    std::vector<UP<CBarButton>> m_widths;

    struct {
        Hyprutils::Signal::CHyprSignalListener changed;
    } m_listeners;
};
