#include "Decorations.hpp"
#include "Cairo.hpp"

#include "../helpers/Blur.hpp"
#include "../helpers/Memory.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>
#include <numbers>
#include <ranges>
#include <vector>

#include <hyprtoolkit/core/Screencopy.hpp>
#include <hyprutils/string/String.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr double                          DEFAULT_ROUNDING = 12;
constexpr double                          DEFAULT_SHADOW   = 12;
constexpr double                          MAX_SIZE         = 200;

constexpr float                           SHADOW_OPACITY = 0.8F;
constexpr double                          SHADOW_OFFSET  = 2;

constexpr int                             BYTES_PER_PIXEL = 4;

static std::expected<double, std::string> parseSize(std::string_view str) {
    double size           = 0;
    const auto [ptr, err] = std::from_chars(str.data(), str.data() + str.size(), size);

    if (err != std::errc{} || ptr != str.data() + str.size() || !(size >= 0 && size <= MAX_SIZE))
        return std::unexpected(std::format("\"{}\" is not a size between 0 and {}", str, MAX_SIZE));

    return size;
}

std::expected<Output::SDecorations, std::string> Output::parseDecorations(std::string_view str) {
    SDecorations result;

    for (const auto& part : std::views::split(str, ',')) {
        const auto PART   = Hyprutils::String::trim(std::string_view{part});
        const auto EQUALS = PART.find('=');
        const auto NAME   = PART.substr(0, EQUALS);

        if (NAME != "round" && NAME != "shadow")
            return std::unexpected(std::format("unknown decoration \"{}\"", NAME));

        auto&                              target = NAME == "round" ? result.rounding : result.shadow;
        std::expected<double, std::string> size   = NAME == "round" ? DEFAULT_ROUNDING : DEFAULT_SHADOW;

        if (EQUALS != std::string::npos)
            size = parseSize(std::string_view{PART}.substr(EQUALS + 1));

        if (!size)
            return std::unexpected(size.error());

        target = *size;
    }

    return result;
}

static void roundCorners(SPixelBuffer& image, double rounding) {
    const auto [W, H]       = image.size;
    const double     RADIUS = std::min({rounding, W / 2, H / 2});
    const auto       CAIRO  = Output::cairoFor(image);

    constexpr double QUARTER = std::numbers::pi / 2;

    cairo_arc(CAIRO.get(), W - RADIUS, RADIUS, RADIUS, -QUARTER, 0);
    cairo_arc(CAIRO.get(), W - RADIUS, H - RADIUS, RADIUS, 0, QUARTER);
    cairo_arc(CAIRO.get(), RADIUS, H - RADIUS, RADIUS, QUARTER, QUARTER * 2);
    cairo_arc(CAIRO.get(), RADIUS, RADIUS, RADIUS, QUARTER * 2, QUARTER * 3);
    cairo_close_path(CAIRO.get());

    // clears what's not in the path
    cairo_set_operator(CAIRO.get(), CAIRO_OPERATOR_DEST_IN);
    cairo_fill(CAIRO.get());
}

static void addShadow(SPixelBuffer& image, double sigma, double offset) {
    const size_t W = image.size.x, H = image.size.y;
    const size_t BORDER = std::round(sigma * 2);
    const size_t OFFSET = std::min<size_t>(std::round(offset), BORDER);

    Blur::SMask  mask = {.width = W + (BORDER * 2), .height = H + (BORDER * 2)};
    mask.data.resize(mask.width * mask.height);

    for (size_t y = 0; y < H; ++y) {
        for (size_t x = 0; x < W; ++x) {
            mask.data[((y + BORDER) * mask.width) + x + BORDER] = image.data[(((y * W) + x) * BYTES_PER_PIXEL) + 3];
        }
    }

    Blur::gaussian(mask, sigma);

    // the shadow takes up everything, so the image is what's moved
    const size_t IMAGE_POS = BORDER - OFFSET;

    SPixelBuffer result = {
        .size = {sc<double>(mask.width), sc<double>(mask.height)},
        .data = std::vector<uint8_t>(mask.data.size() * BYTES_PER_PIXEL),
    };

    for (size_t i = 0; i < mask.data.size(); ++i) {
        result.data[(i * BYTES_PER_PIXEL) + 3] = std::round(mask.data[i] * SHADOW_OPACITY);
    }

    for (size_t y = 0; y < H; ++y) {
        for (size_t x = 0; x < W; ++x) {
            const auto FROM = image.data.begin() + sc<ptrdiff_t>(((y * W) + x) * BYTES_PER_PIXEL);
            const auto TO   = result.data.begin() + sc<ptrdiff_t>((((y + IMAGE_POS) * mask.width) + x + IMAGE_POS) * BYTES_PER_PIXEL);

            // the shadow is black
            const uint32_t BELOW = TO[3];
            std::copy_n(FROM, 3, TO);
            TO[3] = FROM[3] + (((BELOW * (255 - FROM[3])) + 127) / 255);
        }
    }

    image = std::move(result);
}

void Output::decorate(SPixelBuffer& image, const SDecorations& decorations, double scale) {
    if (decorations.rounding.value_or(0) > 0)
        roundCorners(image, *decorations.rounding * scale);

    if (decorations.shadow.value_or(0) > 0)
        addShadow(image, *decorations.shadow * scale, SHADOW_OFFSET * scale);
}
