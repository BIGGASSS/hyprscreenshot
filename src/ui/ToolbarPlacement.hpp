#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include <hyprutils/math/Box.hpp>
#include <hyprutils/math/Vector2D.hpp>

namespace UI {
    // where it is on the selection. At its right end, if not said otherwise
    enum eToolbarSide : uint8_t {
        TOOLBAR_SIDE_BOTTOM = 0,
        TOOLBAR_SIDE_RIGHT,
        TOOLBAR_SIDE_TOP,
        TOOLBAR_SIDE_TOP_LEFT,
        TOOLBAR_SIDE_LEFT,
    };

    // outside of the selection if there is space. Always within one screen, and if possible not on what's occupied.
    // Nullopt if the selection is on no screen.
    std::optional<Hyprutils::Math::CBox> placeToolbar(eToolbarSide side, const Hyprutils::Math::CBox& selection, const std::vector<Hyprutils::Math::CBox>& screens,
                                                      const Hyprutils::Math::Vector2D& size, const std::vector<Hyprutils::Math::CBox>& occupied = {});

    // same as above, but nullopt if it can't be outside without being on what's occupied
    std::optional<Hyprutils::Math::CBox> placeOutside(eToolbarSide side, const Hyprutils::Math::CBox& selection, const std::vector<Hyprutils::Math::CBox>& screens,
                                                      const Hyprutils::Math::Vector2D& size, const std::vector<Hyprutils::Math::CBox>& occupied = {});

    // the bottom right one of the screen with the end of the selection. Nullopt if that's on no screen
    std::optional<Hyprutils::Math::CBox> placeInCorner(const Hyprutils::Math::CBox& selection, const std::vector<Hyprutils::Math::CBox>& screens,
                                                       const Hyprutils::Math::Vector2D& size);

    // within the screen, and at the same end as what it's above
    Hyprutils::Math::CBox placeAbove(const Hyprutils::Math::CBox& box, const Hyprutils::Math::CBox& screen, const Hyprutils::Math::Vector2D& size);

    // whether it was probably meant for one of them
    bool isNextTo(const Hyprutils::Math::Vector2D& pos, const std::vector<Hyprutils::Math::CBox>& toolbars);
}
