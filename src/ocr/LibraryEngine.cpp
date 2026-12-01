#include "LibraryEngine.hpp"
#include "Constants.hpp"

#include <format>

#include <dlfcn.h>
#include <hyprtoolkit/core/Screencopy.hpp>
#include <hyprutils/string/String.hpp>

using namespace Hyprtoolkit;

constexpr const char* LIBRARY = "libtesseract.so.5";

constexpr int         BYTES_PER_PIXEL = 4;

// L_SEVERITY_NONE, for leptonica
constexpr int SEVERITY_NONE = 6;

// a part of tesseract/capi.h
struct OCR::STesseract {
    void* (*create)()                                                                                                  = nullptr;
    void (*destroy)(void* api)                                                                                         = nullptr;
    int (*init)(void* api, const char* datapath, const char* language)                                                 = nullptr;
    int (*setVariable)(void* api, const char* name, const char* value)                                                 = nullptr;
    void (*setPageSegMode)(void* api, int mode)                                                                        = nullptr;
    void (*setImage)(void* api, const unsigned char* data, int width, int height, int bytesPerPixel, int bytesPerLine) = nullptr;
    void (*setSourceResolution)(void* api, int ppi)                                                                    = nullptr;
    int (*recognize)(void* api, void* monitor)                                                                         = nullptr;
    char* (*getText)(void* api)                                                                                        = nullptr;
    void (*destroyText)(const char* text)                                                                              = nullptr;
    void* (*createMonitor)()                                                                                           = nullptr;
    void (*destroyMonitor)(void* monitor)                                                                              = nullptr;
    void (*setCancelFunc)(void* monitor, bool (*fn)(void* data, int words))                                            = nullptr;
    void (*setCancelThis)(void* monitor, void* data)                                                                   = nullptr;

    // from leptonica, which tesseract uses. Might not be there
    int (*setMsgSeverity)(int severity) = nullptr;

    // whether all that's needed is there
    bool resolve(void* library);
};

template <typename T>
static bool resolveSymbol(void* library, const char* name, T& to) {
    to = rc<T>(dlsym(library, name));
    return to;
}

bool OCR::STesseract::resolve(void* library) {
    resolveSymbol(library, "setMsgSeverity", setMsgSeverity);

    return resolveSymbol(library, "TessBaseAPICreate", create) && resolveSymbol(library, "TessBaseAPIDelete", destroy) && resolveSymbol(library, "TessBaseAPIInit3", init) &&
        resolveSymbol(library, "TessBaseAPISetVariable", setVariable) && resolveSymbol(library, "TessBaseAPISetPageSegMode", setPageSegMode) &&
        resolveSymbol(library, "TessBaseAPISetImage", setImage) && resolveSymbol(library, "TessBaseAPISetSourceResolution", setSourceResolution) &&
        resolveSymbol(library, "TessBaseAPIRecognize", recognize) && resolveSymbol(library, "TessBaseAPIGetUTF8Text", getText) &&
        resolveSymbol(library, "TessDeleteText", destroyText) && resolveSymbol(library, "TessMonitorCreate", createMonitor) &&
        resolveSymbol(library, "TessMonitorDelete", destroyMonitor) && resolveSymbol(library, "TessMonitorSetCancelFunc", setCancelFunc) &&
        resolveSymbol(library, "TessMonitorSetCancelThis", setCancelThis);
}

static bool isCancelled(void* cancelled, int words) {
    return *sc<std::atomic<bool>*>(cancelled);
}

std::expected<UP<OCR::IEngine>, std::string> OCR::CLibraryEngine::load(const std::string& languages) {
    // never unloaded, it might have started threads
    const auto LIB = dlopen(LIBRARY, RTLD_LAZY | RTLD_LOCAL | RTLD_NODELETE);
    if (!LIB)
        return std::unexpected(dlerror());

    auto tesseract = makeUnique<STesseract>();
    if (!tesseract->resolve(LIB))
        return std::unexpected(std::format("{} doesn't have everything that's needed", LIBRARY));

    return makeUnique<CLibraryEngine>(std::move(tesseract), languages);
}

OCR::CLibraryEngine::CLibraryEngine(UP<STesseract>&& tesseract, const std::string& languages) :
    m_tesseract(std::move(tesseract)), m_api(m_tesseract->create(), m_tesseract->destroy), m_languages(languages) {
    ;
}

OCR::CLibraryEngine::~CLibraryEngine() = default;

std::expected<void, std::string> OCR::CLibraryEngine::init() {
    if (m_tesseract->init(m_api.get(), nullptr, m_languages.c_str()) != 0)
        return std::unexpected(std::format("couldn't load \"{}\"", m_languages));

    m_tesseract->setPageSegMode(m_api.get(), PAGE_SEGMENTATION);

    // it complains if there is no text. Not any earlier, so that it tells which language is missing
    m_tesseract->setVariable(m_api.get(), "debug_file", "/dev/null");

    if (m_tesseract->setMsgSeverity)
        m_tesseract->setMsgSeverity(SEVERITY_NONE);

    return {};
}

OCR::CResult OCR::CLibraryEngine::recognize(const SPixelBuffer& image) {
    const int     WIDTH = image.size.x;

    const CHandle MONITOR = {m_tesseract->createMonitor(), m_tesseract->destroyMonitor};
    m_tesseract->setCancelFunc(MONITOR.get(), isCancelled);
    m_tesseract->setCancelThis(MONITOR.get(), &m_cancelled);

    m_tesseract->setImage(m_api.get(), image.data.data(), WIDTH, image.size.y, BYTES_PER_PIXEL, WIDTH * BYTES_PER_PIXEL);
    m_tesseract->setSourceResolution(m_api.get(), DPI);

    if (m_tesseract->recognize(m_api.get(), MONITOR.get()) != 0)
        return std::unexpected("couldn't recognize anything");

    const std::unique_ptr<char, void (*)(const char*)> TEXT = {m_tesseract->getText(m_api.get()), m_tesseract->destroyText};
    if (!TEXT)
        return std::unexpected("couldn't get the text");

    return Hyprutils::String::trim(TEXT.get());
}

void OCR::CLibraryEngine::cancel() {
    m_cancelled = true;
}
