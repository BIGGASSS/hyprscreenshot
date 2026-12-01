#pragma once

#include "../helpers/Memory.hpp"

#include <expected>
#include <string>
#include <vector>

namespace Hyprtoolkit {
    struct SPixelBuffer;
}

namespace OCR {
    using CResult = std::expected<std::string, std::string>;

    // everything but cancel() has to be called from the same thread, and takes a while
    class IEngine {
      public:
        virtual ~IEngine() = default;

        // before anything is recognized
        virtual std::expected<void, std::string> init() = 0;

        virtual CResult                          recognize(const Hyprtoolkit::SPixelBuffer& image) = 0;

        // it's not needed anymore. If it can, it stops recognizing. From any thread
        virtual void cancel() = 0;

      protected:
        IEngine() = default;
    };

    // whichever is available, the fastest one first
    std::expected<UP<IEngine>, std::string> makeEngine(const std::string& languages);

    // what can be recognized with the languages that are installed
    std::expected<std::vector<std::string>, std::string> availableLanguages();
}
