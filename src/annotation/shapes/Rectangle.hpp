#pragma once

#include "TwoPoint.hpp"

class CRectangle : public ITwoPointAnnotation {
  public:
    CRectangle(const SAnnotationStyle& style, const Hyprutils::Math::Vector2D& start);
    virtual ~CRectangle() = default;

    virtual void draw(const SDrawTarget& target) const;
};
