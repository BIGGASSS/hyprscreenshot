#pragma once

#include <cstdint>
#include <vector>

#include <cairo/cairo.h>
#include <hyprutils/math/Box.hpp>

struct SStroke;

namespace Annotation {
    enum eChannels : uint8_t {
        // what cairo thinks it is
        CHANNELS_BGRA = 0,
        CHANNELS_RGBA,
    };

    // only what's in the region. The context has to be in the layout of all outputs.
    void draw(cairo_t* cairo, const std::vector<SStroke>& strokes, const Hyprutils::Math::CBox& region, eChannels channels);
}
