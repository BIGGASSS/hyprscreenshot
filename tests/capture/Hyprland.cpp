#include "capture/Hyprland.hpp"

#include <gtest/gtest.h>

TEST(Hyprland, sleepingMonitors) {
    constexpr std::string_view REPLY = R"(Monitor eDP-1 (ID 0):
    1920x1080@144.00000 at 0x864
    dpmsStatus: 0
    disabled: false

Monitor HDMI-A-1 (ID 1):
    description: dpmsStatus: 0
    dpmsStatus: 1
    disabled: false

Monitor DP-1 (ID 2):
	dpmsStatus: 0)";

    EXPECT_EQ(Hyprland::sleepingMonitors(REPLY), (std::vector<std::string>{"eDP-1", "DP-1"}));
}

TEST(Hyprland, unknownPowerStateDoesNotExcludeOutputs) {
    EXPECT_TRUE(Hyprland::sleepingMonitors("").empty());
    EXPECT_TRUE(Hyprland::sleepingMonitors("dpmsStatus: 0\nMonitor DP-1 (ID 0):\n\tdisabled: false\n").empty());
}
