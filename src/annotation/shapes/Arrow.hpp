#pragma once

#include "Line.hpp"

// a line with a head at its end
class CArrow : public CLine {
  public:
    CArrow(const SAnnotationStyle& style, const Hyprutils::Math::Vector2D& start);
    virtual ~CArrow() = default;

    virtual void draw(const SDrawTarget& target) const;

  protected:
    virtual double overhang() const;

  private:
    // both its length and its width
    double headSize() const;
};
