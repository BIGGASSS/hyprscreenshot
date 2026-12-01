#pragma once

#include <cstdint>
#include <expected>
#include <span>
#include <string>
#include <string_view>

namespace OS {
    // a detached process can't tell us it doesn't exist
    bool inPath(std::string_view binary);

    // out of errno
    std::unexpected<std::string> lastError(std::string_view what);

    // waits until it's all written
    std::expected<void, std::string> writeAll(int fd, std::span<const uint8_t> data);
}
