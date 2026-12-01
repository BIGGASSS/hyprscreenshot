#pragma once

#include "../helpers/Memory.hpp"
#include "../capture/Capturer.hpp"

#include <vector>

namespace Hyprtoolkit {
    class IBackend;
}

class COverlay;

class CApp {
  public:
    CApp();
    ~CApp();

    // returns the exit code
    int run();

  private:
    void                      onCaptured(const std::vector<SCapture>& captures);
    void                      addOverlay(const SCapture& capture);
    void                      removeOverlay(WP<COverlay> overlay);
    void                      quit(int exitCode);

    SP<Hyprtoolkit::IBackend> m_backend;
    UP<CCapturer>             m_capturer;
    std::vector<SP<COverlay>> m_overlays;

    int                       m_exitCode = 0;
};
