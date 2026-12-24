#pragma once

#include "../helpers/Memory.hpp"

#include <vector>

#include <hyprutils/math/Box.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class CTimer;
    class IBackend;
    class IOutput;
    class IScreencopyFrame;
    class IScreencopySession;
}

struct SCapture {
    SP<Hyprtoolkit::IOutput>          output;
    SP<Hyprtoolkit::IScreencopyFrame> frame;

    // in the layout of all outputs, logical
    Hyprutils::Math::CBox box;
};

// captures each requested output once
class CCapturer {
  public:
    CCapturer(SP<Hyprtoolkit::IBackend> backend, bool cursor);
    ~CCapturer();

    void start(const std::vector<SP<Hyprtoolkit::IOutput>>& outputs);

    struct {
        // every output is done. The ones that failed are left out
        Hyprutils::Signal::CSignalT<std::vector<SCapture>> done;
    } m_events;

  private:
    void                                             addOutput(SP<Hyprtoolkit::IOutput> output);
    void                                             finish(WP<Hyprtoolkit::IScreencopySession> session);
    void                                             emitDone();

    SP<Hyprtoolkit::IBackend>                        m_backend;
    ASP<Hyprtoolkit::CTimer>                         m_timeout;
    bool                                             m_cursor = false;
    std::vector<SP<Hyprtoolkit::IScreencopySession>> m_sessions;
    std::vector<SCapture>                            m_captures;
};
