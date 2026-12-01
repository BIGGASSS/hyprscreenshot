#pragma once

#include "DrawTarget.hpp"

#include "../helpers/Memory.hpp"

#include <array>
#include <cstddef>
#include <memory>
#include <random>
#include <vector>

#include <cairo/cairo.h>
#include <hyprutils/math/Box.hpp>

struct SCapture;

namespace Hyprtoolkit {
    struct SPixelBuffer;
}

// what the captures look like blurred
class CBlurredScreens {
  public:
    CBlurredScreens(SP<std::vector<SCapture>> captures);
    ~CBlurredScreens() = default;

    // only does something once. Reads the captures, which waits for the gpu, so never while drawing
    void prepare();

    // what couldn't be blurred is black
    void draw(const SDrawTarget& target, const Hyprutils::Math::CBox& box) const;

  private:
    using CSurface = std::unique_ptr<cairo_surface_t, decltype(&cairo_surface_destroy)>;

    static constexpr size_t CHANNEL_ORDERS = 2;

    struct SScreen {
        Hyprutils::Math::CBox box;

        // a lot smaller than the screen, one for each of eChannels
        std::array<CSurface, CHANNEL_ORDERS> surfaces;
    };

    static CSurface           makeGrain(std::mt19937_64& generator);
    static CSurface           surfaceFor(const Hyprtoolkit::SPixelBuffer& pixels, eChannels channels);
    void                      drawScreen(const SDrawTarget& target, const SScreen& screen, const Hyprutils::Math::CBox& box) const;
    void                      drawGrain(const SDrawTarget& target) const;

    SP<std::vector<SCapture>> m_captures;
    std::vector<SScreen>      m_screens;
    CSurface                  m_grain    = {nullptr, &cairo_surface_destroy};
    bool                      m_prepared = false;
};
