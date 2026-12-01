#pragma once

#include "../helpers/Memory.hpp"
#include "../capture/Capturer.hpp"

#include <vector>

namespace Hyprtoolkit {
    class IBackend;
}

class CApp {
  public:
    CApp()  = default;
    ~CApp() = default;

    // returns the exit code
    int run();

  private:
    void                      onCaptured(const std::vector<SCapture>& captures);
    void                      quit(int exitCode);

    SP<Hyprtoolkit::IBackend> m_backend;
    UP<CCapturer>             m_capturer;

    int                       m_exitCode = 0;
};
