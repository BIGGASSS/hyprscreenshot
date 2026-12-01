#pragma once

#include <expected>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace Output {
    struct SResult {
        bool                                 copied  = false;
        bool                                 written = false; // to stdout
        std::optional<std::filesystem::path> saved;
        std::vector<std::string>             errors;
    };

    struct SNotification {
        std::string                          title;
        std::string                          body; // markup
        std::optional<std::filesystem::path> image;
        bool                                 critical = false;
    };

    SNotification                    notificationFor(const SResult& result);

    std::expected<void, std::string> notify(const SNotification& notification);
}
