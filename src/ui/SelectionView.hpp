#pragma once

#include "../helpers/Memory.hpp"

#include <array>
#include <cstddef>
#include <optional>

#include <hyprutils/math/Box.hpp>

namespace Hyprtoolkit {
    class CRectangleElement;
    class IBackend;
    class IElement;
}

// the part of the selection that's on one screen
class CSelectionView {
  public:
    CSelectionView(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent, const Hyprutils::Math::CBox& screen);
    ~CSelectionView() = default;

    void update(const std::optional<Hyprutils::Math::CBox>& selection);

  private:
    // top, bottom, left, right
    static constexpr size_t SIDES = 4;

    using CSides = std::array<SP<Hyprtoolkit::CRectangleElement>, SIDES>;

    void                  place(const SP<Hyprtoolkit::CRectangleElement>& rect, const Hyprutils::Math::CBox& box);

    Hyprutils::Math::CBox m_screen;

    // everything around the selection
    CSides m_dim;
    CSides m_border;
};
