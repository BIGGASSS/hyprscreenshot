#include "annotation/Annotations.hpp"
#include "annotation/DrawTarget.hpp"
#include "annotation/shapes/Freehand.hpp"
#include "annotation/shapes/Line.hpp"
#include "helpers/Memory.hpp"
#include "output/Cairo.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

static const SAnnotationStyle STYLE = {.color = {1.F, 0.F, 0.F, 1.F}, .width = 4};

class CAnnotationsTest : public testing::Test {
  protected:
    void SetUp() override {
        m_annotations.m_events.changed.listenStatic([this](const CBox& box) { m_changes.emplace_back(box); });
    }

    template <typename T = CFreehand>
    void begin(const Vector2D& pos) {
        m_annotations.begin(makeUnique<T>(STYLE, pos), pos);
    }

    CAnnotations      m_annotations;
    std::vector<CBox> m_changes;
};

TEST_F(CAnnotationsTest, draw) {
    begin({10, 20});
    EXPECT_TRUE(m_annotations.drawing());
    m_annotations.move({30, 10});
    m_annotations.end();
    EXPECT_FALSE(m_annotations.drawing());

    // not drawing anymore
    m_annotations.move({50, 50});

    ASSERT_EQ(m_annotations.items().size(), 1);

    EXPECT_EQ(m_annotations.items().front()->bounds(), CBox(8, 8, 24, 14));
}

TEST_F(CAnnotationsTest, movingWithoutBeginningDoesNothing) {
    m_annotations.move({30, 10});
    m_annotations.end();

    EXPECT_TRUE(m_annotations.items().empty());
    EXPECT_TRUE(m_changes.empty());
}

TEST_F(CAnnotationsTest, tinyMovesAreDropped) {
    begin({10, 20});
    m_annotations.move({10, 20});
    m_annotations.move({10.2, 20.2});

    EXPECT_EQ(m_annotations.items().front()->bounds(), CBox(8, 18, 4, 4));
    EXPECT_EQ(m_changes.size(), 1);
}

TEST_F(CAnnotationsTest, changesOnlyCoverWhatIsNew) {
    begin({0, 0});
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
    begin({0, 0});
    m_annotations.end();
    begin({50, 50});
    m_annotations.move({60, 60});

    // not while it's being drawn
    m_annotations.undo();
    EXPECT_EQ(m_annotations.items().size(), 2);

    m_annotations.end();
    m_annotations.undo();
    ASSERT_EQ(m_annotations.items().size(), 1);
    EXPECT_EQ(m_annotations.items().front()->bounds(), CBox(-2, -2, 4, 4));
    EXPECT_EQ(m_changes.back(), CBox(48, 48, 14, 14));

    m_annotations.undo();
    m_annotations.undo();
    EXPECT_TRUE(m_annotations.items().empty());
}

TEST_F(CAnnotationsTest, redo) {
    for (double i = 0; i < 3; ++i) {
        begin({i * 100, 0.0});
        m_annotations.end();
    }

    // nothing to redo
    m_annotations.redo();
    EXPECT_EQ(m_annotations.items().size(), 3);

    m_annotations.undo();
    m_annotations.undo();
    m_annotations.redo();
    ASSERT_EQ(m_annotations.items().size(), 2);
    EXPECT_EQ(m_annotations.items().back()->bounds(), CBox(98, -2, 4, 4));
    EXPECT_EQ(m_changes.back(), CBox(98, -2, 4, 4));

    m_annotations.redo();
    ASSERT_EQ(m_annotations.items().size(), 3);
    EXPECT_EQ(m_annotations.items().back()->bounds(), CBox(198, -2, 4, 4));
}

TEST_F(CAnnotationsTest, newOnesClearWhatCanBeRedone) {
    begin({0, 0});
    m_annotations.end();
    m_annotations.undo();

    begin({50, 50});

    // not while it's being drawn
    m_annotations.redo();
    EXPECT_EQ(m_annotations.items().size(), 1);

    m_annotations.end();
    m_annotations.redo();
    ASSERT_EQ(m_annotations.items().size(), 1);
    EXPECT_EQ(m_annotations.items().front()->bounds(), CBox(48, 48, 4, 4));
}

TEST_F(CAnnotationsTest, cancel) {
    EXPECT_FALSE(m_annotations.cancel());

    begin({0, 0});
    m_annotations.end();
    m_annotations.undo();

    begin({50, 50});
    m_annotations.move({60, 60});
    EXPECT_TRUE(m_annotations.cancel());
    EXPECT_EQ(m_changes.back(), CBox(48, 48, 14, 14));

    // still pressed
    m_annotations.move({70, 70});
    m_annotations.end();
    EXPECT_TRUE(m_annotations.items().empty());

    // it never happened
    m_annotations.redo();
    EXPECT_EQ(m_annotations.items().size(), 1);
}

TEST_F(CAnnotationsTest, outsideOfTheRegionIsNotDrawn) {
    begin({20, 50});
    m_annotations.move({80, 50});
    m_annotations.end();

    SPixelBuffer buffer = {.size = {100, 100}, .data = std::vector<uint8_t>(100 * 100 * 4)};
    const auto   DRAWN  = [&](const CBox& region) {
        m_annotations.draw({.cairo = Output::cairoFor(buffer).get(), .region = region, .channels = CHANNELS_RGBA});
        return buffer.data[(((50 * 100) + 50) * 4) + 3] != 0;
    };

    EXPECT_FALSE(DRAWN({0, 0, 100, 40}));
    EXPECT_TRUE(DRAWN({0, 0, 100, 49}));
}

TEST_F(CAnnotationsTest, emptyOnesAreDropped) {
    begin({0, 0});
    m_annotations.end();
    m_annotations.undo();

    begin<CLine>({50, 50});
    m_annotations.end();
    EXPECT_FALSE(m_annotations.drawing());
    EXPECT_TRUE(m_annotations.items().empty());
    EXPECT_EQ(m_changes.back(), CBox(48, 48, 4, 4));

    // back where it started
    begin<CLine>({50, 50});
    m_annotations.move({70, 70});
    m_annotations.move({50, 50});
    m_annotations.end();
    EXPECT_TRUE(m_annotations.items().empty());

    // it never happened
    m_annotations.redo();
    EXPECT_EQ(m_annotations.items().size(), 1);
}
