#include "ui/ToolbarPlacement.hpp"

#include <gtest/gtest.h>

#include <algorithm>

using namespace Hyprutils::Math;

static const CBox     LEFT_SCREEN  = {0, 0, 1000, 1000};
static const CBox     RIGHT_SCREEN = {1000, 200, 1000, 500};
static const Vector2D SIZE         = {200, 40};
static const Vector2D LABEL_SIZE   = {80, 30};
static const Vector2D TOOLS_SIZE   = {40, 70};

// how big they really are
static const Vector2D ALL_TOOLS_SIZE = {42, 330};
static const Vector2D STYLE_SIZE     = {330, 42};
static const Vector2D TEXT_SIZE      = {300, 200};
static const Vector2D BUTTON_SIZE    = {42, 42};

static void           expectPlaced(const CBox& selection, const Vector2D& pos, UI::eToolbarSide side = UI::TOOLBAR_SIDE_BOTTOM, const Vector2D& size = SIZE,
                                   const std::vector<CBox>& occupied = {}) {
    const auto BOX = UI::placeToolbar(side, selection, {LEFT_SCREEN, RIGHT_SCREEN}, size, occupied);

    ASSERT_TRUE(BOX);
    EXPECT_EQ(BOX->pos(), pos) << BOX->x << " " << BOX->y;
    EXPECT_EQ(BOX->size(), size);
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
    EXPECT_FALSE(UI::placeToolbar(UI::TOOLBAR_SIDE_BOTTOM, {1500, 800, 100, 100}, {LEFT_SCREEN, RIGHT_SCREEN}, SIZE));
}

TEST(ToolbarPlacement, right) {
    expectPlaced({100, 100, 500, 500}, {610, 100}, UI::TOOLBAR_SIDE_RIGHT, TOOLS_SIZE);

    // inside
    expectPlaced({100, 100, 890, 500}, {940, 110}, UI::TOOLBAR_SIDE_RIGHT, TOOLS_SIZE);
    expectPlaced(LEFT_SCREEN, {950, 10}, UI::TOOLBAR_SIDE_RIGHT, TOOLS_SIZE);

    // stays on the screen
    expectPlaced({100, 980, 500, 10}, {610, 930}, UI::TOOLBAR_SIDE_RIGHT, TOOLS_SIZE);
}

TEST(ToolbarPlacement, top) {
    expectPlaced({100, 100, 500, 500}, {400, 50}, UI::TOOLBAR_SIDE_TOP);

    // inside
    expectPlaced({100, 20, 500, 500}, {390, 30}, UI::TOOLBAR_SIDE_TOP);
}

TEST(ToolbarPlacement, spanningTopIsOnTheScreenWithTheTopCorner) {
    expectPlaced({500, 300, 1000, 600}, {1300, 250}, UI::TOOLBAR_SIDE_TOP);
    expectPlaced({500, 300, 1000, 600}, {1510, 300}, UI::TOOLBAR_SIDE_RIGHT, TOOLS_SIZE);
}

// places all of them, and checks that they're fine together
static void expectNoOverlaps(const CBox& selection) {
    const std::vector<CBox>                                  SCREENS = {LEFT_SCREEN, RIGHT_SCREEN};
    const std::vector<std::pair<UI::eToolbarSide, Vector2D>> BARS    = {
        {UI::TOOLBAR_SIDE_BOTTOM, SIZE}, {UI::TOOLBAR_SIDE_RIGHT, ALL_TOOLS_SIZE}, {UI::TOOLBAR_SIDE_TOP, STYLE_SIZE}, {UI::TOOLBAR_SIDE_TOP_LEFT, LABEL_SIZE}};

    const auto CORNER = UI::placeInCorner(selection, SCREENS, BUTTON_SIZE);
    ASSERT_TRUE(CORNER);

    std::vector<CBox> placed = {*CORNER};

    for (const auto& [side, size] : BARS) {
        const auto BOX = UI::placeToolbar(side, selection, SCREENS, size, placed);
        ASSERT_TRUE(BOX);

        for (const auto& p : placed) {
            EXPECT_FALSE(p.overlaps(*BOX)) << selection.x << " " << selection.y << " " << selection.w << " " << selection.h << ": " << side;
        }

        EXPECT_TRUE(std::ranges::any_of(SCREENS, [&BOX](const auto& s) { return s.intersection(*BOX) == *BOX; }));
        placed.emplace_back(*BOX);
    }
}

TEST(ToolbarPlacement, neverOverlapEachOther) {
    expectNoOverlaps(LEFT_SCREEN);
    expectNoOverlaps(RIGHT_SCREEN);

    for (double x = 0; x < 2000; x += 45) {
        for (double y = 200; y < 700; y += 45) {
            for (const auto& size : std::vector<Vector2D>{{1, 1}, {50, 20}, {20, 300}, {900, 30}, {500, 450}}) {
                const auto VISIBLE = CBox{{x, y}, size}.intersection({0, 0, 2000, 1000});
                expectNoOverlaps(VISIBLE);
            }
        }
    }
}

TEST(ToolbarPlacement, insideMovesToTheClosestFreeSpace) {
    // the colors on a whole screen, to the left of the tools
    expectPlaced(LEFT_SCREEN, {740, 10}, UI::TOOLBAR_SIDE_TOP, SIZE, {{950, 10, 40, 70}});
}

