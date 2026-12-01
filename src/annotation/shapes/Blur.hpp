#pragma once

#include "TwoPoint.hpp"

#include "../../helpers/Memory.hpp"

class CBlurredScreens;

// blurs what was captured. Anything drawn before is covered
class CBlur : public ITwoPointAnnotation {
  public:
    CBlur(SP<CBlurredScreens> screens, const Hyprutils::Math::Vector2D& start);
    virtual ~CBlur() = default;

    virtual void draw(const SDrawTarget& target) const;

  protected:
    virtual double overhang() const;

  private:
    SP<CBlurredScreens> m_screens;
};
