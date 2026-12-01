#pragma once

#include "Engine.hpp"

#include "../helpers/Memory.hpp"

#include <atomic>
#include <memory>

namespace OCR {
    struct STesseract;

    // libtesseract, loaded while running so that it's not needed without OCR
    class CLibraryEngine : public IEngine {
      public:
        // fails if there is no library
        static std::expected<UP<IEngine>, std::string> load(const std::string& languages);

        // same as above. Doesn't load any of them, so it's fast
        static std::expected<std::vector<std::string>, std::string> languages();

        CLibraryEngine(UP<STesseract>&& tesseract, const std::string& languages);
        virtual ~CLibraryEngine();

        virtual std::expected<void, std::string> init();
        virtual CResult                          recognize(const Hyprtoolkit::SPixelBuffer& image);
        virtual void                             cancel();

      private:
        using CHandle = std::unique_ptr<void, void (*)(void*)>;

        UP<STesseract>    m_tesseract;
        CHandle           m_api;
        std::string       m_languages;
        std::atomic<bool> m_cancelled = false;
    };
}
