#include "annotation/Annotations.hpp"

#include <gtest/gtest.h>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

static const CHyprColor RED = {1.F, 0.F, 0.F, 1.F};

class CAnnotationsTest : public testing::Test {
  protected:
    void SetUp() override {
        m_annotations.m_events.changed.listenStatic([this](const CBox& box) { m_changes.emplace_back(box); });
    }

    CAnnotations      m_annotations;
    std::vector<CBox> m_changes;
};

TEST_F(CAnnotationsTest, draw) {
    m_annotations.begin(RED, 4, {10, 20});
    EXPECT_TRUE(m_annotations.drawing());
    m_annotations.move({30, 10});
    m_annotations.end();
    EXPECT_FALSE(m_annotations.drawing());

    // not drawing anymore
    m_annotations.move({50, 50});

    ASSERT_EQ(m_annotations.strokes().size(), 1);

    const auto& STROKE = m_annotations.strokes().front();
    EXPECT_EQ(STROKE.points, (std::vector<Vector2D>{{10, 20}, {30, 10}}));
    EXPECT_EQ(STROKE.bounds(), CBox(8, 8, 24, 14));
}

TEST_F(CAnnotationsTest, movingWithoutBeginningDoesNothing) {
    m_annotations.move({30, 10});
    m_annotations.end();

    EXPECT_TRUE(m_annotations.strokes().empty());
    EXPECT_TRUE(m_changes.empty());
}

TEST_F(CAnnotationsTest, tinyMovesAreDropped) {
    m_annotations.begin(RED, 4, {10, 20});
    m_annotations.move({10, 20});
    m_annotations.move({10.2, 20.2});

    EXPECT_EQ(m_annotations.strokes().front().points.size(), 1);
    EXPECT_EQ(m_changes.size(), 1);
}

TEST_F(CAnnotationsTest, changesOnlyCoverWhatIsNew) {
    m_annotations.begin(RED, 4, {0, 0});
    m_annotations.move({100, 0});
    m_annotations.move({100, 100});
    m_annotations.move({200, 100});

    EXPECT_EQ(m_changes,
              (std::vector<CBox>{
                  {-2, -2, 4, 4},
                  {-2, -2, 104, 4},
                  {-2, -2, 104, 104},
                  {98, -2, 104, 104},
              }));
}

TEST_F(CAnnotationsTest, undo) {
    m_annotations.begin(RED, 4, {0, 0});
    m_annotations.end();
    m_annotations.begin(RED, 4, {50, 50});
    m_annotations.move({60, 60});

    // not while it's being drawn
    m_annotations.undo();
    EXPECT_EQ(m_annotations.strokes().size(), 2);

    m_annotations.end();
    m_annotations.undo();
    ASSERT_EQ(m_annotations.strokes().size(), 1);
    EXPECT_EQ(m_annotations.strokes().front().points.front(), Vector2D());
    EXPECT_EQ(m_changes.back(), CBox(48, 48, 14, 14));

    m_annotations.undo();
    m_annotations.undo();
    EXPECT_TRUE(m_annotations.strokes().empty());
}

TEST_F(CAnnotationsTest, redo) {
    for (double i = 0; i < 3; ++i) {
        m_annotations.begin(RED, 4, {i * 100, 0.0});
        m_annotations.end();
    }

    // nothing to redo
    m_annotations.redo();
    EXPECT_EQ(m_annotations.strokes().size(), 3);

    m_annotations.undo();
    m_annotations.undo();
    m_annotations.redo();
    ASSERT_EQ(m_annotations.strokes().size(), 2);
    EXPECT_EQ(m_annotations.strokes().back().points.front(), Vector2D(100, 0));
    EXPECT_EQ(m_changes.back(), CBox(98, -2, 4, 4));

    m_annotations.redo();
    ASSERT_EQ(m_annotations.strokes().size(), 3);
    EXPECT_EQ(m_annotations.strokes().back().points.front(), Vector2D(200, 0));
}

TEST_F(CAnnotationsTest, newStrokesClearWhatCanBeRedone) {
    m_annotations.begin(RED, 4, {0, 0});
    m_annotations.end();
    m_annotations.undo();

    m_annotations.begin(RED, 4, {50, 50});

    // not while it's being drawn
    m_annotations.redo();
    EXPECT_EQ(m_annotations.strokes().size(), 1);

    m_annotations.end();
    m_annotations.redo();
    ASSERT_EQ(m_annotations.strokes().size(), 1);
    EXPECT_EQ(m_annotations.strokes().front().points.front(), Vector2D(50, 50));
}

TEST_F(CAnnotationsTest, cancel) {
    EXPECT_FALSE(m_annotations.cancel());

    m_annotations.begin(RED, 4, {0, 0});
    m_annotations.end();
    m_annotations.undo();

    m_annotations.begin(RED, 4, {50, 50});
    m_annotations.move({60, 60});
    EXPECT_TRUE(m_annotations.cancel());
    EXPECT_EQ(m_changes.back(), CBox(48, 48, 14, 14));

    // still pressed
    m_annotations.move({70, 70});
    m_annotations.end();
    EXPECT_TRUE(m_annotations.strokes().empty());

    // it never happened
    m_annotations.redo();
    EXPECT_EQ(m_annotations.strokes().size(), 1);
}
