#pragma once

#include "ScrollSteps.hpp"
#include "Toolbar.hpp"
#include "ToolbarPlacement.hpp"

#include "../helpers/Memory.hpp"
#include "../capture/Capturer.hpp"

#include <cstdint>
#include <optional>
#include <vector>

#include <hyprtoolkit/core/Input.hpp>
#include <hyprtoolkit/types/PointerShape.hpp>
#include <hyprutils/math/Box.hpp>
#include <hyprutils/math/Vector2D.hpp>
#include <hyprutils/signal/Listener.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class CCanvasElement;
    class IBackend;
    class IWindow;
    class CImageElement;
}

namespace OCR {
    class CLiveText;
}

class CAnnotations;
class CStyleBar;
class COCRBox;
class CSelection;
class CSelectionView;
class CSettings;
class CSettingsButton;
class CSettingsPopup;
class CSizeLabel;
class CTools;
class CToolsBar;

// covers an output with what was captured of it
class COverlay {
  public:
    // the last action is the one for enter. No text is shown without liveText
    COverlay(SP<Hyprtoolkit::IBackend> backend, SP<CSelection> selection, SP<CAnnotations> annotations, SP<CTools> tools, SP<std::vector<SCapture>> captures,
             const SCapture& capture, const std::vector<eToolbarAction>& actions, SP<CSettings> settings, SP<OCR::CLiveText> liveText);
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

        // what was recognized
        Hyprutils::Signal::CSignalT<> copyText;

        // the output or the layer are gone
        Hyprutils::Signal::CSignalT<> closed;
    } m_events;

  private:
    void initInput();
    void onKey(const Hyprtoolkit::Input::SKeyboardKeyEvent& event);

    // with ctrl. Returns whether there is one for the key
    bool onShortcut(uint32_t key, bool shift);

    // ignored if it's not one of ours
    void triggerAction(eToolbarAction action);
    void onPress(const Hyprutils::Math::Vector2D& pos);
    bool startsNewSelection(const Hyprutils::Math::Vector2D& pos) const;
    void onRelease();
    void onArrow(const Hyprutils::Math::Vector2D& direction, bool resize);
    void onRightPress(const Hyprutils::Math::Vector2D& pos);
    void onMouseMove(const Hyprutils::Math::Vector2D& pos);
    void update();
    void redrawAnnotations(const Hyprutils::Math::CBox& region);
    void updateBars();
    bool barsVisible() const;
    void updateSettings(std::vector<Hyprutils::Math::CBox>& occupied);

    // returns whether they were shown
    bool closeSettings();

    void updateSizeLabel(std::vector<Hyprutils::Math::CBox>& occupied);
    void updateOCRBox(std::vector<Hyprutils::Math::CBox>& occupied);

    void placeBar(CFloatingBar& bar, UI::eToolbarSide side, bool visible, std::vector<Hyprutils::Math::CBox>& occupied);

    // only if it's on this screen, but always adds it to what's occupied
    void                       showBar(CFloatingBar& bar, const std::optional<Hyprutils::Math::CBox>& box, std::vector<Hyprutils::Math::CBox>& occupied);
    Hyprtoolkit::ePointerShape shapeAt(const Hyprutils::Math::Vector2D& pos) const;

    // to the layout of all outputs
    Hyprutils::Math::Vector2D       toGlobal(const Hyprutils::Math::Vector2D& local) const;

    WP<Hyprtoolkit::IBackend>       m_backend;
    SP<CSelection>                  m_selection;
    SP<CAnnotations>                m_annotations;
    SP<CTools>                      m_tools;
    SP<std::vector<SCapture>>       m_captures; // of all screens
    SCapture                        m_capture;
    std::vector<eToolbarAction>     m_actions;
    SP<CSettings>                   m_settings;
    SP<OCR::CLiveText>              m_liveText;

    SP<Hyprtoolkit::IWindow>        m_window;
    SP<Hyprtoolkit::CImageElement>  m_image;
    SP<Hyprtoolkit::CCanvasElement> m_canvas;
    UP<CSelectionView>              m_selectionView;
    UP<CToolbar>                    m_toolbar;
    UP<CToolsBar>                   m_toolsBar;
    UP<CStyleBar>                   m_styleBar;
    UP<CSizeLabel>                  m_sizeLabel;
    UP<CSettingsButton>             m_settingsButton;
    UP<CSettingsPopup>              m_settingsPopup;
    UP<COCRBox>                     m_ocrBox;

    CScrollSteps                    m_scrollSteps;

    // what can be clicked, on all screens
    std::vector<Hyprutils::Math::CBox> m_toolbars;

    struct {
        Hyprutils::Signal::CHyprSignalListener action;
        Hyprutils::Signal::CHyprSignalListener annotationsChanged;
        Hyprutils::Signal::CHyprSignalListener key;
        Hyprutils::Signal::CHyprSignalListener layerClosed;
        Hyprutils::Signal::CHyprSignalListener outputRemoved;
        Hyprutils::Signal::CHyprSignalListener copyText;
        Hyprutils::Signal::CHyprSignalListener selectionChanged;
        Hyprutils::Signal::CHyprSignalListener settingsChanged;
        Hyprutils::Signal::CHyprSignalListener settingsClicked;
        Hyprutils::Signal::CHyprSignalListener textChanged;
        Hyprutils::Signal::CHyprSignalListener toolsChanged;
    } m_listeners;
};
