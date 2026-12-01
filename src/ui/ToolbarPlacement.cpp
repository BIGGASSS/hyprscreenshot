#include "ToolbarPlacement.hpp"

#include <algorithm>
#include <iterator>

using namespace Hyprutils::Math;

// more than the handles of the selection, they have to stay reachable
constexpr double GAP = 10;

static CBox      clampTo(CBox box, const CBox& screen) {
    const auto MAX = screen.extent() - box.size();

    // if it doesn't fit, the start is more important
    box.x = std::max(std::min(box.x, MAX.x), screen.x);
    box.y = std::max(std::min(box.y, MAX.y), screen.y);
    return box;
}

std::optional<CBox> UI::placeToolbar(const CBox& selection, const std::vector<CBox>& screens, const Vector2D& size) {
    std::vector<CBox> visible;
    std::ranges::copy_if(screens, std::back_inserter(visible), [&selection](const auto& s) { return !s.intersection(selection).empty(); });

    if (visible.empty())
        return std::nullopt;

    // the corner might not be on any
    const auto CORNER = selection.extent();
    const auto SCREEN = *std::ranges::min_element(visible, {}, [&CORNER](const auto& s) { return s.closestPoint(CORNER).distanceSq(CORNER); });

    const auto SCREEN_END = SCREEN.extent();
    const auto END        = SCREEN.intersection(selection).extent();

    if (END.y + GAP + size.y <= SCREEN_END.y)
        return clampTo({{END.x - size.x, END.y + GAP}, size}, SCREEN);

    if (END.x + GAP + size.x <= SCREEN_END.x)
        return clampTo({{END.x + GAP, END.y - size.y}, size}, SCREEN);

    return clampTo({END - size - Vector2D{GAP, GAP}, size}, SCREEN);
}
