#pragma once

#include "../helpers/Memory.hpp"

#include <cstdint>

#include <hyprtoolkit/types/LayoutTypes.hpp>
#include <hyprutils/math/Vector2D.hpp>

namespace Hyprtoolkit {
    class CRectangleElement;
    class IBackend;
    class IElement;
}

// a background with things in a line
class CFloatingBar {
  public:
    enum eDirection : uint8_t {
        DIRECTION_HORIZONTAL = 0,
        DIRECTION_VERTICAL,
    };

    // hidden at first
    CFloatingBar(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent, eDirection direction, Hyprtoolkit::eLayoutAlign align = Hyprtoolkit::HT_LAYOUT_ALIGN_CENTER);
    ~CFloatingBar() = default;

    void add(SP<Hyprtoolkit::IElement> element);

    // it's only there to be looked at
    void                      setClickThrough();

    Hyprutils::Math::Vector2D size() const;

    void                      show(const Hyprutils::Math::Vector2D& pos);
    void                      hide();

  private:
    SP<Hyprtoolkit::CRectangleElement> m_background;
    SP<Hyprtoolkit::IElement>          m_layout;
};
