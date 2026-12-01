#include "Engine.hpp"
#include "LibraryEngine.hpp"
#include "ProcessEngine.hpp"

#include "../helpers/Logger.hpp"

std::expected<UP<OCR::IEngine>, std::string> OCR::makeEngine(const std::string& languages) {
    auto library = CLibraryEngine::load(languages);
    if (library)
        return library;

    auto process = CProcessEngine::find(languages);
    if (process)
        g_logger->log(LOG_WARN, "Couldn't load libtesseract, OCR will be slow: {}", library.error());

    return process;
}

std::expected<std::vector<std::string>, std::string> OCR::availableLanguages() {
    auto library = CLibraryEngine::languages();
    if (library)
        return library;

    return CProcessEngine::languages();
}
