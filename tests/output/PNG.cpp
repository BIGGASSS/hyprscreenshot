#include "output/PNG.hpp"
#include "helpers/Memory.hpp"

#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>
#include <png.h>

using namespace Hyprtoolkit;

TEST(PNG, survivesARoundTrip) {
    SPixelBuffer image = {.size = {61, 37}};
    for (size_t i = 0; i < sc<size_t>(61 * 37 * 4); ++i) {
        image.data.emplace_back(i * 7);
    }

    const auto PNG = Output::encodePNG(image);
    ASSERT_TRUE(PNG) << PNG.error();

    png_image decoded = {};
    decoded.version   = PNG_IMAGE_VERSION;
    ASSERT_TRUE(png_image_begin_read_from_memory(&decoded, PNG->data(), PNG->size()));
    EXPECT_EQ(decoded.width, 61);
    EXPECT_EQ(decoded.height, 37);

    decoded.format = PNG_FORMAT_RGBA;
    std::vector<uint8_t> pixels(PNG_IMAGE_SIZE(decoded));
    ASSERT_TRUE(png_image_finish_read(&decoded, nullptr, pixels.data(), 0, nullptr));
    EXPECT_EQ(pixels, image.data);
}

TEST(PNG, emptyImageFails) {
    EXPECT_FALSE(Output::encodePNG({}));
}
