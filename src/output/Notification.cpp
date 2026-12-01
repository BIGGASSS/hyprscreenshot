#include "Notification.hpp"

#include "../helpers/OS.hpp"

#include <string_view>

#include <hyprutils/os/Process.hpp>

constexpr const char* NOTIFY_BINARY = "notify-send";

static std::string    escapeMarkup(std::string_view str) {
    std::string result;

    for (const auto& c : str) {
        switch (c) {
            case '&': result += "&amp;"; break;
            case '<': result += "&lt;"; break;
            case '>': result += "&gt;"; break;
            default: result += c; break;
        }
    }

    return result;
}

static std::string titleFor(const Output::SResult& result) {
    if (!result.errors.empty())
        return "Screenshot failed";

    if (result.saved)
        return result.copied ? "Saved & Copied!" : "Saved!";

    return result.written ? "Done!" : "Copied!";
}

Output::SNotification Output::notificationFor(const SResult& result) {
    std::string body;

    const auto  ADD_LINE = [&body](std::string_view line) {
        if (!body.empty())
            body += '\n';

        body += escapeMarkup(line);
    };

    for (const auto& e : result.errors) {
        ADD_LINE(e);
    }

    // only a part of it failed
    if (!result.errors.empty() && result.copied)
        ADD_LINE("It was copied, though");

    if (result.saved)
        ADD_LINE((result.errors.empty() ? "" : "It was saved, though: ") + result.saved->string());

    return {.title = titleFor(result), .body = body, .image = result.saved, .critical = !result.errors.empty()};
}

std::expected<void, std::string> Output::notify(const SNotification& notification) {
    if (!OS::inPath(NOTIFY_BINARY))
        return std::unexpected("notify-send not found, is libnotify installed?");

    std::vector<std::string> args = {"--app-name", "Screenshot", "--urgency", notification.critical ? "critical" : "normal"};

    if (notification.image)
        args.insert(args.end(), {"--icon", notification.image->string()});

    args.insert(args.end(), {"--", notification.title, notification.body});

    Hyprutils::OS::CProcess process(NOTIFY_BINARY, args);

    if (!process.runAsync())
        return std::unexpected("couldn't run notify-send");

    return {};
}
