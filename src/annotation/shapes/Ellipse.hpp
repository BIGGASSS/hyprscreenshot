#pragma once

#include "TwoPoint.hpp"

class CEllipse : public ITwoPointAnnotation {
  public:
    CEllipse(const SAnnotationStyle& style, const Hyprutils::Math::Vector2D& start);
    virtual ~CEllipse() = default;

    virtual void draw(const SDrawTarget& target) const;
};