TEST(ToolbarPlacement, topLeft) {
    expectPlaced({100, 100, 500, 500}, {100, 60}, UI::TOOLBAR_SIDE_TOP_LEFT, LABEL_SIZE);

    // inside
    expectPlaced({100, 20, 500, 500}, {110, 30}, UI::TOOLBAR_SIDE_TOP_LEFT, LABEL_SIZE);
    expectPlaced(LEFT_SCREEN, {10, 10}, UI::TOOLBAR_SIDE_TOP_LEFT, LABEL_SIZE);

    // stays on the screen
    expectPlaced({980, 100, 10, 500}, {920, 60}, UI::TOOLBAR_SIDE_TOP_LEFT, LABEL_SIZE);

    // on the screen with its corner
    expectPlaced({500, 300, 1000, 100}, {500, 260}, UI::TOOLBAR_SIDE_TOP_LEFT, LABEL_SIZE);
}

TEST(ToolbarPlacement, left) {
    expectPlaced({400, 100, 500, 500}, {340, 100}, UI::TOOLBAR_SIDE_LEFT, {50, 50});

    // on the right
    expectPlaced({20, 100, 500, 500}, {530, 100}, UI::TOOLBAR_SIDE_LEFT, {50, 50});

    // inside
    expectPlaced(LEFT_SCREEN, {10, 10}, UI::TOOLBAR_SIDE_LEFT, {50, 50});
    expectPlaced(LEFT_SCREEN, {10, 50}, UI::TOOLBAR_SIDE_LEFT, {50, 50}, {{10, 10, 80, 30}});

    // on the screen with its corner
    expectPlaced({500, 300, 1000, 100}, {440, 300}, UI::TOOLBAR_SIDE_LEFT, {50, 50});
}

static void expectOutside(const CBox& selection, const std::optional<Vector2D>& pos, const std::vector<CBox>& occupied = {}) {
    const auto BOX = UI::placeOutside(UI::TOOLBAR_SIDE_LEFT, selection, {LEFT_SCREEN, RIGHT_SCREEN}, TEXT_SIZE, occupied);

    ASSERT_EQ(BOX.has_value(), pos.has_value());
    if (!BOX)
        return;

    EXPECT_EQ(*BOX, (CBox{*pos, TEXT_SIZE})) << BOX->x << " " << BOX->y;
}

TEST(ToolbarPlacement, outside) {
    expectOutside({400, 100, 100, 500}, Vector2D{90, 100});

    // stays on the screen
    expectOutside({400, 900, 100, 90}, Vector2D{90, 800});

    // on the right, next to the tools
    expectOutside({100, 100, 100, 500}, Vector2D{262, 100}, {{210, 100, 42, 330}});

    // a toolbar that sticks out below
    expectOutside({400, 100, 50, 50}, Vector2D{90, 100}, {{400, 160, 200, 40}});
    expectOutside({400, 100, 50, 50}, Vector2D{40, 100}, {{350, 160, 200, 40}});
}

TEST(ToolbarPlacement, outsideWithoutSpace) {
    expectOutside(LEFT_SCREEN, std::nullopt);
    expectOutside({100, 100, 800, 500}, std::nullopt);
    expectOutside({1500, 800, 100, 100}, std::nullopt);

    // only there if it would be on the tools
    expectOutside({100, 0, 590, 1000}, std::nullopt, {{700, 0, 42, 1000}});
}

static void expectInCorner(const CBox& selection, const Vector2D& pos) {
    const auto BOX = UI::placeInCorner(selection, {LEFT_SCREEN, RIGHT_SCREEN}, BUTTON_SIZE);

    ASSERT_TRUE(BOX);
    EXPECT_EQ(*BOX, (CBox{pos, BUTTON_SIZE})) << BOX->x << " " << BOX->y;
}

TEST(ToolbarPlacement, inCorner) {
    expectInCorner({100, 100, 50, 50}, {948, 948});
    expectInCorner(LEFT_SCREEN, {948, 948});
    expectInCorner(RIGHT_SCREEN, {1948, 648});

    // on the screen with its end
    expectInCorner({500, 300, 1000, 100}, {1948, 648});

    EXPECT_FALSE(UI::placeInCorner({1500, 800, 100, 100}, {LEFT_SCREEN, RIGHT_SCREEN}, BUTTON_SIZE));
}

TEST(ToolbarPlacement, above) {
    EXPECT_EQ(UI::placeAbove({948, 948, 42, 42}, LEFT_SCREEN, {200, 300}), CBox(790, 638, 200, 300));

    // stays on the screen
    EXPECT_EQ(UI::placeAbove({1010, 210, 42, 42}, RIGHT_SCREEN, {200, 300}), CBox(1000, 200, 200, 300));
}

TEST(ToolbarPlacement, isNextTo) {
    const std::vector<CBox> TOOLBARS = {{100, 100, 200, 40}, {500, 100, 40, 70}};

    EXPECT_TRUE(UI::isNextTo({91, 91}, TOOLBARS));
    EXPECT_TRUE(UI::isNextTo({309, 149}, TOOLBARS));
    EXPECT_TRUE(UI::isNextTo({545, 120}, TOOLBARS));

    EXPECT_FALSE(UI::isNextTo({89, 120}, TOOLBARS));
    EXPECT_FALSE(UI::isNextTo({200, 151}, TOOLBARS));
    EXPECT_FALSE(UI::isNextTo({400, 120}, TOOLBARS));
    EXPECT_FALSE(UI::isNextTo({100, 100}, {}));
}
