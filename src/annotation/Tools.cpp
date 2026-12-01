#include "Tools.hpp"
#include "Annotation.hpp"
#include "shapes/Arrow.hpp"
#include "shapes/Cover.hpp"
#include "shapes/Ellipse.hpp"
#include "shapes/Freehand.hpp"
#include "shapes/Line.hpp"
#include "shapes/Rectangle.hpp"

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr double                STROKE_WIDTH = 4;

const std::array<CHyprColor, 6> CTools::COLORS = {
    CHyprColor{0.9F, 0.1F, 0.14F, 1.F},   // red
    CHyprColor{1.F, 0.8F, 0.F, 1.F},      // yellow
    CHyprColor{0.15F, 0.75F, 0.25F, 1.F}, // green
    CHyprColor{0.1F, 0.45F, 0.95F, 1.F},  // blue
    CHyprColor{1.F, 1.F, 1.F, 1.F},       CHyprColor{0.F, 0.F, 0.F, 1.F},
};

void CTools::select(eTool tool) {
    if (m_tool == tool)
        return;

    m_tool = tool;

    m_events.changed.emit();
}

void CTools::selectColor(size_t color) {
    if (m_color == color || color >= COLORS.size())
        return;

    m_color = color;

    m_events.changed.emit();
}

eTool CTools::selected() const {
    return m_tool;
}

size_t CTools::selectedColor() const {
    return m_color;
}

UP<IAnnotation> CTools::annotate(const Vector2D& start) const {
    const SAnnotationStyle STYLE = {.color = COLORS[m_color], .width = STROKE_WIDTH};

    switch (m_tool) {
        case TOOL_POINTER: return nullptr;
        case TOOL_PENCIL: return makeUnique<CFreehand>(STYLE, start);
        case TOOL_LINE: return makeUnique<CLine>(STYLE, start);
        case TOOL_ARROW: return makeUnique<CArrow>(STYLE, start);
        case TOOL_RECTANGLE: return makeUnique<CRectangle>(STYLE, start);
        case TOOL_ELLIPSE: return makeUnique<CEllipse>(STYLE, start);
        case TOOL_COVER: return makeUnique<CCover>(STYLE, start);
    }

    return nullptr;
}
