#pragma once

#include "TwoPoint.hpp"

class CLine : public ITwoPointAnnotation {
  public:
    CLine(const SAnnotationStyle& style, const Hyprutils::Math::Vector2D& start);
    virtual ~CLine() = default;

    virtual void draw(const SDrawTarget& target) const;

  protected:
    // to steps of 45 degrees
    virtual Hyprutils::Math::Vector2D constrain(const Hyprutils::Math::Vector2D& pos) const;
};
