#include "TextImage.hpp"

#include "helpers/Memory.hpp"
#include "output/Cairo.hpp"

using namespace Hyprtoolkit;

SPixelBuffer imageOf(const std::string& text, double fontSize) {
    constexpr size_t WIDTH = 600, HEIGHT = 100;

    SPixelBuffer     image = {
        .size = {sc<double>(WIDTH), sc<double>(HEIGHT)},
        .data = std::vector<uint8_t>(WIDTH * HEIGHT * 4, 255),
    };

    const auto CAIRO = Output::cairoFor(image);
    cairo_set_source_rgb(CAIRO.get(), 0, 0, 0);
    cairo_set_font_size(CAIRO.get(), fontSize);
    cairo_move_to(CAIRO.get(), 20, 60);
    cairo_show_text(CAIRO.get(), text.c_str());

    return image;
}
