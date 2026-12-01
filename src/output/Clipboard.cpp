#include "Clipboard.hpp"

#include "../helpers/Memory.hpp"

#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <ranges>
#include <string_view>
#include <system_error>

#include <hyprutils/os/FileDescriptor.hpp>
#include <hyprutils/os/Process.hpp>

#include <sys/mman.h>
#include <unistd.h>

using namespace Hyprutils::OS;

constexpr const char* COPY_BINARY = "wl-copy";

// a detached process can't tell us it doesn't exist
static bool inPath(std::string_view binary) {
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

static std::unexpected<std::string> lastError(std::string_view what) {
    return std::unexpected(std::string{what} + ": " + std::system_category().message(errno));
}

std::expected<void, std::string> Output::copyPNG(std::span<const uint8_t> data) {
    if (!inPath(COPY_BINARY))
        return std::unexpected("wl-copy not found, is wl-clipboard installed?");

    // not a pipe, we'd have to wait until it's read
    CFileDescriptor fd{memfd_create("hyprscreenshot", MFD_CLOEXEC)};
    if (!fd.isValid())
        return lastError("couldn't create a memfd");

    while (!data.empty()) {
        const auto WRITTEN = write(fd.get(), data.data(), data.size());
        if (WRITTEN < 0)
            return lastError("couldn't write to a memfd");

        data = data.subspan(sc<size_t>(WRITTEN));
    }

    if (lseek(fd.get(), 0, SEEK_SET) < 0)
        return lastError("couldn't seek a memfd");

    CProcess copy(COPY_BINARY, {"--type", "image/png"});
    copy.setStdinFD(fd.get());

    if (!copy.runAsync())
        return std::unexpected("couldn't run wl-copy");

    return {};
}
