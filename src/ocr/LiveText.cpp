#include "LiveText.hpp"

#include "../annotation/Annotations.hpp"
#include "../capture/Capturer.hpp"
#include "../output/Annotate.hpp"
#include "../output/Compose.hpp"
#include "../selection/Selection.hpp"

#include <chrono>
#include <utility>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/core/Timer.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

// reading the pixels waits for the gpu, so not on every frame
constexpr auto DELAY = std::chrono::milliseconds(50);

OCR::CLiveText::CLiveText(SP<IBackend> backend, UP<IEngine>&& engine, SP<CSelection> selection, SP<CAnnotations> annotations, SP<std::vector<SCapture>> captures) :
    m_backend(backend), m_selection(selection), m_annotations(annotations), m_captures(captures), m_enabled(engine), m_recognizer(std::move(engine)) {
    backend->addFd(m_recognizer.fd(), [this] { onDone(); });

    m_listeners.selectionChanged   = m_selection->m_events.changed.listen([this] { onSelectionChanged(); });
    m_listeners.annotationsChanged = m_annotations->m_events.changed.listen([this](const CBox& region) {
        if (m_box && region.overlaps(*m_box))
            invalidate();
    });
}

OCR::CLiveText::~CLiveText() {
    if (m_timer)
        m_timer->cancel();

    if (const auto BACKEND = m_backend.lock())
        BACKEND->removeFd(m_recognizer.fd());
}

void OCR::CLiveText::setEngine(UP<IEngine>&& engine) {
    m_enabled = !!engine;
    m_recognizer.setEngine(std::move(engine));

    reset();

    if (m_box)
        invalidate();
}

const std::optional<OCR::CResult>& OCR::CLiveText::text() const {
    return m_text;
}

void OCR::CLiveText::whenCurrent(std::function<void(const CResult&)>&& fn) {
    m_whenCurrent = std::move(fn);
    callWhenCurrent();
}

void OCR::CLiveText::onSelectionChanged() {
    // might only have been a release
    if (m_selection->box() == m_box)
        return;

    m_box = m_selection->box();

    if (m_box)
        invalidate();
    else
        reset();
}

void OCR::CLiveText::reset() {
    m_state.clear();
    m_text.reset();
    m_whenCurrent = nullptr;
    m_events.changed.emit();
}

void OCR::CLiveText::invalidate() {
    if (!m_enabled)
        return;

    m_state.invalidate();
    schedule();
}

void OCR::CLiveText::schedule() {
    if (m_timer || !m_state.shouldStart())
        return;

    m_timer = m_backend->addTimer(DELAY, [this] {
        m_timer.reset();
        start();
    });
}

void OCR::CLiveText::start() {
    if (!m_state.shouldStart())
        return;

    m_state.start();

    auto img = image();
    if (img)
        m_recognizer.submit(std::move(*img));
    else
        finish(std::unexpected(img.error()));
}

void OCR::CLiveText::onDone() {
    if (auto result = m_recognizer.take(); result)
        finish(std::move(*result));
}

void OCR::CLiveText::finish(CResult&& result) {
    if (m_state.finish()) {
        m_text = std::move(result);
        m_events.changed.emit();
        callWhenCurrent();
    }

    schedule();
}

std::expected<OCR::SImage, std::string> OCR::CLiveText::image() const {
    auto composed = Output::compose(*m_box, *m_captures);
    if (!composed)
        return std::unexpected(composed.error());

    // nothing that's covered should be readable
    Output::annotate(*composed, *m_annotations);

    return SImage{.pixels = std::move(composed->image), .scale = composed->scale};
}

void OCR::CLiveText::callWhenCurrent() {
    if (!m_whenCurrent || !m_text || !m_state.current())
        return;

    std::exchange(m_whenCurrent, nullptr)(*m_text);
}
