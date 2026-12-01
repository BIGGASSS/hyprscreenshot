#pragma once

#include <cstdint>
#include <expected>
#include <span>
#include <string>
#include <string_view>

// stays in the clipboard after we exit
namespace Output {
    std::expected<void, std::string> copyPNG(std::span<const uint8_t> data);
    std::expected<void, std::string> copyText(std::string_view text);
}
