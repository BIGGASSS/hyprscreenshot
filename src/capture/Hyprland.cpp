#include "Hyprland.hpp"

#include "../helpers/Memory.hpp"
#include "../helpers/OS.hpp"

#include <array>
#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <ranges>

#include <hyprutils/os/FileDescriptor.hpp>
#include <hyprutils/string/String.hpp>

#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

using namespace Hyprutils::OS;

static std::expected<std::filesystem::path, std::string> socketPath() {
    const auto SIGNATURE = std::getenv("HYPRLAND_INSTANCE_SIGNATURE");
    if (!SIGNATURE || !*SIGNATURE)
        return std::unexpected("this only works on Hyprland, $HYPRLAND_INSTANCE_SIGNATURE is not set");

    const auto RUNTIME = std::getenv("XDG_RUNTIME_DIR");
    if (!RUNTIME || !*RUNTIME)
        return std::unexpected("$XDG_RUNTIME_DIR is not set");

    return std::filesystem::path{RUNTIME} / "hypr" / SIGNATURE / ".socket.sock";
}

std::expected<std::string, std::string> Hyprland::request(std::string_view what) {
    const auto PATH = socketPath();
    if (!PATH)
        return std::unexpected(PATH.error());

    const auto& path = *PATH;
    sockaddr_un addr = {.sun_family = AF_UNIX};
    if (path.native().size() >= sizeof(addr.sun_path))
        return std::unexpected("the path of Hyprland's socket is too long");

    path.native().copy(addr.sun_path, path.native().size());

    CFileDescriptor fd{socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0)};
    if (!fd.isValid())
        return OS::lastError("couldn't create a socket");

    // Don't let an unresponsive IPC socket block capture.
    const timeval TIMEOUT = {.tv_sec = 1};
    if (setsockopt(fd.get(), SOL_SOCKET, SO_RCVTIMEO, &TIMEOUT, sizeof(TIMEOUT)) < 0 || setsockopt(fd.get(), SOL_SOCKET, SO_SNDTIMEO, &TIMEOUT, sizeof(TIMEOUT)) < 0)
        return OS::lastError("couldn't set the socket timeout");

    if (connect(fd.get(), rc<sockaddr*>(&addr), sizeof(addr)) < 0)
        return OS::lastError("couldn't connect to Hyprland");

    if (const auto WRITTEN = OS::writeAll(fd.get(), {rc<const uint8_t*>(what.data()), what.size()}); !WRITTEN)
        return std::unexpected(WRITTEN.error());

    std::string            reply;
    std::array<char, 4096> buf = {};
    while (true) {
        const auto LEN = read(fd.get(), buf.data(), buf.size());

        if (LEN < 0 && errno == EINTR)
            continue;

        if (LEN < 0)
            return OS::lastError("couldn't read Hyprland's reply");

        if (LEN == 0)
            break;

        reply.append(buf.data(), sc<size_t>(LEN));
    }

    return reply;
}

std::vector<std::string> Hyprland::sleepingMonitors(std::string_view reply) {
    std::vector<std::string> sleeping;
    std::string_view         port;

    for (const auto& line : std::views::split(reply, '\n')) {
        auto str = std::string_view{line};
        if (str.starts_with("Monitor ")) {
            str.remove_prefix(std::string_view{"Monitor "}.size());
            port = str.substr(0, str.find(' '));
        } else if (!port.empty() && Hyprutils::String::trim(str) == "dpmsStatus: 0") {
            sleeping.emplace_back(port);
            port = {};
        }
    }

    return sleeping;
}
