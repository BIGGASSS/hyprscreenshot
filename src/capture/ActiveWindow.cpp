#include "ActiveWindow.hpp"
#include "Hyprland.hpp"

#include "../helpers/Memory.hpp"

#include <array>
#include <charconv>
#include <optional>

using namespace Hyprutils::Math;

static void skipSpaces(std::string_view& str) {
    while (!str.empty() && (str.front() == ' ' || str.front() == '\t' || str.front() == '\n' || str.front() == '\r')) {
        str.remove_prefix(1);
    }
}

static bool consume(std::string_view& str, char c) {
    skipSpaces(str);
    if (!str.starts_with(c))
        return false;

    str.remove_prefix(1);
    return true;
}

static std::optional<int> consumeInt(std::string_view& str) {
    skipSpaces(str);

    int number            = 0;
    const auto [ptr, err] = std::from_chars(str.data(), str.data() + str.size(), number);
    if (err != std::errc{})
        return std::nullopt;

    str.remove_prefix(ptr - str.data());
    return number;
}

// "key": [a, b]. Strings in the reply are escaped, so a quoted string followed by ':' is always a key
static std::optional<std::array<int, 2>> pairOf(std::string_view reply, std::string_view key) {
    const auto QUOTED = std::string{"\""} + std::string{key} + "\"";
    auto       pos    = reply.find(QUOTED);
    auto       str    = std::string_view{};

    while (true) {
        if (pos == std::string_view::npos)
            return std::nullopt;

        str = reply.substr(pos + QUOTED.size());
        if (consume(str, ':'))
            break;

        pos = reply.find(QUOTED, pos + 1);
    }

    if (!consume(str, '['))
        return std::nullopt;

    const auto A = consumeInt(str);
    if (!A || !consume(str, ','))
        return std::nullopt;

    const auto B = consumeInt(str);
    if (!B || !consume(str, ']'))
        return std::nullopt;

    return std::array<int, 2>{*A, *B};
}

std::expected<CBox, std::string> ActiveWindow::parseReply(std::string_view reply) {
    const auto AT   = pairOf(reply, "at");
    const auto SIZE = pairOf(reply, "size");

    if (!AT && !SIZE)
        return std::unexpected("no window is focused");

    if (!AT || !SIZE)
        return std::unexpected("Hyprland's reply has no position or size");

    const auto [X, Y] = *AT;
    const auto [W, H] = *SIZE;

    if (W <= 0 || H <= 0)
        return std::unexpected("the focused window has no size");

    return CBox{sc<double>(X), sc<double>(Y), sc<double>(W), sc<double>(H)};
}

std::expected<CBox, std::string> ActiveWindow::query() {
    const auto REPLY = Hyprland::request("j/activewindow");
    if (!REPLY)
        return std::unexpected(REPLY.error());

    return parseReply(*REPLY);
}
