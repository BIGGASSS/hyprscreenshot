#include "Tools.hpp"

void CTools::select(eTool tool) {
    if (m_tool == tool)
        return;

    m_tool = tool;

    m_events.changed.emit();
}

eTool CTools::selected() const {
    return m_tool;
}
