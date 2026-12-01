#include "Clipboard.hpp"

#include "../helpers/OS.hpp"

#include <hyprutils/os/FileDescriptor.hpp>
#include <hyprutils/os/Process.hpp>

#include <sys/mman.h>
#include <unistd.h>

using namespace Hyprutils::OS;

constexpr const char*            COPY_BINARY = "wl-copy";

std::expected<void, std::string> Output::copyPNG(std::span<const uint8_t> data) {
    if (!OS::inPath(COPY_BINARY))
        return std::unexpected("wl-copy not found, is wl-clipboard installed?");

    // not a pipe, we'd have to wait until it's read
    CFileDescriptor fd{memfd_create("hyprscreenshot", MFD_CLOEXEC)};
    if (!fd.isValid())
        return OS::lastError("couldn't create a memfd");

    if (const auto WRITTEN = OS::writeAll(fd.get(), data); !WRITTEN)
        return std::unexpected(WRITTEN.error());

    if (lseek(fd.get(), 0, SEEK_SET) < 0)
        return OS::lastError("couldn't seek a memfd");

    CProcess copy(COPY_BINARY, {"--type", "image/png"});
    copy.setStdinFD(fd.get());

    if (!copy.runAsync())
        return std::unexpected("couldn't run wl-copy");

    return {};
}
