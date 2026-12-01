#include "ui/Shorten.hpp"

#include <gtest/gtest.h>

using namespace UI;

TEST(Shorten, fits) {
    EXPECT_EQ(shorten("", 1, 1), "");
    EXPECT_EQ(shorten("abc", 1, 3), "abc");
    EXPECT_EQ(shorten("a\nb", 2, 3), "a\nb");
    EXPECT_EQ(shorten("スクショ", 1, 4), "スクショ");
}

TEST(Shorten, tooLong) {
    EXPECT_EQ(shorten("abcd", 1, 3), "abc…");
    EXPECT_EQ(shorten("ab cd", 1, 3), "ab…");

    // not in the middle of a character
    EXPECT_EQ(shorten("スクショ", 1, 3), "スクシ…");
}

TEST(Shorten, tooManyLines) {
    EXPECT_EQ(shorten("a\nb\nc", 2, 100), "a\nb…");
    EXPECT_EQ(shorten("a\n\n\nc", 3, 100), "a…");
}
