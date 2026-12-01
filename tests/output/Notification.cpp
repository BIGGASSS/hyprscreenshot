#include "output/Notification.hpp"
#include "helpers/Memory.hpp"
#include "i18n/Engine.hpp"

#include <gtest/gtest.h>

using namespace Output;

class CNotificationTest : public testing::Test {
  protected:
    void SetUp() override {
        // not the system's locale
        I18n::engine() = makeUnique<I18n::CEngine>("en_US");
    }
};

TEST_F(CNotificationTest, success) {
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

TEST_F(CNotificationTest, failure) {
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

TEST_F(CNotificationTest, bodyIsEscaped) {
    EXPECT_EQ(notificationFor({.saved = "/home/a & <b>.png"}).body, "/home/a &amp; &lt;b&gt;.png");
}
