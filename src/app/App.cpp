#include "App.hpp"

#include "../helpers/Logger.hpp"

#include <hyprtoolkit/core/Backend.hpp>

using namespace Hyprtoolkit;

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
        g_logger->log(LOG_DEBUG, "Captured an output at {}x{}, {}x{}", c.box.x, c.box.y, c.box.w, c.box.h);
    }

    quit(0);
}

void CApp::quit(int exitCode) {
    m_exitCode = exitCode;

    // not from a handler, whatever is calling us might get destroyed
    m_backend->addIdle([this] { m_backend->destroy(); });
}
