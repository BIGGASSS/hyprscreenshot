#pragma once

#include <optional>
#include <vector>

#include <hyprutils/math/Box.hpp>
#include <hyprutils/math/Vector2D.hpp>

namespace UI {
    // at the bottom right corner of the selection, outside of it if there is space. Always within one screen,
    // nullopt if the selection is on none.
    std::optional<Hyprutils::Math::CBox> placeToolbar(const Hyprutils::Math::CBox& selection, const std::vector<Hyprutils::Math::CBox>& screens,
                                                      const Hyprutils::Math::Vector2D& size);
}
