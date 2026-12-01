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
        case UI::TOOLBAR_SIDE_LEFT:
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
        case UI::TOOLBAR_SIDE_LEFT: return {{selection.x - GAP - size.x, selection.y}, {END.x + GAP, selection.y}};
    }

    return {};
}

static Vector2D positionInside(UI::eToolbarSide side, const CBox& selection, const Vector2D& size) {
    const auto   END  = selection.extent();
    const bool   LEFT = side == UI::TOOLBAR_SIDE_TOP_LEFT || side == UI::TOOLBAR_SIDE_LEFT;
    const double X    = LEFT ? selection.x + GAP : END.x - size.x - GAP;

    return {X, side == UI::TOOLBAR_SIDE_BOTTOM ? END.y - size.y - GAP : selection.y + GAP};
}

static bool overlapsAny(const CBox& box, const std::vector<CBox>& others) {
    return std::ranges::any_of(others, [&box](const auto& o) { return o.overlaps(box); });
}

// if it doesn't fit, clamping puts it onto the selection
static bool isOutside(const CBox& box, const CBox& selection) {
    return !selection.copy().expand(GAP - 1).overlaps(box);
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

    for (const auto& pos : positionsOutside(side, VISIBLE, size)) {
        const auto BOX = clampTo({pos, size}, *SCREEN);

        if (isOutside(BOX, VISIBLE) && !overlapsAny(BOX, occupied))
            return BOX;
    }

    const auto INSIDE = clampTo({positionInside(side, VISIBLE, size), size}, *SCREEN);

    return overlapsAny(INSIDE, occupied) ? moveAway(INSIDE, *SCREEN, occupied) : INSIDE;
}

std::optional<CBox> UI::placeOutside(eToolbarSide side, const CBox& selection, const std::vector<CBox>& screens, const Vector2D& size, const std::vector<CBox>& occupied) {
    const auto SCREEN = screenFor(side, selection, screens);
    if (!SCREEN)
        return std::nullopt;

    const auto VISIBLE = SCREEN->intersection(selection);

    auto       inTheWay = occupied;
    inTheWay.emplace_back(VISIBLE);

    for (const auto& pos : positionsOutside(side, VISIBLE, size)) {
        const auto BOX = clampTo({pos, size}, *SCREEN);
        if (!isOutside(BOX, VISIBLE))
            continue;

        const auto MOVED = overlapsAny(BOX, occupied) ? moveAway(BOX, *SCREEN, inTheWay) : BOX;

        if (isOutside(MOVED, VISIBLE) && !overlapsAny(MOVED, occupied))
            return MOVED;
    }

    return std::nullopt;
}

std::optional<CBox> UI::placeInCorner(const CBox& selection, const std::vector<CBox>& screens, const Vector2D& size) {
    const auto SCREEN = screenFor(TOOLBAR_SIDE_BOTTOM, selection, screens);
    if (!SCREEN)
        return std::nullopt;

    return clampTo({SCREEN->extent() - size - Vector2D{GAP, GAP}, size}, *SCREEN);
}

CBox UI::placeAbove(const CBox& box, const CBox& screen, const Vector2D& size) {
    return clampTo({{box.extent().x - size.x, box.y - GAP - size.y}, size}, screen);
}

bool UI::isNextTo(const Vector2D& pos, const std::vector<CBox>& toolbars) {
    return std::ranges::any_of(toolbars, [&pos](const auto& t) { return t.copy().expand(MISCLICK_DISTANCE).containsPoint(pos); });
}
