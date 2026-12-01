#pragma once

#include "TwoPoint.hpp"

class CLine : public ITwoPointAnnotation {
  public:
    CLine(const SAnnotationStyle& style, const Hyprutils::Math::Vector2D& start);
    virtual ~CLine() = default;

    virtual void draw(const SDrawTarget& target) const;
};
