#include "PNG.hpp"

#include "../helpers/Memory.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>
#include <hyprutils/utils/ScopeGuard.hpp>
#include <png.h>

using namespace Hyprtoolkit;

std::expected<std::vector<uint8_t>, std::string> Output::encodePNG(const SPixelBuffer& image) {
    png_image png = {};
    png.version   = PNG_IMAGE_VERSION;
    png.width     = sc<png_uint_32>(image.size.x);
    png.height    = sc<png_uint_32>(image.size.y);
    png.format    = PNG_FORMAT_RGBA;
    png.flags     = PNG_IMAGE_FLAG_FAST; // a lot faster, and not much bigger

    const Hyprutils::Utils::CScopeGuard GUARD([&png] { png_image_free(&png); });

    // the most it can be, asking for the real size means compressing twice
    png_alloc_size_t     size = PNG_IMAGE_PNG_SIZE_MAX(png);
    std::vector<uint8_t> result(size);

    if (!png_image_write_to_memory(&png, result.data(), &size, 0, image.data.data(), 0, nullptr))
        return std::unexpected(png.message);

    result.resize(size);
    return result;
}
