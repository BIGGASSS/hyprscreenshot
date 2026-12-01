#include "ui/ToolbarPlacement.hpp"

#include <gtest/gtest.h>

using namespace Hyprutils::Math;

static const CBox     LEFT_SCREEN  = {0, 0, 1000, 1000};
static const CBox     RIGHT_SCREEN = {1000, 200, 1000, 500};
static const Vector2D SIZE         = {200, 40};

static void           expectPlaced(const CBox& selection, const Vector2D& pos) {
    const auto BOX = UI::placeToolbar(selection, {LEFT_SCREEN, RIGHT_SCREEN}, SIZE);

    ASSERT_TRUE(BOX);
    EXPECT_EQ(BOX->pos(), pos) << BOX->x << " " << BOX->y;
    EXPECT_EQ(BOX->size(), SIZE);
}

TEST(ToolbarPlacement, below) {
    expectPlaced({100, 100, 500, 500}, {400, 610});
}

TEST(ToolbarPlacement, narrowSelectionStaysOnScreen) {
    expectPlaced({10, 100, 50, 50}, {0, 160});
}

TEST(ToolbarPlacement, nextToIfThereIsNoSpaceBelow) {
    expectPlaced({100, 500, 500, 490}, {610, 950});
}

TEST(ToolbarPlacement, nextToAShortSelectionStaysOnScreen) {
    expectPlaced({100, 995, 500, 5}, {610, 960});
}

TEST(ToolbarPlacement, insideIfThereIsNoSpaceOutside) {
    expectPlaced({100, 100, 890, 890}, {780, 940});
    expectPlaced(LEFT_SCREEN, {790, 950});
}

TEST(ToolbarPlacement, spanningIsOnTheScreenWithTheCorner) {
    expectPlaced({500, 300, 1000, 100}, {1300, 410});

    // no corner there, so the closest one
    expectPlaced({500, 300, 1000, 600}, {1510, 660});
}

TEST(ToolbarPlacement, touchingAnotherScreenIsNotOnIt) {
    expectPlaced({500, 300, 500, 100}, {800, 410});
}

TEST(ToolbarPlacement, notOnAnyScreen) {
    EXPECT_FALSE(UI::placeToolbar({1500, 800, 100, 100}, {LEFT_SCREEN, RIGHT_SCREEN}, SIZE));
}
