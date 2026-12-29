#include "Overlay.hpp"
#include "Canvas.hpp"
#include "OCRBox.hpp"
#include "StyleBar.hpp"
#include "SelectionView.hpp"
#include "SettingsButton.hpp"
#include "SettingsPopup.hpp"
#include "SizeLabel.hpp"
#include "ToolsBar.hpp"

#include "../annotation/Annotation.hpp"
#include "../annotation/Annotations.hpp"
#include "../annotation/DrawTarget.hpp"
#include "../annotation/Tools.hpp"
#include "../app/Settings.hpp"
#include "../ocr/LiveText.hpp"
#include "../output/Geometry.hpp"
#include "../selection/Selection.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/core/Output.hpp>
#include <hyprtoolkit/core/Screencopy.hpp>
#include <hyprtoolkit/element/Canvas.hpp>
#include <hyprtoolkit/element/Image.hpp>
#include <hyprtoolkit/window/Window.hpp>

#include <algorithm>
#include <optional>

#include <xkbcommon/xkbcommon-keysyms.h>
#include <xkbcommon/xkbcommon.h>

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

static std::optional<size_t> toolIndexFor(uint32_t key) {
    if (key >= XKB_KEY_1 && key <= XKB_KEY_9)
        return key - XKB_KEY_1;

    if (key >= XKB_KEY_KP_1 && key <= XKB_KEY_KP_9)
        return key - XKB_KEY_KP_1;

    return std::nullopt;
}

COverlay::COverlay(SP<IBackend> backend, SP<CSelection> selection, SP<CAnnotations> annotations, SP<CTools> tools, SP<std::vector<SCapture>> captures, const SCapture& capture,
                   const std::vector<eToolbarAction>& actions, SP<CSettings> settings, SP<OCR::CLiveText> liveText) :
    m_backend(backend), m_selection(selection), m_annotations(annotations), m_tools(tools), m_captures(captures), m_capture(capture), m_actions(actions), m_settings(settings),
    m_liveText(liveText) {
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
                   ->draw([annotations, screen = m_capture.box](Hyprgraphics::CPixelBuffer& buffer, const SCanvasDrawDetails& details) {
                       const auto CAIRO  = UI::cairoForCanvas(buffer, details);
                       const auto REGION = details.region.copy().scale(1.F / details.scale).translate(screen.pos());
                       cairo_translate(CAIRO.get(), -screen.x, -screen.y);
                       annotations->draw({.cairo = CAIRO.get(), .region = REGION, .channels = CHANNELS_BGRA});
                   })
                   ->commence();

    // it's as big as the screen, so only if it's needed
    m_canvas->setVisible(false);

    m_window->m_rootElement->addChild(m_image);
    m_window->m_rootElement->addChild(m_canvas);

    m_selectionView = makeUnique<CSelectionView>(backend, m_window->m_rootElement, m_capture.box);
    m_toolbar       = makeUnique<CToolbar>(backend, m_window->m_rootElement, m_actions);

    m_toolsBar       = makeUnique<CToolsBar>(backend, m_window->m_rootElement, m_tools);
    m_styleBar       = makeUnique<CStyleBar>(backend, m_window->m_rootElement, m_tools);
    m_sizeLabel      = makeUnique<CSizeLabel>(backend, m_window->m_rootElement);
    m_settingsButton = makeUnique<CSettingsButton>(backend, m_window->m_rootElement);

    initInput();

    m_listeners.action             = m_toolbar->m_events.action.forward(m_events.action);
    m_listeners.annotationsChanged = m_annotations->m_events.changed.listen([this](const CBox& region) { redrawAnnotations(region); });
    m_listeners.selectionChanged   = m_selection->m_events.changed.listen([this] { update(); });
    m_listeners.settingsClicked    = m_settingsButton->m_events.clicked.listen([this] { m_settings->setShown(!m_settings->shown()); });
    m_listeners.settingsChanged    = m_settings->m_events.changed.listen([this] { updateBars(); });
    m_listeners.toolsChanged       = m_tools->m_events.changed.listen([this] {
        closeSettings();
        updateBars();
    });
    m_listeners.layerClosed        = m_window->m_events.layerClosed.listen([this] { m_events.closed.emit(); });
    m_listeners.outputRemoved      = m_capture.output->m_events.removed.listen([this] { m_events.closed.emit(); });

    if (m_liveText) {
        m_ocrBox = makeUnique<COCRBox>(backend, m_window->m_rootElement);

        m_listeners.copyText    = m_ocrBox->m_events.copy.forward(m_events.copyText);
        m_listeners.textChanged = m_liveText->m_events.changed.listen([this] { updateBars(); });
    }

    // the last one, it's above everything else
    m_settingsPopup = makeUnique<CSettingsPopup>(backend, m_window->m_rootElement, m_settings, !!m_liveText);
}

COverlay::~COverlay() {
    if (m_window)
        m_window->close();
}

