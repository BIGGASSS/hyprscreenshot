#include "ToolbarPlacement.hpp"

#include <algorithm>
#include <iterator>

using namespace Hyprutils::Math;

// more than the handles of the selection, they have to stay reachable
constexpr double GAP = 10;

// clicks this close to a toolbar missed it
constexpr double MISCLICK_DISTANCE = 10;

static CBox      clampTo(CBox box, const CBox& screen) {
    const auto MAX = screen.extent() - box.size();

    // if it doesn't fit, the start is more important
    box.x = std::max(std::min(box.x, MAX.x), screen.x);
    box.y = std::max(std::min(box.y, MAX.y), screen.y);
    return box;
}

static Vector2D cornerFor(UI::eToolbarSide side, const CBox& selection) {
    const auto END = selection.extent();

    switch (side) {
        case UI::TOOLBAR_SIDE_BOTTOM: return END;
        case UI::TOOLBAR_SIDE_RIGHT:
        case UI::TOOLBAR_SIDE_TOP: return {END.x, selection.y};
        case UI::TOOLBAR_SIDE_TOP_LEFT: return selection.pos();
    }

    return END;
}

static std::optional<CBox> screenFor(UI::eToolbarSide side, const CBox& selection, const std::vector<CBox>& screens) {
    std::vector<CBox> visible;
    std::ranges::copy_if(screens, std::back_inserter(visible), [&selection](const auto& s) { return !s.intersection(selection).empty(); });

    if (visible.empty())
        return std::nullopt;

    // the corner might not be on any
    const auto CORNER = cornerFor(side, selection);

    return *std::ranges::min_element(visible, {}, [&CORNER](const auto& s) { return s.closestPoint(CORNER).distanceSq(CORNER); });
}

// the best one first
static std::vector<Vector2D> positionsOutside(UI::eToolbarSide side, const CBox& selection, const Vector2D& size) {
    const auto END = selection.extent();

    switch (side) {
        case UI::TOOLBAR_SIDE_BOTTOM: return {{END.x - size.x, END.y + GAP}, {END.x + GAP, END.y - size.y}};
        case UI::TOOLBAR_SIDE_RIGHT: return {{END.x + GAP, selection.y}};
        case UI::TOOLBAR_SIDE_TOP: return {{END.x - size.x, selection.y - GAP - size.y}};
        case UI::TOOLBAR_SIDE_TOP_LEFT: return {{selection.x, selection.y - GAP - size.y}};
    }

    return {};
}

static Vector2D positionInside(UI::eToolbarSide side, const CBox& selection, const Vector2D& size) {
    const auto   END = selection.extent();
    const double X   = side == UI::TOOLBAR_SIDE_TOP_LEFT ? selection.x + GAP : END.x - size.x - GAP;

    return {X, side == UI::TOOLBAR_SIDE_BOTTOM ? END.y - size.y - GAP : selection.y + GAP};
}

static bool overlapsAny(const CBox& box, const std::vector<CBox>& others) {
    return std::ranges::any_of(others, [&box](const auto& o) { return o.overlaps(box); });
}

// next to what's in the way, whichever is the closest
static CBox moveAway(const CBox& box, const CBox& screen, const std::vector<CBox>& occupied) {
    std::optional<CBox> best;

    for (const auto& o : occupied) {
        const auto END = o.extent();

        for (const auto& pos : std::vector<Vector2D>{{o.x - GAP - box.w, box.y}, {END.x + GAP, box.y}, {box.x, o.y - GAP - box.h}, {box.x, END.y + GAP}}) {
            const auto MOVED = clampTo({pos, box.size()}, screen);

            if (!overlapsAny(MOVED, occupied) && (!best || MOVED.pos().distanceSq(box.pos()) < best->pos().distanceSq(box.pos())))
                best = MOVED;
        }
    }

    return best.value_or(box);
}

std::optional<CBox> UI::placeToolbar(eToolbarSide side, const CBox& selection, const std::vector<CBox>& screens, const Vector2D& size, const std::vector<CBox>& occupied) {
    const auto SCREEN = screenFor(side, selection, screens);
    if (!SCREEN)
        return std::nullopt;

    const auto VISIBLE = SCREEN->intersection(selection);

    // if it doesn't fit, clamping puts it onto the selection
    const auto KEEP_FREE = VISIBLE.copy().expand(GAP - 1);

    for (const auto& pos : positionsOutside(side, VISIBLE, size)) {
        const auto BOX = clampTo({pos, size}, *SCREEN);

        if (!KEEP_FREE.overlaps(BOX) && !overlapsAny(BOX, occupied))
            return BOX;
    }

    const auto INSIDE = clampTo({positionInside(side, VISIBLE, size), size}, *SCREEN);

    return overlapsAny(INSIDE, occupied) ? moveAway(INSIDE, *SCREEN, occupied) : INSIDE;
}

bool UI::isNextTo(const Vector2D& pos, const std::vector<CBox>& toolbars) {
    return std::ranges::any_of(toolbars, [&pos](const auto& t) { return t.copy().expand(MISCLICK_DISTANCE).containsPoint(pos); });
}
