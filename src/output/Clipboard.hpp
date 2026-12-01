#pragma once

#include <cstdint>
#include <expected>
#include <span>
#include <string>

namespace Output {
    // stays in the clipboard after we exit
    std::expected<void, std::string> copyPNG(std::span<const uint8_t> data);
}
