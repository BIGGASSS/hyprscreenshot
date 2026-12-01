#pragma once

#include <cstdint>
#include <expected>
#include <span>
#include <string>
#include <string_view>

#include <hyprutils/os/FileDescriptor.hpp>

namespace OS {
    // a detached process can't tell us it doesn't exist
    bool inPath(std::string_view binary);

    // out of errno
    std::unexpected<std::string> lastError(std::string_view what);

    // everything else that's printed goes to stderr from now on. Fails if it's a terminal
    std::expected<Hyprutils::OS::CFileDescriptor, std::string> claimStdout();

    // for reading it from the start
    std::expected<Hyprutils::OS::CFileDescriptor, std::string> memfdWith(std::span<const uint8_t> data);

    // waits until it's all written
    std::expected<void, std::string> writeAll(int fd, std::span<const uint8_t> data);
}
