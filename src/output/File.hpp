#pragma once

#include <cstdint>
#include <ctime>
#include <expected>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace Output {
    constexpr std::string_view DEFAULT_NAME = "%Y-%m-%d_%H-%M-%S";

    // the pictures directory out of a user-dirs.dirs
    std::optional<std::filesystem::path> parsePicturesDir(std::string_view userDirs, const std::filesystem::path& home);

    // where to save if the user didn't specify anything
    std::expected<std::filesystem::path, std::string> defaultDirectory();

    // a name out of a pattern for strftime. Never has an extension
    std::expected<std::string, std::string> expandName(std::string_view pattern, std::time_t time);

    // the name has no extension. Never overwrites. Returns the path.
    std::expected<std::filesystem::path, std::string> save(std::span<const uint8_t> data, const std::filesystem::path& directory, std::string_view name);
}
