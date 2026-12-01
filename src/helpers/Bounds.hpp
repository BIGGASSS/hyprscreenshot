#pragma once

#include <vector>

#include <hyprutils/math/Box.hpp>

// the smallest box around all of them
Hyprutils::Math::CBox boundsOf(const std::vector<Hyprutils::Math::CBox>& boxes);
