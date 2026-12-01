#pragma once

#include "../helpers/Memory.hpp"
#include "../capture/Capturer.hpp"

#include <hyprutils/signal/Listener.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class IWindow;
    class CImageElement;
}

// covers an output with what was captured of it
class COverlay {
  public:
    COverlay(const SCapture& capture);
    ~COverlay();

    COverlay(const COverlay&) = delete;
    COverlay(COverlay&&)      = delete;

    // false if layers are not supported
    bool open();

    struct {
        // the user wants out
        Hyprutils::Signal::CSignalT<> cancelled;

        // the output or the layer are gone
        Hyprutils::Signal::CSignalT<> closed;
    } m_events;

  private:
    SCapture                       m_capture;

    SP<Hyprtoolkit::IWindow>       m_window;
    SP<Hyprtoolkit::CImageElement> m_image;

    struct {
        Hyprutils::Signal::CHyprSignalListener key;
        Hyprutils::Signal::CHyprSignalListener layerClosed;
        Hyprutils::Signal::CHyprSignalListener outputRemoved;
    } m_listeners;
};
