#include "output/Notification.hpp"

#include <gtest/gtest.h>

using namespace Output;

TEST(Notification, success) {
    const auto BOTH = notificationFor({.copied = true, .saved = "/home/a/b.png"});
    EXPECT_EQ(BOTH.title, "Saved & Copied!");
    EXPECT_EQ(BOTH.body, "/home/a/b.png");
    EXPECT_EQ(BOTH.image, "/home/a/b.png");
    EXPECT_FALSE(BOTH.critical);

    EXPECT_EQ(notificationFor({.saved = "/home/a/b.png"}).title, "Saved!");

    const auto COPIED = notificationFor({.copied = true});
    EXPECT_EQ(COPIED.title, "Copied!");
    EXPECT_EQ(COPIED.body, "");
    EXPECT_FALSE(COPIED.image);

    EXPECT_EQ(notificationFor({.written = true}).title, "Done!");
}

TEST(Notification, failure) {
    const auto NOTHING = notificationFor({.errors = {"one", "two"}});
    EXPECT_EQ(NOTHING.title, "Screenshot failed");
    EXPECT_EQ(NOTHING.body, "one\ntwo");
    EXPECT_TRUE(NOTHING.critical);

    const auto PARTIAL = notificationFor({.saved = "/home/a/b.png", .errors = {"one"}});
    EXPECT_EQ(PARTIAL.title, "Screenshot failed");
    EXPECT_EQ(PARTIAL.body, "one\nIt was saved, though: /home/a/b.png");
    EXPECT_TRUE(PARTIAL.critical);

    EXPECT_EQ(notificationFor({.copied = true, .errors = {"one"}}).body, "one\nIt was copied, though");
}

TEST(Notification, bodyIsEscaped) {
    EXPECT_EQ(notificationFor({.saved = "/home/a & <b>.png"}).body, "/home/a &amp; &lt;b&gt;.png");
}
