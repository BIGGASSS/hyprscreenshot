#pragma once

#include <cstdint>

#include <cairo/cairo.h>
#include <hyprutils/math/Box.hpp>

struct SAnnotationStyle;

namespace Hyprtoolkit {
    class CHyprColor;
}

enum eChannels : uint8_t {
    // what cairo thinks it is
    CHANNELS_BGRA = 0,
    CHANNELS_RGBA,
};

// where annotations are drawn to
struct SDrawTarget {
    // in the layout of all outputs
    cairo_t* cairo = nullptr;

    // what has to be drawn
    Hyprutils::Math::CBox region;

    eChannels             channels = CHANNELS_BGRA;

    void                  setColor(const Hyprtoolkit::CHyprColor& color) const;

    // the color, and how lines look
    void setStyle(const SAnnotationStyle& style) const;
};
