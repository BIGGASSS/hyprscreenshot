#include "Clipboard.hpp"

#include "../helpers/Memory.hpp"
#include "../helpers/OS.hpp"

#include <hyprutils/os/FileDescriptor.hpp>
#include <hyprutils/os/Process.hpp>

using namespace Hyprutils::OS;

constexpr const char*                   COPY_BINARY = "wl-copy";

static std::expected<void, std::string> copy(std::span<const uint8_t> data, const std::string& type) {
    if (!OS::inPath(COPY_BINARY))
        return std::unexpected("wl-copy not found, is wl-clipboard installed?");

    // not a pipe, we'd have to wait until it's read
    const auto FD = OS::memfdWith(data);
    if (!FD)
        return std::unexpected(FD.error());

    CProcess process(COPY_BINARY, {"--type", type});
    process.setStdinFD(FD->get());

    if (!process.runAsync())
        return std::unexpected("couldn't run wl-copy");

    return {};
}

std::expected<void, std::string> Output::copyPNG(std::span<const uint8_t> data) {
    return copy(data, "image/png");
}

std::expected<void, std::string> Output::copyText(std::string_view text) {
    // wl-copy adds the other names of it
    return copy({rc<const uint8_t*>(text.data()), text.size()}, "text/plain");
}
