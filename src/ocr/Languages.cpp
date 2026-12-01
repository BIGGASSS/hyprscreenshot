#include "Languages.hpp"

#include <algorithm>
#include <ranges>

#include <hyprutils/string/String.hpp>

using namespace Hyprutils::String;

std::vector<std::string> OCR::parseLanguages(std::string_view languages) {
    std::vector<std::string> result;

    for (const auto& l : std::views::split(languages, '+')) {
        const auto LANGUAGE = trim(std::string{std::string_view{l}});

        if (!LANGUAGE.empty() && !std::ranges::contains(result, LANGUAGE))
            result.emplace_back(LANGUAGE);
    }

    return result;
}

std::string OCR::joinLanguages(const std::vector<std::string>& languages) {
    std::string result;

    for (const auto& l : languages) {
        if (!result.empty())
            result += '+';

        result += l;
    }

    return result;
}

std::vector<std::string> OCR::parseLanguageList(std::string_view output) {
    std::vector<std::string> result;

    // the first line says where they are
    for (const auto& l : std::views::split(output, '\n') | std::views::drop(1)) {
        const auto NAME = trim(std::string{std::string_view{l}});

        if (isLanguage(NAME))
            result.emplace_back(NAME);
    }

    return result;
}

bool OCR::isLanguage(std::string_view name) {
    // for the orientation, and for equations
    return !name.empty() && name != "osd" && name != "equ";
}
