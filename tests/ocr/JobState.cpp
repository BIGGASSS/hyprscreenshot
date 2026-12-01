#include "ocr/JobState.hpp"

#include <gtest/gtest.h>

using namespace OCR;

TEST(JobState, oneAtATime) {
    CJobState state;
    EXPECT_FALSE(state.shouldStart());

    state.invalidate();
    EXPECT_TRUE(state.shouldStart());
    EXPECT_FALSE(state.current());

    state.start();
    EXPECT_FALSE(state.shouldStart());
    EXPECT_FALSE(state.current());

    EXPECT_TRUE(state.finish());
    EXPECT_FALSE(state.shouldStart());
    EXPECT_TRUE(state.current());
}

TEST(JobState, changesWhileRunningAreForTheNextOne) {
    CJobState state;
    state.invalidate();
    state.start();

    state.invalidate();
    state.invalidate();
    EXPECT_FALSE(state.shouldStart());

    // still good enough to show, but not to copy
    EXPECT_TRUE(state.finish());
    EXPECT_FALSE(state.current());

    EXPECT_TRUE(state.shouldStart());
    state.start();
    EXPECT_TRUE(state.finish());
    EXPECT_TRUE(state.current());
}

TEST(JobState, clearedResultsAreDropped) {
    CJobState state;
    state.invalidate();
    state.clear();
    EXPECT_FALSE(state.shouldStart());

    state.invalidate();
    state.start();
    state.clear();

    // something else was selected before it's done
    state.invalidate();
    EXPECT_FALSE(state.finish());

    EXPECT_TRUE(state.shouldStart());
    state.start();
    EXPECT_TRUE(state.finish());
}
