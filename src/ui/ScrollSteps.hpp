#pragma once

namespace Hyprtoolkit::Input {
    struct SAxisEvent;
}

// turns vertical scrolling into whole steps
class CScrollSteps {
  public:
    CScrollSteps()  = default;
    ~CScrollSteps() = default;

    // up is positive
    int add(const Hyprtoolkit::Input::SAxisEvent& event);

  private:
    // what's not a whole step yet, in the direction of the events
    double m_rest = 0;
};
