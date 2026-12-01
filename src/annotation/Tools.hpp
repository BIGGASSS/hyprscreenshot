#pragma once

#include <cstdint>

#include <hyprutils/signal/Signal.hpp>

enum eTool : uint8_t {
    TOOL_POINTER = 0,
    TOOL_PENCIL,
};

// what the cursor does right now
class CTools {
  public:
    CTools()  = default;
    ~CTools() = default;

    void  select(eTool tool);

    eTool selected() const;

    struct {
        Hyprutils::Signal::CSignalT<> changed;
    } m_events;

  private:
    eTool m_tool = TOOL_POINTER;
};
