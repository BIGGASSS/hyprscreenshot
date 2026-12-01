#pragma once

#include "../Annotation.hpp"

#include <cstddef>
#include <vector>

// follows the cursor
class CFreehand : public IAnnotation {
  public:
    CFreehand(const SAnnotationStyle& style, const Hyprutils::Math::Vector2D& start);
    virtual ~CFreehand() = default;

    virtual Hyprutils::Math::CBox moveTo(const Hyprutils::Math::Vector2D& pos, bool constrained);
    virtual Hyprutils::Math::CBox bounds() const;
    virtual bool                  empty() const;
    virtual void                  draw(const SDrawTarget& target) const;

  private:
    // everything that's drawn from a point on
    Hyprutils::Math::CBox boundsFrom(size_t point) const;

    SAnnotationStyle      m_style;

    // never empty
    std::vector<Hyprutils::Math::Vector2D> m_points;
};
