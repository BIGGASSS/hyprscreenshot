#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace OCR {
    // out of what tesseract takes, e.g. "eng+jpn". Without duplicates
    std::vector<std::string> parseLanguages(std::string_view languages);

    // the other way around
    std::string joinLanguages(const std::vector<std::string>& languages);

    // out of what tesseract --list-langs prints
    std::vector<std::string> parseLanguageList(std::string_view output);

    // whether there's text that could be in it. Some of what's installed is only for tesseract itself
    bool isLanguage(std::string_view name);
}
