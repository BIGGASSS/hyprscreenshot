#pragma once

#include <cstdint>
#include <expected>
#include <string>
#include <vector>

namespace Hyprtoolkit {
    struct SPixelBuffer;
}

namespace Output {
    std::expected<std::vector<uint8_t>, std::string> encodePNG(const Hyprtoolkit::SPixelBuffer& image);
}
