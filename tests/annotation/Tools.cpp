#include "annotation/Tools.hpp"

#include <gtest/gtest.h>

TEST(Tools, stepWidth) {
    CTools tools{nullptr};
    tools.select(TOOL_LINE);
    tools.selectWidth(1);

    tools.stepWidth(-1);
    EXPECT_EQ(tools.selectedWidth(), 0);

    tools.stepWidth(2);
    EXPECT_EQ(tools.selectedWidth(), 2);

    // there's nothing past the ends
    tools.stepWidth(100);
    EXPECT_EQ(tools.selectedWidth(), CTools::WIDTHS.size() - 1);

    tools.stepWidth(-100);
    EXPECT_EQ(tools.selectedWidth(), 0);
}

TEST(Tools, stepWidthIsIgnoredWithoutOne) {
    CTools     tools{nullptr};
    const auto WIDTH = tools.selectedWidth();

    for (const auto& tool : {TOOL_POINTER, TOOL_COVER}) {
        tools.select(tool);
        tools.stepWidth(1);
        EXPECT_EQ(tools.selectedWidth(), WIDTH);
    }
}
