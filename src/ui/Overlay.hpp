#pragma once

#include "Toolbar.hpp"

#include "../helpers/Memory.hpp"
#include "../capture/Capturer.hpp"

#include <hyprutils/math/Vector2D.hpp>
#include <hyprutils/signal/Listener.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class CCanvasElement;
    class IBackend;
    class IWindow;
    class CImageElement;
}

class CAnnotations;
class CSelection;
class CSelectionView;

// covers an output with what was captured of it
class COverlay {
  public:
    COverlay(SP<Hyprtoolkit::IBackend> backend, SP<CSelection> selection, SP<CAnnotations> annotations, const SCapture& capture);
    ~COverlay();

    COverlay(const COverlay&) = delete;
    COverlay(COverlay&&)      = delete;

    // false if layers are not supported
    bool                     open();
    SP<Hyprtoolkit::IOutput> output() const;

    struct {
        // the user wants out
        Hyprutils::Signal::CSignalT<>               cancelled;

        Hyprutils::Signal::CSignalT<eToolbarAction> action;

        // the output or the layer are gone
        Hyprutils::Signal::CSignalT<> closed;
    } m_events;

  private:
    void initInput();
    void onKey(uint32_t keysym);
    void onMouseMove(const Hyprutils::Math::Vector2D& pos);
    void update();
    void redrawAnnotations(const Hyprutils::Math::CBox& region);
    void updateToolbar();

    // to the layout of all outputs
    Hyprutils::Math::Vector2D       toGlobal(const Hyprutils::Math::Vector2D& local) const;

    SP<CSelection>                  m_selection;
    SP<CAnnotations>                m_annotations;
    SCapture                        m_capture;

    SP<Hyprtoolkit::IWindow>        m_window;
    SP<Hyprtoolkit::CImageElement>  m_image;
    SP<Hyprtoolkit::CCanvasElement> m_canvas;
    UP<CSelectionView>              m_selectionView;
    UP<CToolbar>                    m_toolbar;

    struct {
        Hyprutils::Signal::CHyprSignalListener action;
        Hyprutils::Signal::CHyprSignalListener annotationsChanged;
        Hyprutils::Signal::CHyprSignalListener key;
        Hyprutils::Signal::CHyprSignalListener layerClosed;
        Hyprutils::Signal::CHyprSignalListener outputRemoved;
        Hyprutils::Signal::CHyprSignalListener selectionChanged;
    } m_listeners;
};