void COverlay::initInput() {
    m_listeners.key = m_window->m_events.keyboardKey.listen([this](const Input::SKeyboardKeyEvent& event) {
        if (event.down)
            onKey(event);
        else
            m_selection->setCarried(false); // we aren't told which key it was
    });

    m_image->setReceivesMouse(true);
    m_image->setPointerShape(HT_POINTER_CROSSHAIR);

    m_image->setMouseButton2([this](const Input::SMouseButtonEvent& event) {
        if (event.button == Input::MOUSE_BUTTON_RIGHT && event.down)
            onRightPress(toGlobal(event.local));

        if (event.button != Input::MOUSE_BUTTON_LEFT)
            return;

        if (event.down)
            onPress(toGlobal(event.local));
        else
            onRelease();
    });

    m_image->setMouseMove([this](const Vector2D& local) { onMouseMove(toGlobal(local)); });

    m_image->setMouseAxis2([this](const Input::SAxisEvent& event) { m_tools->stepWidth(m_scrollSteps.add(event)); });

    // the release might never reach us
    m_image->setMouseLeave([this] { onRelease(); });
}

void COverlay::onKey(const Input::SKeyboardKeyEvent& event) {
    // caps lock, too
    const auto KEY   = xkb_keysym_to_lower(event.xkbKeysym);
    const bool SHIFT = event.modMask & Input::HT_MODIFIER_SHIFT;

    if ((event.modMask & Input::HT_MODIFIER_CTRL) && onShortcut(KEY, SHIFT))
        return;

    switch (KEY) {
        case XKB_KEY_Escape:
            if (closeSettings())
                break;

            // not right away, it would be a shame to lose what was drawn
            if (m_tools->selected() != TOOL_POINTER)
                m_tools->select(TOOL_POINTER);
            else
                m_events.cancelled.emit();
            break;
        case XKB_KEY_Return:
        case XKB_KEY_KP_Enter: triggerAction(m_actions.back()); break;
        case XKB_KEY_space: m_selection->setCarried(true); break;
        case XKB_KEY_Left: onArrow({-1, 0}, SHIFT); break;
        case XKB_KEY_Right: onArrow({1, 0}, SHIFT); break;
        case XKB_KEY_Up: onArrow({0, -1}, SHIFT); break;
        case XKB_KEY_Down: onArrow({0, 1}, SHIFT); break;
        default:
            // some layouts need shift for these
            if (const auto INDEX = toolIndexFor(KEY); INDEX && barsVisible())
                m_toolsBar->select(*INDEX);
            break;
    }
}

bool COverlay::onShortcut(uint32_t key, bool shift) {
    switch (key) {
        case XKB_KEY_a: m_selection->selectScreen(m_capture.box.middle()); return true;
        case XKB_KEY_c: triggerAction(TOOLBAR_ACTION_COPY); return true;
        case XKB_KEY_s: triggerAction(TOOLBAR_ACTION_SAVE); return true;
        case XKB_KEY_z:
            if (shift)
                m_annotations->redo();
            else
                m_annotations->undo();
            return true;
        case XKB_KEY_y: m_annotations->redo(); return true;
        default: return false;
    }
}

void COverlay::triggerAction(eToolbarAction action) {
    if (barsVisible() && std::ranges::contains(m_actions, action))
        m_events.action.emit(action);
}

bool COverlay::barsVisible() const {
    return m_selection->box() && !m_selection->dragging();
}

void COverlay::onArrow(const Vector2D& direction, bool resize) {
    if (!m_selection->box())
        return;

    const auto GEOMETRY = Output::geometryOf(*m_selection->box(), *m_captures);
    if (!GEOMETRY)
        return;

    m_selection->adjust(GEOMETRY->nudged(resize ? Vector2D{} : direction, direction));
}

void COverlay::onPress(const Vector2D& pos) {
    if (closeSettings())
        return;

    if (auto annotation = m_tools->annotate(pos); annotation)
        m_annotations->begin(std::move(annotation), pos);
    else if (!startsNewSelection(pos) || !UI::isNextTo(pos, m_toolbars))
        m_selection->press(pos);
}

bool COverlay::startsNewSelection(const Vector2D& pos) const {
    return m_selection->edgesAt(pos) == HT_RESIZE_EDGE_NONE && !m_selection->movableAt(pos);
}

// whatever was pressed, the tool might have changed
void COverlay::onRelease() {
    m_annotations->end();
    m_selection->release();
}

void COverlay::onRightPress(const Vector2D& pos) {
    if (closeSettings() || m_annotations->cancel() || m_selection->cancel())
        return;

    // with another tool, there would be nothing to switch back with
    if (m_tools->selected() != TOOL_POINTER)
        return;

    m_selection->clear();
    m_image->setPointerShape(shapeAt(pos));
}

