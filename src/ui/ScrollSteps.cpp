#include "ScrollSteps.hpp"

#include "../helpers/Memory.hpp"

#include <cmath>

#include <hyprtoolkit/core/Input.hpp>

using namespace Hyprtoolkit;

constexpr double VALUE_PER_STEP = 120;

// touchpads don't have notches. Few enough for a swipe not to be a lot of steps
constexpr double VALUE_PER_DELTA = 2;

int              CScrollSteps::add(const Input::SAxisEvent& event) {
    if (event.axis != Input::AXIS_AXIS_VERTICAL)
        return 0;

    const double VALUE = event.value120 != 0 ? event.value120 : event.delta * VALUE_PER_DELTA;

    // the other way starts over
    if (VALUE * m_rest < 0)
        m_rest = 0;

    m_rest += VALUE;

    const double STEPS = std::trunc(m_rest / VALUE_PER_STEP);
    m_rest -= STEPS * VALUE_PER_STEP;

    return -sc<int>(STEPS);
}
