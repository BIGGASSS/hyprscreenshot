#include "Annotate.hpp"
#include "Cairo.hpp"
#include "Compose.hpp"

#include "../annotation/Annotations.hpp"
#include "../annotation/DrawTarget.hpp"

void Output::annotate(SComposition& composition, const CAnnotations& annotations) {
    const auto CAIRO = cairoFor(composition.image);

    cairo_set_operator(CAIRO.get(), CAIRO_OPERATOR_ATOP);
    cairo_scale(CAIRO.get(), composition.scale, composition.scale);
    cairo_translate(CAIRO.get(), -composition.origin.x, -composition.origin.y);

    annotations.draw({
        .cairo    = CAIRO.get(),
        .region   = {composition.origin, composition.image.size / composition.scale},
        .channels = CHANNELS_RGBA,
    });
}
