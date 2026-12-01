#include "App.hpp"

#include "../annotation/Annotations.hpp"
#include "../annotation/BlurredScreens.hpp"
#include "../annotation/Tools.hpp"
#include "../helpers/Logger.hpp"
#include "../helpers/OS.hpp"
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
#include <ctime>
#include <format>
#include <iterator>
#include <print>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

static const std::vector<eToolbarAction> ACTIONS        = {TOOLBAR_ACTION_COPY, TOOLBAR_ACTION_SAVE, TOOLBAR_ACTION_COPY_AND_SAVE};
static const std::vector<eToolbarAction> STDOUT_ACTIONS = {TOOLBAR_ACTION_DONE};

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
        fail("Failed creating a backend");
        return 1;
    }

    m_capturer = makeUnique<CCapturer>(m_backend, m_options.cursor);
    m_capturer->m_events.done.listenStatic([this](const std::vector<SCapture>& captures) { onCaptured(captures); });

    // not right away, it might fail right away
    m_backend->addIdle([this] { m_capturer->start(); });

    m_backend->enterLoop();

    return m_exitCode;
}

void CApp::onCaptured(const std::vector<SCapture>& captures) {
    if (captures.empty()) {
        fail("Couldn't capture any outputs");
        return;
    }

    *m_captures   = captures;
    m_selection   = makeShared<CSelection>();
    m_annotations = makeShared<CAnnotations>();
    m_tools       = makeShared<CTools>(makeShared<CBlurredScreens>(m_captures));
    resetSelection();

    if (m_options.target) {
        finishTarget(*m_options.target);
        return;
    }

    for (const auto& c : *m_captures) {
        addOverlay(c);
    }

    for (const auto& o : m_overlays) {
        if (o->open())
            continue;

        fail("Couldn't open a layer. Does your compositor support layer-shell?");
        return;
    }
}

void CApp::finishTarget(const STarget& target) {
    const auto BOX = target.boxFor(m_backend->getOutputs(), *m_captures);
    if (!BOX) {
        fail(std::format("Couldn't take the screenshot: {}", BOX.error()));
        return;
    }

    m_selection->select(*BOX);
    finish(m_options.stdoutFD.isValid() ? TOOLBAR_ACTION_DONE : TOOLBAR_ACTION_COPY_AND_SAVE);
}

void CApp::addOverlay(const SCapture& capture) {
    const auto& AVAILABLE = m_options.stdoutFD.isValid() ? STDOUT_ACTIONS : ACTIONS;
    const auto  OVERLAY   = m_overlays.emplace_back(makeShared<COverlay>(m_backend, m_selection, m_annotations, m_tools, m_captures, capture, AVAILABLE));

    OVERLAY->m_events.cancelled.listenStatic([this] { cancel(); });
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
        cancel();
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
        fail(std::format("Couldn't create an image: {}", composed.error()));
        return;
    }

    Output::annotate(*composed, *m_annotations);

    // encoding takes a while, and the layers are only gone after a dispatch
    m_backend->addIdle([this] { m_overlays.clear(); });
    m_backend->addTimer(std::chrono::milliseconds(10), [this, action, composed = makeShared<Output::SComposition>(std::move(*composed))] {
        const auto RESULT = output(action, composed->image, composed->scale);
        notify(RESULT);
        quit(RESULT.errors.empty() ? 0 : 1);
    });
}

Output::SResult CApp::output(eToolbarAction action, SPixelBuffer& image, double scale) {
    Output::SResult result;

    const auto      ADD_ERROR = [&result](std::string&& error) {
        g_logger->log(LOG_ERR, "{}", error);
        result.errors.emplace_back(std::move(error));
    };

    Output::decorate(image, m_options.decorations, scale);
    Output::unpremultiply(image);

    const auto PNG = Output::encodePNG(image);
    if (!PNG) {
        ADD_ERROR(std::format("Couldn't encode the image: {}", PNG.error()));
        return result;
    }

    if (action == TOOLBAR_ACTION_COPY || action == TOOLBAR_ACTION_COPY_AND_SAVE) {
        if (const auto COPIED = Output::copyPNG(*PNG); COPIED)
            result.copied = true;
        else
            ADD_ERROR(std::format("Couldn't copy the image: {}", COPIED.error()));
    }

    if (action == TOOLBAR_ACTION_SAVE || action == TOOLBAR_ACTION_COPY_AND_SAVE) {
        const auto DIRECTORY = m_options.outputDir ? *m_options.outputDir : Output::defaultDirectory();
        const auto NAME      = Output::expandName(m_options.filename, std::time(nullptr));
        const auto SAVED     = DIRECTORY.and_then([&](const auto& dir) { return NAME.and_then([&](const auto& name) { return Output::save(*PNG, dir, name); }); });

        if (SAVED) {
            std::println("{}", SAVED->string());
            result.saved = *SAVED;
        } else
            ADD_ERROR(std::format("Couldn't save the image: {}", SAVED.error()));
    }

    if (action == TOOLBAR_ACTION_DONE) {
        if (const auto WRITTEN = OS::writeAll(m_options.stdoutFD.get(), *PNG); WRITTEN)
            result.written = true;
        else
            ADD_ERROR(std::format("Couldn't write the image to stdout: {}", WRITTEN.error()));
    }

    return result;
}

void CApp::cancel() {
    // whoever reads it has to know that there is nothing
    quit(m_options.stdoutFD.isValid() ? 1 : 0);
}

void CApp::fail(const std::string& error) {
    g_logger->log(LOG_CRIT, "{}", error);
    notify({.errors = {error}});

    if (m_backend)
        quit(1);
}

void CApp::notify(const Output::SResult& result) {
    if (!m_options.notify)
        return;

    if (const auto NOTIFIED = Output::notify(Output::notificationFor(result)); !NOTIFIED)
        g_logger->log(LOG_WARN, "Couldn't notify: {}", NOTIFIED.error());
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
