#include "Tools.hpp"

using namespace Hyprtoolkit;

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
