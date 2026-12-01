#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace UI {
    // cuts off what's too long, in characters
    std::string shorten(std::string_view text, size_t maxLines, size_t maxLength);
}
