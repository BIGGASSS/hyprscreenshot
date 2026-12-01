#include "Shorten.hpp"

#include <cstdint>

#include <hyprutils/memory/Casts.hpp>
#include <hyprutils/string/String.hpp>

using namespace Hyprutils::Memory;

// of a character in UTF-8
static bool isStart(char c) {
    return (sc<uint8_t>(c) & 0xC0) != 0x80;
}

std::string UI::shorten(std::string_view text, size_t maxLines, size_t maxLength) {
    size_t lines = 1, length = 0;

    for (size_t i = 0; i < text.size(); ++i) {
        if (!isStart(text[i]))
            continue;

        if (text[i] == '\n')
            ++lines;

        if (lines > maxLines || ++length > maxLength)
            return std::string{Hyprutils::String::trim(text.substr(0, i))} + "…";
    }

    return std::string{text};
}
