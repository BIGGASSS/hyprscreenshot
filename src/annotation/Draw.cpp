#include "Draw.hpp"
#include "Annotations.hpp"

using namespace Hyprutils::Math;

static void drawStroke(cairo_t* cairo, const SStroke& stroke, Annotation::eChannels channels) {
    const auto& COLOR = stroke.color;

    if (channels == Annotation::CHANNELS_RGBA)
        cairo_set_source_rgba(cairo, COLOR.b, COLOR.g, COLOR.r, COLOR.a);
    else
        cairo_set_source_rgba(cairo, COLOR.r, COLOR.g, COLOR.b, COLOR.a);

    cairo_set_line_width(cairo, stroke.width);
    cairo_set_line_cap(cairo, CAIRO_LINE_CAP_ROUND);
    cairo_set_line_join(cairo, CAIRO_LINE_JOIN_ROUND);

    // one that goes nowhere is a dot
    cairo_move_to(cairo, stroke.points.front().x, stroke.points.front().y);
    for (const auto& p : stroke.points) {
        cairo_line_to(cairo, p.x, p.y);
    }

    cairo_stroke(cairo);
}

void Annotation::draw(cairo_t* cairo, const std::vector<SStroke>& strokes, const CBox& region, eChannels channels) {
    for (const auto& s : strokes) {
        if (!s.bounds().overlaps(region))
            continue;

        drawStroke(cairo, s, channels);
    }
}
