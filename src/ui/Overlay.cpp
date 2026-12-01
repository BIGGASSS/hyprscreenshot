#include "Overlay.hpp"
#include "SelectionView.hpp"
#include "ToolbarPlacement.hpp"

#include "../annotation/Annotations.hpp"
#include "../annotation/Draw.hpp"
#include "../selection/Selection.hpp"

#include <hyprtoolkit/core/Output.hpp>
#include <hyprtoolkit/core/Screencopy.hpp>
#include <hyprtoolkit/element/Canvas.hpp>
#include <hyprtoolkit/element/Image.hpp>
#include <hyprtoolkit/window/Window.hpp>

#include <xkbcommon/xkbcommon-keysyms.h>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

static ePointerShape shapeFor(eResizeEdge edges) {
    switch (edges) {
        case HT_RESIZE_EDGE_TOP:
        case HT_RESIZE_EDGE_BOTTOM: return HT_POINTER_RESIZE_NS;
        case HT_RESIZE_EDGE_LEFT:
        case HT_RESIZE_EDGE_RIGHT: return HT_POINTER_RESIZE_EW;
        case HT_RESIZE_EDGE_TOP_LEFT:
        case HT_RESIZE_EDGE_BOTTOM_RIGHT: return HT_POINTER_RESIZE_NWSE;
        case HT_RESIZE_EDGE_TOP_RIGHT:
        case HT_RESIZE_EDGE_BOTTOM_LEFT: return HT_POINTER_RESIZE_NESW;
        default: return HT_POINTER_CROSSHAIR;
    }
}

COverlay::COverlay(SP<IBackend> backend, SP<CSelection> selection, SP<CAnnotations> annotations, const SCapture& capture) :
    m_selection(selection), m_annotations(annotations), m_capture(capture) {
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

    m_canvas = CCanvasBuilder::begin()
                   ->draw([annotations, screen = m_capture.box](cairo_t* cairo, const CBox& region) {
                       cairo_translate(cairo, -screen.x, -screen.y);
                       Annotation::draw(cairo, annotations->strokes(), region.copy().translate(screen.pos()), Annotation::CHANNELS_BGRA);
                   })
                   ->commence();

    // it's as big as the screen, so only if it's needed
    m_canvas->setVisible(false);

    m_window->m_rootElement->addChild(m_image);
    m_window->m_rootElement->addChild(m_canvas);

    m_selectionView = makeUnique<CSelectionView>(backend, m_window->m_rootElement, m_capture.box);
    m_toolbar       = makeUnique<CToolbar>(backend, m_window->m_rootElement);

    initInput();

    m_listeners.action             = m_toolbar->m_events.action.forward(m_events.action);
    m_listeners.annotationsChanged = m_annotations->m_events.changed.listen([this](const CBox& region) { redrawAnnotations(region); });
    m_listeners.selectionChanged   = m_selection->m_events.changed.listen([this] { update(); });
    m_listeners.layerClosed        = m_window->m_events.layerClosed.listen([this] { m_events.closed.emit(); });
    m_listeners.outputRemoved      = m_capture.output->m_events.removed.listen([this] { m_events.closed.emit(); });
}

COverlay::~COverlay() {
    if (m_window)
        m_window->close();
}

void COverlay::initInput() {
    m_listeners.key = m_window->m_events.keyboardKey.listen([this](const Input::SKeyboardKeyEvent& event) {
        if (event.down)
            onKey(event.xkbKeysym);
    });

    m_image->setReceivesMouse(true);
    m_image->setPointerShape(HT_POINTER_CROSSHAIR);

    m_image->setMouseButton2([this](const Input::SMouseButtonEvent& event) {
        if (event.button != Input::MOUSE_BUTTON_LEFT)
            return;

        if (event.down)
            m_selection->press(toGlobal(event.local));
        else
            m_selection->release();
    });

    m_image->setMouseMove([this](const Vector2D& local) { onMouseMove(toGlobal(local)); });

    // the release might never reach us
    m_image->setMouseLeave([this] { m_selection->release(); });
}

void COverlay::onKey(uint32_t keysym) {
    switch (keysym) {
        case XKB_KEY_Escape: m_events.cancelled.emit(); break;
        case XKB_KEY_Return:
        case XKB_KEY_KP_Enter:
            if (m_selection->box() && !m_selection->dragging())
                m_events.action.emit(TOOLBAR_ACTION_COPY_AND_SAVE);
            break;
        default: break;
    }
}

void COverlay::onMouseMove(const Vector2D& pos) {
    m_selection->move(pos);

    if (m_selection->dragging())
        return;

    m_image->setPointerShape(m_selection->movableAt(pos) ? HT_POINTER_MOVE : shapeFor(m_selection->edgesAt(pos)));
}

bool COverlay::open() {
    if (!m_window)
        return false;

    m_window->open();
    return true;
}

SP<IOutput> COverlay::output() const {
    return m_capture.output;
}

void COverlay::update() {
    m_selectionView->update(m_selection->box());
    updateToolbar();
}

void COverlay::redrawAnnotations(const CBox& region) {
    if (!region.overlaps(m_capture.box))
        return;

    m_canvas->setVisible(true);
    m_canvas->redraw(region.copy().translate(-m_capture.box.pos()));
}

void COverlay::updateToolbar() {
    const auto& SELECTED = m_selection->box();
    const auto  BOX = SELECTED && !m_selection->dragging() ? UI::placeToolbar(UI::TOOLBAR_SIDE_BOTTOM, *SELECTED, m_selection->screens(), m_toolbar->bar().size()) : std::nullopt;

    if (!BOX || !m_capture.box.containsPoint(BOX->pos())) {
        m_toolbar->bar().hide();
        return;
    }

    m_toolbar->bar().show(BOX->pos() - m_capture.box.pos());
}

Vector2D COverlay::toGlobal(const Vector2D& local) const {
    return m_capture.box.pos() + local;
}
