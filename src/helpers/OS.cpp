#include "OS.hpp"

#include <cstdlib>
#include <filesystem>
#include <ranges>

#include <unistd.h>

bool OS::inPath(std::string_view binary) {
    const auto PATH = std::getenv("PATH");
    if (!PATH)
        return false;

    for (const auto& d : std::views::split(std::string_view{PATH}, ':')) {
        const auto FILE = std::filesystem::path{std::string_view{d}} / binary;
        if (access(FILE.c_str(), X_OK) == 0)
            return true;
    }

    return false;
}
