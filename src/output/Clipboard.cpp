#include "Clipboard.hpp"

#include "../helpers/OS.hpp"

#include <hyprutils/os/FileDescriptor.hpp>
#include <hyprutils/os/Process.hpp>

using namespace Hyprutils::OS;

constexpr const char*            COPY_BINARY = "wl-copy";

std::expected<void, std::string> Output::copyPNG(std::span<const uint8_t> data) {
    if (!OS::inPath(COPY_BINARY))
        return std::unexpected("wl-copy not found, is wl-clipboard installed?");

    // not a pipe, we'd have to wait until it's read
    const auto FD = OS::memfdWith(data);
    if (!FD)
        return std::unexpected(FD.error());

    CProcess copy(COPY_BINARY, {"--type", "image/png"});
    copy.setStdinFD(FD->get());

    if (!copy.runAsync())
        return std::unexpected("couldn't run wl-copy");

    return {};
}
