#pragma once

#include <cstdint>
#include <expected>
#include <filesystem>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace Output {
    // the pictures directory out of a user-dirs.dirs
    std::optional<std::filesystem::path> parsePicturesDir(std::string_view userDirs, const std::filesystem::path& home);

    // where to save if the user didn't specify anything
    std::expected<std::filesystem::path, std::string> defaultDirectory();

    // saves under a name with the current time, never overwrites. Returns the path.
    std::expected<std::filesystem::path, std::string> save(std::span<const uint8_t> data, const std::filesystem::path& directory);
}
