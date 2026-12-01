#include "app/App.hpp"
#include "helpers/Logger.hpp"

#include <hyprutils/cli/ArgumentParser.hpp>

#include <format>
#include <print>

using namespace Hyprutils::CLI;

static bool registerOptions(CArgumentParser& parser) {
    return parser.registerBoolOption("verbose", "", "Enable more logging") &&
        parser.registerStringOption("output-dir", "o", "Where to save screenshots ($XDG_SCREENSHOTS_DIR or Pictures/Screenshots by default)") &&
        parser.registerStringOption("decorate", "d", "Decorate the image, e.g. \"round,shadow\" or \"round=12,shadow=12\". Sizes are in logical pixels") &&
        parser.registerBoolOption("notify", "n", "Send a notification about how it went") && parser.registerBoolOption("help", "h", "Show the help menu");
}

int main(int argc, const char** argv) {
    CArgumentParser parser({argv, sc<size_t>(argc)});

    g_logger->setLogLevel(LOG_WARN);

    if (!registerOptions(parser)) {
        g_logger->log(LOG_CRIT, "Failed registering arguments");
        return 1;
    }

    if (const auto RET = parser.parse(); !RET) {
        g_logger->log(LOG_ERR, "Failed parsing arguments: {}", RET.error());
        return 1;
    }

    if (parser.getBool("help").value_or(false)) {
        std::println("{}", parser.getDescription(std::format("hyprscreenshot v{}", HYPRSCREENSHOT_VERSION)));
        return 0;
    }

    if (parser.getBool("verbose").value_or(false))
        g_logger->setLogLevel(LOG_TRACE);

    const auto DECORATIONS = Output::parseDecorations(parser.getString("decorate").value_or(""));
    if (!DECORATIONS) {
        g_logger->log(LOG_ERR, "Failed parsing --decorate: {}", DECORATIONS.error());
        return 1;
    }

    return CApp{{.outputDir = parser.getString("output-dir"), .decorations = *DECORATIONS, .notify = parser.getBool("notify").value_or(false)}}.run();
}
