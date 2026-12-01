#include "ProcessEngine.hpp"
#include "Constants.hpp"
#include "Languages.hpp"

#include "../helpers/OS.hpp"
#include "../output/PNG.hpp"

#include <format>

#include <hyprutils/os/FileDescriptor.hpp>
#include <hyprutils/os/Process.hpp>
#include <hyprutils/string/String.hpp>
#include <unistd.h>

using namespace Hyprutils::OS;

constexpr const char*                        TESSERACT_BINARY = "tesseract";
constexpr const char*                        NOT_FOUND        = "tesseract not found, is it installed?";

std::expected<UP<OCR::IEngine>, std::string> OCR::CProcessEngine::find(const std::string& languages) {
    if (!OS::inPath(TESSERACT_BINARY))
        return std::unexpected(NOT_FOUND);

    return makeUnique<CProcessEngine>(languages);
}

std::expected<std::vector<std::string>, std::string> OCR::CProcessEngine::languages() {
    if (!OS::inPath(TESSERACT_BINARY))
        return std::unexpected(NOT_FOUND);

    CProcess process(TESSERACT_BINARY, {"--list-langs"});

    if (!process.runSync() || process.exitCode() != 0)
        return std::unexpected("couldn't list the languages of tesseract");

    return parseLanguageList(process.stdOut());
}

OCR::CProcessEngine::CProcessEngine(const std::string& languages) : m_languages(languages) {
    ;
}

std::expected<void, std::string> OCR::CProcessEngine::init() {
    return {};
}

OCR::CResult OCR::CProcessEngine::recognize(const Hyprtoolkit::SPixelBuffer& image) {
    const auto PNG = Output::encodePNG(image);
    if (!PNG)
        return std::unexpected(PNG.error());

    const auto FD = OS::memfdWith(*PNG);
    if (!FD)
        return std::unexpected(FD.error());

    // stdin is only for async processes
    CProcess process(TESSERACT_BINARY,
                     {std::format("/proc/{}/fd/{}", getpid(), FD->get()), "-", "-l", m_languages, "--psm", std::to_string(PAGE_SEGMENTATION), "--dpi", std::to_string(DPI)});

    if (!process.runSync())
        return std::unexpected("couldn't run tesseract");

    if (process.exitCode() != 0)
        return std::unexpected(std::format("tesseract failed: {}", Hyprutils::String::trim(process.stdErr())));

    return Hyprutils::String::trim(process.stdOut());
}

void OCR::CProcessEngine::cancel() {
    ; // there's no way to
}
