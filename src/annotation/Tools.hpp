#pragma once

#include "../helpers/Memory.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

#include <hyprtoolkit/palette/Color.hpp>
#include <hyprutils/math/Vector2D.hpp>
#include <hyprutils/signal/Signal.hpp>

class CBlurredScreens;
class IAnnotation;

enum eTool : uint8_t {
    TOOL_POINTER = 0,
    TOOL_PENCIL,
    TOOL_HIGHLIGHTER,
    TOOL_LINE,
    TOOL_ARROW,
    TOOL_RECTANGLE,
    TOOL_ELLIPSE,
    TOOL_BLUR,
    TOOL_COVER,
};

// what the cursor does right now
class CTools {
  public:
    CTools(SP<CBlurredScreens> blurredScreens);
    ~CTools() = default;

    static const std::array<Hyprtoolkit::CHyprColor, 6> COLORS;

    // from thin to thick
    static constexpr std::array<double, 3> WIDTHS = {2, 4, 8};

    void                                   select(eTool tool);

    // an index into COLORS
    void selectColor(size_t color);

    // an index into WIDTHS
    void selectWidth(size_t width);

    // up is thicker, until there is no thicker one. Ignored if the selected tool doesn't use it
    void   stepWidth(int steps);

    eTool  selected() const;
    size_t selectedColor() const;
    size_t selectedWidth() const;

    // whether the selected tool draws with what's selected
    bool usesColor() const;
    bool usesWidth() const;

    // what the selected tool draws, nullptr if it doesn't
    UP<IAnnotation> annotate(const Hyprutils::Math::Vector2D& start) const;

    struct {
        Hyprutils::Signal::CSignalT<> changed;
    } m_events;

  private:
    SP<CBlurredScreens> m_blurredScreens;

    eTool               m_tool  = TOOL_POINTER;
    size_t              m_color = 0;
    size_t              m_width = 1;
};
