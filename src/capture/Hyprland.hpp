#pragma once

#include <expected>
#include <string>
#include <string_view>
#include <vector>

namespace Hyprland {
    std::expected<std::string, std::string> request(std::string_view what);

    // Ports with DPMS off in the reply to "/monitors".
    std::vector<std::string> sleepingMonitors(std::string_view reply);
}
