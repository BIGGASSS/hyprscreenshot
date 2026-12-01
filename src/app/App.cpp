#include "App.hpp"

#include "../helpers/Logger.hpp"
#include "../ui/Overlay.hpp"

#include <hyprtoolkit/core/Backend.hpp>

using namespace Hyprtoolkit;

CApp::CApp()  = default;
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

    for (const auto& c : captures) {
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
    const auto OVERLAY = m_overlays.emplace_back(makeShared<COverlay>(capture));

    OVERLAY->m_events.cancelled.listenStatic([this] { quit(0); });
    OVERLAY->m_events.closed.listenStatic([this, weak = WP<COverlay>{OVERLAY}] {
        // not from its own handler
        m_backend->addIdle([this, weak] { removeOverlay(weak); });
    });
}

void CApp::removeOverlay(WP<COverlay> overlay) {
    if (std::erase_if(m_overlays, [&overlay](const auto& o) { return o == overlay; }) == 0)
        return;

    if (m_overlays.empty())
        quit(0);
}

void CApp::quit(int exitCode) {
    m_exitCode = exitCode;

    // not from a handler, whatever is calling us might get destroyed
    m_backend->addIdle([this] {
        m_overlays.clear();
        m_backend->destroy();
    });
}
