#include "selection/Selection.hpp"

#include <gtest/gtest.h>

using namespace Hyprutils::Math;

static const CBox LEFT_SCREEN  = {0, 100, 1920, 1080};
static const CBox RIGHT_SCREEN = {1920, -200, 1280, 2000};

class CSelectionTest : public testing::Test {
  protected:
    void SetUp() override {
        m_selection.setScreens({LEFT_SCREEN, RIGHT_SCREEN});
    }

    void drag(const Vector2D& from, const Vector2D& to) {
        m_selection.press(from);
        m_selection.move(to);
        m_selection.release();
    }

    void expectBox(const CBox& box) {
        ASSERT_TRUE(m_selection.box());

        const auto& BOX = *m_selection.box();
        EXPECT_EQ(BOX, box) << BOX.x << " " << BOX.y << " " << BOX.w << " " << BOX.h;
    }

    CSelection m_selection;
};

TEST_F(CSelectionTest, clickSelectsTheScreen) {
    EXPECT_FALSE(m_selection.box());

    drag({500, 500}, {502, 502});
    expectBox(LEFT_SCREEN);

    drag({1920, 500}, {1920, 500});
    expectBox(RIGHT_SCREEN);
}

TEST_F(CSelectionTest, movingWithoutAPressDoesNothing) {
    m_selection.move({500, 500});
    m_selection.release();

    EXPECT_FALSE(m_selection.box());
}

TEST_F(CSelectionTest, dragSelectsAnyDirection) {
    drag({100, 200}, {300, 500});
    expectBox({100, 200, 200, 300});

    drag({900, 900}, {700, 800});
    expectBox({700, 800, 200, 100});
}

TEST_F(CSelectionTest, dragSpansScreens) {
    drag({1800, 300}, {2000, 400});
    expectBox({1800, 300, 200, 100});
}

TEST_F(CSelectionTest, dragIsClampedToTheLayout) {
    drag({3000, 1000}, {9000, 9000});
    expectBox({3000, 1000, 200, 800});

    drag({100, 300}, {-9000, -9000});
    expectBox({0, -200, 100, 500});
}

TEST_F(CSelectionTest, boxIsNeverEmpty) {
    drag({100, 200}, {300, 200});
    expectBox({100, 200, 200, 1});

    // has to stay in the layout, too
    drag({3200, 300}, {3200, 400});
    expectBox({3199, 300, 1, 100});
}

TEST_F(CSelectionTest, draggingOnlyPastTheThreshold) {
    m_selection.press({100, 200});
    EXPECT_FALSE(m_selection.dragging());

    m_selection.move({102, 200});
    EXPECT_FALSE(m_selection.dragging());

    m_selection.move({110, 210});
    EXPECT_TRUE(m_selection.dragging());

    // coming back doesn't make it a click
    m_selection.move({101, 201});
    EXPECT_TRUE(m_selection.dragging());

    m_selection.release();
    EXPECT_FALSE(m_selection.dragging());
    expectBox({100, 200, 1, 1});
}

TEST_F(CSelectionTest, newScreensClearTheSelection) {
    m_selection.press({100, 200});
    m_selection.move({300, 500});
    m_selection.setScreens({LEFT_SCREEN});

    EXPECT_FALSE(m_selection.dragging());
    EXPECT_FALSE(m_selection.box());
}
