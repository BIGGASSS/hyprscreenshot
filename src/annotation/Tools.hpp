#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include <hyprtoolkit/palette/Color.hpp>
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

    static const std::array<Hyprtoolkit::CHyprColor, 6> COLORS;

    void                                                select(eTool tool);

    // an index into COLORS
    void   selectColor(size_t color);

    eTool  selected() const;
    size_t selectedColor() const;

    struct {
        Hyprutils::Signal::CSignalT<> changed;
    } m_events;

  private:
    eTool  m_tool  = TOOL_POINTER;
    size_t m_color = 0;
};
