#pragma once

#include "../helpers/Memory.hpp"

#include <functional>

#include <cairo/cairo.h>
#include <hyprutils/math/Vector2D.hpp>

namespace Hyprtoolkit {
    class CRectangleElement;
    class IBackend;
    class IElement;
}

// a small square with something drawn onto it
class CBarButton {
  public:
    // draws onto a square with sides of 1
    using DrawFn = std::function<void(cairo_t*)>;

    // for drawing with the color of text
    static DrawFn withTextColor(SP<Hyprtoolkit::IBackend> backend, DrawFn&& draw);

    CBarButton(SP<Hyprtoolkit::IBackend> backend, DrawFn&& draw, std::function<void()>&& onClick);
    ~CBarButton() = default;

    CBarButton(const CBarButton&) = delete;
    CBarButton(CBarButton&&)      = delete;

    SP<Hyprtoolkit::IElement> element() const;

    void                      setSelected(bool selected);

  private:
    SP<Hyprtoolkit::CRectangleElement> m_background;

    bool                               m_selected = false;
    bool                               m_hovered  = false;
};
