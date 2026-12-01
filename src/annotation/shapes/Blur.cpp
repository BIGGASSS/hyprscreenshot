#include "Blur.hpp"

#include "../BlurredScreens.hpp"

using namespace Hyprutils::Math;

CBlur::CBlur(SP<CBlurredScreens> screens, const Vector2D& start) : ITwoPointAnnotation({}, start), m_screens(screens) {
    ;
}

double CBlur::overhang() const {
    return 0;
}

void CBlur::draw(const SDrawTarget& target) const {
    m_screens->draw(target, box());
}
