#include "OS.hpp"

#include "Memory.hpp"

#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <ranges>
#include <system_error>

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

using namespace Hyprutils::OS;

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

std::unexpected<std::string> OS::lastError(std::string_view what) {
    return std::unexpected(std::string{what} + ": " + std::system_category().message(errno));
}

std::expected<CFileDescriptor, std::string> OS::claimStdout() {
    if (isatty(STDOUT_FILENO))
        return std::unexpected("stdout is a terminal");

    // not for child processes, whoever reads it would wait for them
    CFileDescriptor fd{fcntl(STDOUT_FILENO, F_DUPFD_CLOEXEC, STDERR_FILENO + 1)};
    if (!fd.isValid())
        return lastError("couldn't duplicate stdout");

    if (dup2(STDERR_FILENO, STDOUT_FILENO) < 0)
        return lastError("couldn't redirect stdout");

    return fd;
}

std::expected<CFileDescriptor, std::string> OS::memfdWith(std::span<const uint8_t> data) {
    CFileDescriptor fd{memfd_create("hyprscreenshot", MFD_CLOEXEC)};
    if (!fd.isValid())
        return lastError("couldn't create a memfd");

    if (const auto WRITTEN = writeAll(fd.get(), data); !WRITTEN)
        return std::unexpected(WRITTEN.error());

    if (lseek(fd.get(), 0, SEEK_SET) < 0)
        return lastError("couldn't seek a memfd");

    return fd;
}

std::expected<void, std::string> OS::writeAll(int fd, std::span<const uint8_t> data) {
    while (!data.empty()) {
        const auto WRITTEN = write(fd, data.data(), data.size());

        if (WRITTEN < 0 && errno == EINTR)
            continue;

        if (WRITTEN < 0)
            return lastError("couldn't write");

        data = data.subspan(sc<size_t>(WRITTEN));
    }

    return {};
}
