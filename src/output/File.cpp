#include "File.hpp"

#include "../helpers/Memory.hpp"

#include <cstdlib>
#include <ctime>
#include <format>
#include <fstream>
#include <ranges>

#include <hyprutils/os/File.hpp>
#include <hyprutils/string/String.hpp>

constexpr std::string_view                  PICTURES_KEY = "XDG_PICTURES_DIR=";
constexpr std::string_view                  HOME_PREFIX  = "$HOME";

static std::optional<std::filesystem::path> envPath(const char* name) {
    const auto VALUE = std::getenv(name);

    // relative ones are invalid
    if (!VALUE || !std::filesystem::path{VALUE}.is_absolute())
        return std::nullopt;

    return VALUE;
}

std::optional<std::filesystem::path> Output::parsePicturesDir(std::string_view userDirs, const std::filesystem::path& home) {
    std::optional<std::filesystem::path> result;

    for (const auto& l : std::views::split(userDirs, '\n')) {
        const auto LINE = Hyprutils::String::trim(std::string_view{l});
        if (!LINE.starts_with(PICTURES_KEY))
            continue;

        auto value = std::string_view{LINE}.substr(PICTURES_KEY.size());
        if (value.size() < 2 || !value.starts_with('"') || !value.ends_with('"'))
            continue;

        value = value.substr(1, value.size() - 2);

        // it's always either an absolute path or one in the home
        if (value.starts_with('/'))
            result = value;
        else if (value.starts_with(std::format("{}/", HOME_PREFIX)))
            result = home / value.substr(HOME_PREFIX.size() + 1);
    }

    return result;
}

std::expected<std::filesystem::path, std::string> Output::defaultDirectory() {
    if (const auto DIR = envPath("XDG_SCREENSHOTS_DIR"))
        return *DIR;

    const auto HOME = envPath("HOME");
    if (!HOME)
        return std::unexpected("HOME is not set");

    const auto CONFIG   = envPath("XDG_CONFIG_HOME").value_or(*HOME / ".config");
    const auto USERDIRS = Hyprutils::File::readFileAsString((CONFIG / "user-dirs.dirs").string());
    const auto PICTURES = USERDIRS ? parsePicturesDir(*USERDIRS, *HOME) : std::nullopt;

    return PICTURES.value_or(*HOME / "Pictures") / "Screenshots";
}

static std::string currentTime() {
    const auto NOW   = std::time(nullptr);
    std::tm    local = {};
    localtime_r(&NOW, &local);

    // not std::chrono, it throws if there is no timezone database
    std::string result(32, '\0');
    result.resize(std::strftime(result.data(), result.size(), "%Y-%m-%d_%H-%M-%S", &local));
    return result;
}

std::expected<std::filesystem::path, std::string> Output::save(std::span<const uint8_t> data, const std::filesystem::path& directory) {
    std::error_code ec;
    std::filesystem::create_directories(directory, ec);
    if (ec)
        return std::unexpected(std::format("couldn't create {}: {}", directory.string(), ec.message()));

    const auto    NAME = currentTime();
    auto          path = directory / std::format("{}.png", NAME);
    std::ofstream file(path, std::ios::binary | std::ios::noreplace);

    for (size_t i = 1; !file && std::filesystem::exists(path, ec); ++i) {
        path = directory / std::format("{}_{}.png", NAME, i);
        file.clear();
        file.open(path, std::ios::binary | std::ios::noreplace);
    }

    file.write(rc<const char*>(data.data()), sc<std::streamsize>(data.size()));
    file.close();

    if (!file)
        return std::unexpected(std::format("couldn't write to {}", path.string()));

    return path;
}
