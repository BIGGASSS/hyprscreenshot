#include "Notification.hpp"

#include "../helpers/OS.hpp"
#include "../i18n/Engine.hpp"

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
        return I18n::engine()->localize(I18n::TXT_KEY_NOTIF_FAILED);

    if (result.saved)
        return I18n::engine()->localize(result.copied ? I18n::TXT_KEY_NOTIF_SAVED_AND_COPIED : I18n::TXT_KEY_NOTIF_SAVED);

    return I18n::engine()->localize(result.written ? I18n::TXT_KEY_NOTIF_DONE : I18n::TXT_KEY_NOTIF_COPIED);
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
        ADD_LINE(I18n::engine()->localize(I18n::TXT_KEY_NOTIF_STILL_COPIED));

    if (result.saved)
        ADD_LINE(result.errors.empty() ? result.saved->string() : I18n::engine()->localize(I18n::TXT_KEY_NOTIF_STILL_SAVED, {{"path", result.saved->string()}}));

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
