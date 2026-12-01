#include "Overlay.hpp"

#include <hyprtoolkit/core/Output.hpp>
#include <hyprtoolkit/core/Screencopy.hpp>
#include <hyprtoolkit/element/Image.hpp>
#include <hyprtoolkit/window/Window.hpp>

#include <xkbcommon/xkbcommon-keysyms.h>

using namespace Hyprtoolkit;

COverlay::COverlay(const SCapture& capture) : m_capture(capture) {
    m_window = CWindowBuilder::begin()
                   ->type(HT_WINDOW_LAYER)
                   ->appClass("hyprscreenshot")
                   ->prefferedOutput(m_capture.output)
                   ->layer(HT_LAYER_OVERLAY)
                   ->anchor(HT_LAYER_ANCHOR_ALL)
                   ->exclusiveZone(-1)
                   ->kbInteractive(HT_LAYER_KEYBOARD_EXCLUSIVE)
                   ->preferredSize({0, 0})
                   ->commence();

    if (!m_window)
        return;

    m_image = CImageBuilder::begin()
                  ->screencopy(m_capture.frame)
                  ->fitMode(IMAGE_FIT_MODE_STRETCH)
                  ->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_PERCENT, {1, 1}})
                  ->commence();

    m_window->m_rootElement->addChild(m_image);

    m_listeners.key = m_window->m_events.keyboardKey.listen([this](const Input::SKeyboardKeyEvent& event) {
        if (event.down && event.xkbKeysym == XKB_KEY_Escape)
            m_events.cancelled.emit();
    });

    m_listeners.layerClosed   = m_window->m_events.layerClosed.listen([this] { m_events.closed.emit(); });
    m_listeners.outputRemoved = m_capture.output->m_events.removed.listen([this] { m_events.closed.emit(); });
}

COverlay::~COverlay() {
    if (m_window)
        m_window->close();
}

bool COverlay::open() {
    if (!m_window)
        return false;

    m_window->open();
    return true;
}
