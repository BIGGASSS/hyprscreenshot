#pragma once

#include <hyprtoolkit/palette/Color.hpp>
#include <hyprutils/math/Box.hpp>
#include <hyprutils/math/Vector2D.hpp>

struct SDrawTarget;

struct SAnnotationStyle {
    Hyprtoolkit::CHyprColor color;
    double                  width = 0;
};

// something that's drawn onto the screens. Everything is in the layout of all outputs
class IAnnotation {
  public:
    virtual ~IAnnotation() = default;

    // where the cursor drags it to. Constrained ones only have straight lines, or sides of the same length.
    // Returns what has to be drawn again
    virtual Hyprutils::Math::CBox moveTo(const Hyprutils::Math::Vector2D& pos, bool constrained) = 0;

    // everything it draws onto
    virtual Hyprutils::Math::CBox bounds() const = 0;

    // whether there is nothing worth keeping
    virtual bool empty() const = 0;

    virtual void draw(const SDrawTarget& target) const = 0;

  protected:
    IAnnotation() = default;
};
