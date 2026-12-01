#pragma once

#include <vector>

#include <hyprtoolkit/palette/Color.hpp>
#include <hyprutils/math/Box.hpp>
#include <hyprutils/math/Vector2D.hpp>
#include <hyprutils/signal/Signal.hpp>

struct SStroke {
    Hyprtoolkit::CHyprColor color;
    double                  width = 0;

    // never empty, in the layout of all outputs
    std::vector<Hyprutils::Math::Vector2D> points;

    // everything that's drawn from a point on
    Hyprutils::Math::CBox bounds(size_t fromPoint = 0) const;
};

// what was drawn onto the screens
class CAnnotations {
  public:
    CAnnotations()  = default;
    ~CAnnotations() = default;

    void begin(const Hyprtoolkit::CHyprColor& color, double width, const Hyprutils::Math::Vector2D& pos);
    void move(const Hyprutils::Math::Vector2D& pos);
    void end();

    // drops what is being drawn. Returns whether there was anything
    bool                        cancel();

    void                        undo();
    void                        redo();

    bool                        drawing() const;
    const std::vector<SStroke>& strokes() const;

    struct {
        // what has to be drawn again
        Hyprutils::Signal::CSignalT<Hyprutils::Math::CBox> changed;
    } m_events;

  private:
    std::vector<SStroke> m_strokes;

    // the last one is the first to come back
    std::vector<SStroke> m_undone;

    bool                 m_drawing = false;
};