void COverlay::onMouseMove(const Vector2D& pos) {
    const bool CONSTRAINED = m_backend->currentModifiers() & Input::HT_MODIFIER_SHIFT;

    m_annotations->move(pos, CONSTRAINED);
    m_selection->move(pos, CONSTRAINED);

    if (!m_selection->dragging())
        m_image->setPointerShape(shapeAt(pos));
}

ePointerShape COverlay::shapeAt(const Vector2D& pos) const {
    if (m_tools->selected() != TOOL_POINTER)
        return HT_POINTER_CROSSHAIR;

    return m_selection->movableAt(pos) ? HT_POINTER_MOVE : shapeFor(m_selection->edgesAt(pos));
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

    if (!barsVisible())
        closeSettings();

    updateBars();
}

void COverlay::redrawAnnotations(const CBox& region) {
    if (!region.overlaps(m_capture.box))
        return;

    m_canvas->setVisible(true);
    m_canvas->redraw(region.copy().translate(-m_capture.box.pos()));
}

void COverlay::updateBars() {
    std::vector<CBox> occupied;

    const bool        VISIBLE = barsVisible();

    // it doesn't move away from the others
    updateSettings(occupied);

    placeBar(m_toolbar->bar(), UI::TOOLBAR_SIDE_BOTTOM, VISIBLE, occupied);
    placeBar(m_toolsBar->bar(), UI::TOOLBAR_SIDE_RIGHT, VISIBLE, occupied);
    placeBar(m_styleBar->bar(), UI::TOOLBAR_SIDE_TOP, VISIBLE && m_tools->usesColor(), occupied);

    m_toolbars = occupied;

    updateSizeLabel(occupied);
    updateOCRBox(occupied);
}

void COverlay::updateSettings(std::vector<CBox>& occupied) {
    auto&      button = m_settingsButton->bar();
    const auto BOX    = barsVisible() ? UI::placeInCorner(*m_selection->box(), m_selection->screens(), button.size()) : std::nullopt;

    showBar(button, BOX, occupied);

    m_settingsButton->setSelected(m_settings->shown());

    auto& popup = m_settingsPopup->bar();

    if (!m_settings->shown() || !BOX || !m_capture.box.containsPoint(BOX->pos())) {
        popup.hide();
        return;
    }

    m_settingsPopup->prepare();

    // it doesn't stay for long, so nothing has to make space for it
    popup.show(UI::placeAbove(*BOX, m_capture.box, popup.size()).pos() - m_capture.box.pos());
}

bool COverlay::closeSettings() {
    const bool SHOWN = m_settings->shown();
    m_settings->setShown(false);
    return SHOWN;
}

void COverlay::updateSizeLabel(std::vector<CBox>& occupied) {
    const auto GEOMETRY = m_selection->box() ? Output::geometryOf(*m_selection->box(), *m_captures) : std::nullopt;

    if (GEOMETRY)
        m_sizeLabel->setSize(GEOMETRY->pixels.size());

    placeBar(m_sizeLabel->bar(), UI::TOOLBAR_SIDE_TOP_LEFT, GEOMETRY.has_value(), occupied);
}

void COverlay::updateOCRBox(std::vector<CBox>& occupied) {
    if (!m_ocrBox)
        return;

    auto&       bar = m_ocrBox->bar();
    const auto& BOX = m_selection->box();

    if (!BOX || !m_liveText->text()) {
        bar.hide();
        return;
    }

    m_ocrBox->setText(*m_liveText->text());
    m_ocrBox->setCompact(false);

    auto placed = UI::placeOutside(UI::TOOLBAR_SIDE_LEFT, *BOX, m_selection->screens(), bar.size(), occupied);

    // what it says can be seen below it
    if (!placed && barsVisible() && m_ocrBox->copyable()) {
        m_ocrBox->setCompact(true);
        placed = UI::placeToolbar(UI::TOOLBAR_SIDE_LEFT, *BOX, m_selection->screens(), bar.size(), occupied);
    }

    showBar(bar, placed, occupied);

    if (placed && barsVisible())
        m_toolbars.emplace_back(*placed);
}

void COverlay::placeBar(CFloatingBar& bar, UI::eToolbarSide side, bool visible, std::vector<CBox>& occupied) {
    const auto BOX = visible ? UI::placeToolbar(side, *m_selection->box(), m_selection->screens(), bar.size(), occupied) : std::nullopt;
    showBar(bar, BOX, occupied);
}

void COverlay::showBar(CFloatingBar& bar, const std::optional<CBox>& box, std::vector<CBox>& occupied) {
    if (!box) {
        bar.hide();
        return;
    }

    occupied.emplace_back(*box);

    if (m_capture.box.containsPoint(box->pos()))
        bar.show(box->pos() - m_capture.box.pos());
    else
        bar.hide();
}

Vector2D COverlay::toGlobal(const Vector2D& local) const {
    return m_capture.box.pos() + local;
}
