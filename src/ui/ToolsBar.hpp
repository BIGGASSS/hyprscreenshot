#pragma once

#include "BarButton.hpp"
#include "FloatingBar.hpp"

#include "../annotation/Tools.hpp"
#include "../helpers/Memory.hpp"

#include <cstddef>
#include <vector>

#include <hyprutils/signal/Listener.hpp>

class CToolsBar {
  public:
    CToolsBar(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent, SP<CTools> tools);
    ~CToolsBar() = default;

    CFloatingBar& bar();

    // in the order they're shown in. Ignored if there is no such tool
    void select(size_t index);

  private:
    void         update();

    SP<CTools>   m_tools;
    CFloatingBar m_bar;

    struct SToolButton {
        eTool          tool = TOOL_POINTER;
        UP<CBarButton> button;
    };

    std::vector<SToolButton> m_buttons;

    struct {
        Hyprutils::Signal::CHyprSignalListener changed;
    } m_listeners;
};
