#include "Compose.hpp"

#include <algorithm>
#include <iterator>
#include <memory>

#include <pixman.h>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

using CPixmanImage = std::unique_ptr<pixman_image_t, decltype(&pixman_image_unref)>;

constexpr int       BYTES_PER_PIXEL = 4;

static CPixmanImage imageFor(SPixelBuffer& buffer, pixman_format_code_t format) {
    const int  WIDTH = buffer.size.x;
    const auto DATA  = rc<uint32_t*>(buffer.data.data());

    return {pixman_image_create_bits_no_clear(format, WIDTH, buffer.size.y, DATA, WIDTH * BYTES_PER_PIXEL), &pixman_image_unref};
}

static bool draw(SPixelBuffer& canvas, SPixelBuffer& pixels, const CBox& to) {
    // an output has nothing to be transparent over
    const auto SRC = imageFor(pixels, PIXMAN_x8b8g8r8);
    const auto DST = imageFor(canvas, PIXMAN_a8b8g8r8);

    if (!SRC || !DST)
        return false;

    if (pixels.size != to.size()) {
        pixman_transform_t transform;
        pixman_transform_init_scale(&transform, pixman_double_to_fixed(pixels.size.x / to.w), pixman_double_to_fixed(pixels.size.y / to.h));

        pixman_image_set_transform(SRC.get(), &transform);
        pixman_image_set_filter(SRC.get(), PIXMAN_FILTER_BILINEAR, nullptr, 0);
        pixman_image_set_repeat(SRC.get(), PIXMAN_REPEAT_PAD);
    }

    pixman_image_composite32(PIXMAN_OP_SRC, SRC.get(), nullptr, DST.get(), 0, 0, 0, 0, to.x, to.y, to.w, to.h);
    return true;
}

static Vector2D scaleOf(const SCapture& capture) {
    return capture.frame->size() / capture.box.size();
}

std::expected<Output::SComposition, std::string> Output::compose(const CBox& box, const std::vector<SCapture>& captures) {
    std::vector<SCapture> visible;
    std::ranges::copy_if(captures, std::back_inserter(visible), [&box](const auto& c) { return !c.box.intersection(box).empty(); });

    if (visible.empty())
        return std::unexpected("nothing is selected");

    const auto REFERENCE = *std::ranges::max_element(visible, {}, [](const auto& c) { return scaleOf(c).x; });

    // relative to the reference, so that its pixels aren't resampled
    const auto   TO_PIXELS = [&](const CBox& b, const SCapture& c) { return b.copy().translate(-c.box.pos()).scale(scaleOf(c)).round(); };

    const auto   CANVAS_BOX = TO_PIXELS(box, REFERENCE);
    const auto   SIZE       = CANVAS_BOX.size();

    SPixelBuffer canvas = {
        .size = SIZE,
        .data = std::vector<uint8_t>(sc<size_t>(SIZE.x) * sc<size_t>(SIZE.y) * BYTES_PER_PIXEL),
    };

    for (const auto& c : visible) {
        const auto PART = c.box.intersection(box);
        const auto TO   = TO_PIXELS(PART, REFERENCE).translate(-CANVAS_BOX.pos());
        const auto FROM = TO_PIXELS(PART, c);

        // a sliver that's less than half of a pixel
        if (TO.empty() || FROM.empty())
            continue;

        auto pixels = c.frame->readPixels(FROM);
        if (!pixels)
            return std::unexpected("couldn't read the pixels of a capture");

        if (!draw(canvas, *pixels, TO))
            return std::unexpected("couldn't draw a capture");
    }

    const auto SCALE = scaleOf(REFERENCE);

    return SComposition{
        .image  = std::move(canvas),
        .origin = REFERENCE.box.pos() + (CANVAS_BOX.pos() / SCALE),
        .scale  = SCALE.x,
    };
}
