#include "ui/ScrollSteps.hpp"

#include <hyprtoolkit/core/Input.hpp>

#include <gtest/gtest.h>

using namespace Hyprtoolkit::Input;

static SAxisEvent wheel(int32_t value120) {
    return {.delta = value120 / 8.F, .value120 = value120, .source = AXIS_SOURCE_WHEEL};
}

static SAxisEvent finger(float delta) {
    return {.delta = delta, .source = AXIS_SOURCE_FINGER};
}

TEST(ScrollSteps, notches) {
    CScrollSteps steps;

    EXPECT_EQ(steps.add(wheel(-120)), 1);
    EXPECT_EQ(steps.add(wheel(240)), -2);
}

TEST(ScrollSteps, partsOfANotchAddUp) {
    CScrollSteps steps;

    for (int i = 0; i < 2; ++i) {
        EXPECT_EQ(steps.add(wheel(-30)), 0);
        EXPECT_EQ(steps.add(wheel(-30)), 0);
        EXPECT_EQ(steps.add(wheel(-30)), 0);
        EXPECT_EQ(steps.add(wheel(-30)), 1);
    }
}

TEST(ScrollSteps, theOtherWayStartsOver) {
    CScrollSteps steps;

    EXPECT_EQ(steps.add(wheel(-90)), 0);
    EXPECT_EQ(steps.add(wheel(120)), -1);
    EXPECT_EQ(steps.add(wheel(-90)), 0);
}

TEST(ScrollSteps, touchpads) {
    CScrollSteps steps;
    int          total = 0;

    for (int i = 0; i < 12; ++i) {
        total += steps.add(finger(-10));
    }

    EXPECT_EQ(total, 2);
}

TEST(ScrollSteps, horizontalIsIgnored) {
    CScrollSteps steps;

    EXPECT_EQ(steps.add({.axis = AXIS_AXIS_HORIZONTAL, .value120 = 120}), 0);
}
