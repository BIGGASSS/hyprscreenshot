#pragma once

#include <expected>
#include <string>
#include <string_view>

#include <hyprutils/math/Box.hpp>

// the focused window, from Hyprland's IPC
namespace ActiveWindow {
    // from the reply to "j/activewindow". In the layout of all outputs, logical
    std::expected<Hyprutils::Math::CBox, std::string> parseReply(std::string_view reply);

    // asks Hyprland, blocking
    std::expected<Hyprutils::Math::CBox, std::string> query();
}
