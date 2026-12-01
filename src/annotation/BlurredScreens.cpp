#include "BlurredScreens.hpp"

#include "../capture/Capturer.hpp"
#include "../helpers/Blur.hpp"
#include "../helpers/Logger.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <random>
#include <utility>

#include <hyprtoolkit/core/Screencopy.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

// logical pixels that end up as one
constexpr double CELL_SIZE = 8;

// in cells
constexpr double BLUR_SIGMA = 1.5;

// out of 255. Small enough not to be seen, but a lot more than what's left of any details
constexpr float  NOISE_SIGMA = 3;

constexpr size_t COLORS          = 3;
constexpr size_t BYTES_PER_PIXEL = 4;

using CNoise = std::function<float()>;

// the sum of every color in a cell, and how many pixels it has
using CCells = std::array<Blur::SMask, COLORS + 1>;

// nobody should be able to guess it, so more than one number for a seed
static CNoise makeNoise() {
    std::random_device                             device;
    std::array<std::random_device::result_type, 8> entropy = {};
    std::ranges::generate(entropy, std::ref(device));

    std::seed_seq seed(entropy.begin(), entropy.end());

    return [generator = std::mt19937_64{seed}, distribution = std::normal_distribution<float>{0, NOISE_SIGMA}]() mutable { return distribution(generator); };
}

// not more than there are pixels
static double cellsFor(double size, double pixels) {
    return std::clamp(std::ceil(size / CELL_SIZE), 1.0, pixels);
}

static CCells sumCells(const SPixelBuffer& pixels, size_t width, size_t height) {
    const size_t W = pixels.size.x, H = pixels.size.y;

    CCells       cells;
    cells.fill({.width = width, .height = height, .data = std::vector<float>(width * height)});

    for (size_t y = 0; y < H; ++y) {
        const size_t ROW = (y * height / H) * width;

        for (size_t x = 0; x < W; ++x) {
            const size_t CELL  = ROW + (x * width / W);
            const size_t PIXEL = ((y * W) + x) * BYTES_PER_PIXEL;

            for (size_t c = 0; c < COLORS; ++c) {
                cells[c].data[CELL] += pixels.data[PIXEL + c];
            }

            cells[COLORS].data[CELL] += 1;
        }
    }

    return cells;
}

static SPixelBuffer blur(const SPixelBuffer& pixels, const Vector2D& size) {
    auto cells = sumCells(pixels, size.x, size.y);
    auto noise = makeNoise();

    for (auto& c : cells) {
        Blur::gaussian(c, BLUR_SIGMA);
    }

    const auto&  COUNTS = cells[COLORS].data;
    SPixelBuffer result = {.size = size, .data = std::vector<uint8_t>(COUNTS.size() * BYTES_PER_PIXEL, 255)};

    for (size_t i = 0; i < COUNTS.size(); ++i) {
        for (size_t c = 0; c < COLORS; ++c) {
            // the counts were blurred as well, so the edges don't get darker.
            // The noise has to come after the blur, and before it's scaled up, so that it can't be averaged out.
            const float VALUE = (cells[c].data[i] / COUNTS[i]) + noise();

            result.data[(i * BYTES_PER_PIXEL) + c] = std::clamp(std::round(VALUE), 0.F, 255.F);
        }
    }

    return result;
}

CBlurredScreens::CBlurredScreens(SP<std::vector<SCapture>> captures) : m_captures(captures) {
    ;
}

void CBlurredScreens::prepare() {
    if (m_prepared)
        return;

    m_prepared = true;

    for (const auto& c : *m_captures) {
        const auto PIXELS = c.frame->readPixels();
        if (!PIXELS) {
            g_logger->log(LOG_ERR, "Couldn't read the pixels of a capture, it can't be blurred");
            continue;
        }

        const Vector2D SIZE  = {cellsFor(c.box.w, PIXELS->size.x), cellsFor(c.box.h, PIXELS->size.y)};
        const auto     SMALL = blur(*PIXELS, SIZE);

        m_screens.emplace_back(SScreen{
            .box      = c.box,
            .surfaces = {surfaceFor(SMALL, CHANNELS_BGRA), surfaceFor(SMALL, CHANNELS_RGBA)},
        });
    }
}

CBlurredScreens::CSurface CBlurredScreens::surfaceFor(const SPixelBuffer& pixels, eChannels channels) {
    const size_t W = pixels.size.x, H = pixels.size.y;

    CSurface     surface = {cairo_image_surface_create(CAIRO_FORMAT_ARGB32, W, H), &cairo_surface_destroy};
    if (cairo_surface_status(surface.get()) != CAIRO_STATUS_SUCCESS)
        return surface;

    cairo_surface_flush(surface.get());

    const auto   DATA   = cairo_image_surface_get_data(surface.get());
    const size_t STRIDE = cairo_image_surface_get_stride(surface.get());

    for (size_t y = 0; y < H; ++y) {
        for (size_t x = 0; x < W; ++x) {
            const auto FROM = pixels.data.begin() + sc<ptrdiff_t>(((y * W) + x) * BYTES_PER_PIXEL);
            const auto TO   = DATA + (y * STRIDE) + (x * BYTES_PER_PIXEL);

            std::copy_n(FROM, BYTES_PER_PIXEL, TO);

            if (channels == CHANNELS_BGRA)
                std::swap(TO[0], TO[2]);
        }
    }

    cairo_surface_mark_dirty(surface.get());
    return surface;
}

void CBlurredScreens::draw(const SDrawTarget& target, const CBox& box) const {
    cairo_save(target.cairo);

    // what's below would shine through the edges
    cairo_set_antialias(target.cairo, CAIRO_ANTIALIAS_NONE);

    cairo_set_source_rgb(target.cairo, 0, 0, 0);
    cairo_rectangle(target.cairo, box.x, box.y, box.w, box.h);
    cairo_fill(target.cairo);

    for (const auto& s : m_screens) {
        const auto VISIBLE = s.box.intersection(box);

        if (!VISIBLE.empty())
            drawScreen(target, s, VISIBLE);
    }

    cairo_restore(target.cairo);
}

void CBlurredScreens::drawScreen(const SDrawTarget& target, const SScreen& screen, const CBox& box) {
    const auto& SURFACE = screen.surfaces[target.channels];

    // would break the context
    if (cairo_surface_status(SURFACE.get()) != CAIRO_STATUS_SUCCESS)
        return;

    const Vector2D SIZE = {cairo_image_surface_get_width(SURFACE.get()), cairo_image_surface_get_height(SURFACE.get())};

    cairo_set_source_surface(target.cairo, SURFACE.get(), 0, 0);

    // from the layout to the surface
    cairo_matrix_t matrix;
    cairo_matrix_init_scale(&matrix, SIZE.x / screen.box.w, SIZE.y / screen.box.h);
    cairo_matrix_translate(&matrix, -screen.box.x, -screen.box.y);

    const auto PATTERN = cairo_get_source(target.cairo);
    cairo_pattern_set_matrix(PATTERN, &matrix);
    cairo_pattern_set_filter(PATTERN, CAIRO_FILTER_BILINEAR);
    cairo_pattern_set_extend(PATTERN, CAIRO_EXTEND_PAD);

    cairo_rectangle(target.cairo, box.x, box.y, box.w, box.h);
    cairo_fill(target.cairo);
}
