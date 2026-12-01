#pragma once

#include "TwoPoint.hpp"

// a rectangle nothing can be seen through
class CCover : public ITwoPointAnnotation {
  public:
    CCover(const SAnnotationStyle& style, const Hyprutils::Math::Vector2D& start);
    virtual ~CCover() = default;

    virtual void draw(const SDrawTarget& target) const;

  protected:
    virtual double overhang() const;
};
