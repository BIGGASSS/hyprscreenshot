#include "Bounds.hpp"

#include <algorithm>

#include <hyprutils/math/Vector2D.hpp>

using namespace Hyprutils::Math;

CBox boundsOf(const std::vector<CBox>& boxes) {
    if (boxes.empty())
        return {};

    Vector2D min = boxes.front().pos();
    Vector2D max = boxes.front().extent();

    for (const auto& b : boxes) {
        min = {std::min(min.x, b.x), std::min(min.y, b.y)};
        max = max.getComponentMax(b.extent());
    }

    return {min, max - min};
}
