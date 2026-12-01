#include "Capturer.hpp"

#include "../helpers/Logger.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/core/Output.hpp>
#include <hyprtoolkit/core/Screencopy.hpp>

#include <algorithm>
#include <utility>

using namespace Hyprtoolkit;

CCapturer::CCapturer(SP<IBackend> backend, bool cursor) : m_backend(backend), m_cursor(cursor) {
    ;
}

void CCapturer::start() {
    for (const auto& o : m_backend->getOutputs()) {
        addOutput(o);
    }

    if (m_sessions.empty()) {
        emitDone();
        return;
    }

    const auto SESSIONS = m_sessions;
    for (const auto& s : SESSIONS) {
        if (!s->capture())
            finish(s);
    }
}

void CCapturer::addOutput(SP<IOutput> output) {
    if (output->logicalBox().empty()) {
        g_logger->log(LOG_ERR, "Skipping output {}: its position is not known", output->port());
        return;
    }

    const auto SESSION = m_backend->createScreencopySession(output, {.cursor = m_cursor});
    if (!SESSION) {
        g_logger->log(LOG_ERR, "Skipping output {}: can't create a screencopy session", output->port());
        return;
    }

    const auto WEAK = WP<IScreencopySession>{*SESSION};

    (*SESSION)->m_events.frame.listenStatic([this, output, WEAK](SP<IScreencopyFrame> frame) {
        m_captures.emplace_back(SCapture{.output = output, .frame = frame, .box = output->logicalBox()});
        finish(WEAK);
    });

    (*SESSION)->m_events.failed.listenStatic([this, output, WEAK](eScreencopyError) {
        g_logger->log(LOG_ERR, "Skipping output {}: capturing failed", output->port());
        finish(WEAK);
    });

    (*SESSION)->m_events.stopped.listenStatic([this, WEAK] { finish(WEAK); });

    m_sessions.emplace_back(*SESSION);
}

void CCapturer::finish(WP<IScreencopySession> session) {
    if (std::erase_if(m_sessions, [&session](const auto& s) { return s == session; }) == 0)
        return;

    if (m_sessions.empty())
        emitDone();
}

void CCapturer::emitDone() {
    // don't keep any, outputs can't be held on to once they're removed
    auto       captures = std::exchange(m_captures, {});
    const auto OUTPUTS  = m_backend->getOutputs();

    std::erase_if(captures, [&OUTPUTS](const auto& c) { return !std::ranges::contains(OUTPUTS, c.output); });

    m_events.done.emit(captures);
}
