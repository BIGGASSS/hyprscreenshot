#include "App.hpp"

#include "../annotation/Annotations.hpp"
#include "../annotation/Tools.hpp"
#include "../helpers/Logger.hpp"
#include "../output/Annotate.hpp"
#include "../output/Cairo.hpp"
#include "../output/Clipboard.hpp"
#include "../output/Compose.hpp"
#include "../output/File.hpp"
#include "../output/PNG.hpp"
#include "../selection/Selection.hpp"
#include "../ui/Overlay.hpp"

#include <hyprtoolkit/core/Backend.hpp>

#include <algorithm>
#include <chrono>
#include <iterator>
#include <print>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

CApp::CApp(SAppOptions&& options) : m_options(std::move(options)) {
    ;
}

CApp::~CApp() = default;

int CApp::run() {
    auto data           = IBackend::SBackendCreationData();
    data.pLogConnection = makeShared<Hyprutils::CLI::CLoggerConnection>(*g_logger);
    data.pLogConnection->setName("hyprtoolkit");

    m_backend = IBackend::createWithData(data);
    if (!m_backend) {
        g_logger->log(LOG_CRIT, "Failed creating a backend");
        return 1;
    }

    m_capturer = makeUnique<CCapturer>(m_backend);
    m_capturer->m_events.done.listenStatic([this](const std::vector<SCapture>& captures) { onCaptured(captures); });

    // not right away, it might fail right away
    m_backend->addIdle([this] { m_capturer->start(); });

    m_backend->enterLoop();

    return m_exitCode;
}

void CApp::onCaptured(const std::vector<SCapture>& captures) {
    if (captures.empty()) {
        g_logger->log(LOG_CRIT, "Couldn't capture any outputs");
        quit(1);
        return;
    }

    *m_captures   = captures;
    m_selection   = makeShared<CSelection>();
    m_annotations = makeShared<CAnnotations>();
    m_tools       = makeShared<CTools>();
    resetSelection();

    for (const auto& c : *m_captures) {
        addOverlay(c);
    }

    for (const auto& o : m_overlays) {
        if (o->open())
            continue;

        g_logger->log(LOG_CRIT, "Couldn't open a layer. Does your compositor support layer-shell?");
        quit(1);
        return;
    }
}

void CApp::addOverlay(const SCapture& capture) {
    const auto OVERLAY = m_overlays.emplace_back(makeShared<COverlay>(m_backend, m_selection, m_annotations, m_tools, m_captures, capture));

    OVERLAY->m_events.cancelled.listenStatic([this] { quit(0); });
    OVERLAY->m_events.action.listenStatic([this](eToolbarAction action) { finish(action); });
    OVERLAY->m_events.closed.listenStatic([this, weak = WP<COverlay>{OVERLAY}] {
        // not from its own handler
        m_backend->addIdle([this, weak] { removeOverlay(weak); });
    });
}

void CApp::removeOverlay(WP<COverlay> overlay) {
    const auto OVERLAY = overlay.lock();
    if (!OVERLAY)
        return;

    std::erase_if(*m_captures, [&OVERLAY](const auto& c) { return c.output == OVERLAY->output(); });
    std::erase(m_overlays, OVERLAY);

    resetSelection();

    if (m_overlays.empty())
        quit(0);
}

void CApp::resetSelection() {
    std::vector<CBox> screens;
    std::ranges::transform(*m_captures, std::back_inserter(screens), &SCapture::box);
    m_selection->setScreens(std::move(screens));

    // there's nothing to switch back with
    m_tools->select(TOOL_POINTER);
}

void CApp::finish(eToolbarAction action) {
    if (m_finishing || !m_selection->box())
        return;

    m_finishing = true;

    auto composed = Output::compose(*m_selection->box(), *m_captures);
    if (!composed) {
        g_logger->log(LOG_CRIT, "Couldn't create an image: {}", composed.error());
        quit(1);
        return;
    }

    Output::annotate(*composed, m_annotations->strokes());

    // encoding takes a while, and the layers are only gone after a dispatch
    m_backend->addIdle([this] { m_overlays.clear(); });
    m_backend->addTimer(std::chrono::milliseconds(10),
                        [this, action, composed = makeShared<Output::SComposition>(std::move(*composed))] { quit(output(action, composed->image, composed->scale) ? 0 : 1); });
}

bool CApp::output(eToolbarAction action, SPixelBuffer& image, double scale) {
    Output::decorate(image, m_options.decorations, scale);
    Output::unpremultiply(image);

    const auto PNG = Output::encodePNG(image);
    if (!PNG) {
        g_logger->log(LOG_CRIT, "Couldn't encode the image: {}", PNG.error());
        return false;
    }

    bool success = true;

    if (action != TOOLBAR_ACTION_SAVE) {
        if (const auto COPIED = Output::copyPNG(*PNG); !COPIED) {
            g_logger->log(LOG_ERR, "Couldn't copy the image: {}", COPIED.error());
            success = false;
        }
    }

    if (action != TOOLBAR_ACTION_COPY) {
        const auto DIRECTORY = m_options.outputDir ? *m_options.outputDir : Output::defaultDirectory();
        const auto SAVED     = DIRECTORY.and_then([&PNG](const auto& dir) { return Output::save(*PNG, dir); });

        if (SAVED)
            std::println("{}", SAVED->string());
        else {
            g_logger->log(LOG_ERR, "Couldn't save the image: {}", SAVED.error());
            success = false;
        }
    }

    return success;
}

void CApp::quit(int exitCode) {
    m_exitCode = exitCode;

    // not from a handler, whatever is calling us might get destroyed
    m_backend->addIdle([this] {
        m_overlays.clear();
        m_captures->clear();
        m_backend->destroy();
    });
}
