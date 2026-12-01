#include "Tools.hpp"
#include "Annotation.hpp"
#include "BlurredScreens.hpp"
#include "shapes/Arrow.hpp"
#include "shapes/Blur.hpp"
#include "shapes/Cover.hpp"
#include "shapes/Ellipse.hpp"
#include "shapes/Freehand.hpp"
#include "shapes/Line.hpp"
#include "shapes/Rectangle.hpp"

#include <algorithm>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr float HIGHLIGHTER_ALPHA = 0.4F;

// times the width
constexpr double                HIGHLIGHTER_SIZE = 5;

const std::array<CHyprColor, 6> CTools::COLORS = {
    CHyprColor{0.9F, 0.1F, 0.14F, 1.F},   // red
    CHyprColor{1.F, 0.8F, 0.F, 1.F},      // yellow
    CHyprColor{0.15F, 0.75F, 0.25F, 1.F}, // green
    CHyprColor{0.1F, 0.45F, 0.95F, 1.F},  // blue
    CHyprColor{1.F, 1.F, 1.F, 1.F},       CHyprColor{0.F, 0.F, 0.F, 1.F},
};

static SAnnotationStyle highlighted(SAnnotationStyle style) {
    style.color.a = HIGHLIGHTER_ALPHA;
    style.width *= HIGHLIGHTER_SIZE;
    return style;
}

CTools::CTools(SP<CBlurredScreens> blurredScreens) : m_blurredScreens(blurredScreens) {
    ;
}

void CTools::select(eTool tool) {
    if (m_tool == tool)
        return;

    // takes a bit, so only if it's needed
    if (tool == TOOL_BLUR)
        m_blurredScreens->prepare();

    m_tool = tool;

    m_events.changed.emit();
}

void CTools::selectColor(size_t color) {
    if (m_color == color || color >= COLORS.size())
        return;

    m_color = color;

    m_events.changed.emit();
}

void CTools::selectWidth(size_t width) {
    if (m_width == width || width >= WIDTHS.size())
        return;

    m_width = width;

    m_events.changed.emit();
}

void CTools::stepWidth(int steps) {
    if (!usesWidth())
        return;

    selectWidth(std::clamp(sc<int>(m_width) + steps, 0, sc<int>(WIDTHS.size()) - 1));
}

eTool CTools::selected() const {
    return m_tool;
}

size_t CTools::selectedColor() const {
    return m_color;
}

size_t CTools::selectedWidth() const {
    return m_width;
}

bool CTools::usesColor() const {
    return m_tool != TOOL_POINTER && m_tool != TOOL_BLUR;
}

bool CTools::usesWidth() const {
    return usesColor() && m_tool != TOOL_COVER;
}

UP<IAnnotation> CTools::annotate(const Vector2D& start) const {
    const SAnnotationStyle STYLE = {.color = COLORS[m_color], .width = WIDTHS[m_width]};

    switch (m_tool) {
        case TOOL_POINTER: return nullptr;
        case TOOL_PENCIL: return makeUnique<CFreehand>(STYLE, start);
        case TOOL_HIGHLIGHTER: return makeUnique<CFreehand>(highlighted(STYLE), start);
        case TOOL_LINE: return makeUnique<CLine>(STYLE, start);
        case TOOL_ARROW: return makeUnique<CArrow>(STYLE, start);
        case TOOL_RECTANGLE: return makeUnique<CRectangle>(STYLE, start);
        case TOOL_ELLIPSE: return makeUnique<CEllipse>(STYLE, start);
        case TOOL_BLUR: return makeUnique<CBlur>(m_blurredScreens, start);
        case TOOL_COVER: return makeUnique<CCover>(STYLE, start);
    }

    return nullptr;
}
