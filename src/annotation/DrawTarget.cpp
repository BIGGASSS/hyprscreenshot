#include "DrawTarget.hpp"
#include "Annotation.hpp"

void SDrawTarget::setColor(const Hyprtoolkit::CHyprColor& color) const {
    if (channels == CHANNELS_RGBA)
        cairo_set_source_rgba(cairo, color.b, color.g, color.r, color.a);
    else
        cairo_set_source_rgba(cairo, color.r, color.g, color.b, color.a);
}

void SDrawTarget::setStyle(const SAnnotationStyle& style) const {
    setColor(style.color);

    cairo_set_line_width(cairo, style.width);
    cairo_set_line_cap(cairo, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_join(cairo, CAIRO_LINE_JOIN_ROUND);
}
