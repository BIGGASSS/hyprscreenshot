#include "Annotate.hpp"
#include "Cairo.hpp"
#include "Compose.hpp"

#include "../annotation/Annotations.hpp"
#include "../annotation/Draw.hpp"

void Output::annotate(SComposition& composition, const std::vector<SStroke>& strokes) {
    const auto CAIRO = cairoFor(composition.image);

    cairo_set_operator(CAIRO.get(), CAIRO_OPERATOR_ATOP);
    cairo_scale(CAIRO.get(), composition.scale, composition.scale);
    cairo_translate(CAIRO.get(), -composition.origin.x, -composition.origin.y);

    Annotation::draw(CAIRO.get(), strokes, {composition.origin, composition.image.size / composition.scale}, Annotation::CHANNELS_RGBA);
}
