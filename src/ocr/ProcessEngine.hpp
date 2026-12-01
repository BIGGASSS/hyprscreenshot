#pragma once

#include "Engine.hpp"

#include "../helpers/Memory.hpp"

namespace OCR {
    // the tesseract binary. Loads the languages again each time, so it's a lot slower
    class CProcessEngine : public IEngine {
      public:
        // fails if there is no binary
        static std::expected<UP<IEngine>, std::string> find(const std::string& languages);

        // same as above
        static std::expected<std::vector<std::string>, std::string> languages();

        CProcessEngine(const std::string& languages);
        virtual ~CProcessEngine() = default;

        virtual std::expected<void, std::string> init();
        virtual CResult                          recognize(const Hyprtoolkit::SPixelBuffer& image);
        virtual void                             cancel();

      private:
        std::string m_languages;
    };
}
