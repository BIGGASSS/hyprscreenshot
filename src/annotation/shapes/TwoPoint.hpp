#pragma once

#include "../Annotation.hpp"

// dragged from a start to an end
class ITwoPointAnnotation : public IAnnotation {
  public:
    virtual ~ITwoPointAnnotation() = default;

    virtual Hyprutils::Math::CBox moveTo(const Hyprutils::Math::Vector2D& pos);
    virtual Hyprutils::Math::CBox bounds() const;
    virtual bool                  empty() const;

  protected:
    ITwoPointAnnotation(const SAnnotationStyle& style, const Hyprutils::Math::Vector2D& start);

    // between the points
    Hyprutils::Math::CBox box() const;
    double                length() const;

    // how far it's drawn around the box
    virtual double            overhang() const;

    SAnnotationStyle          m_style;
    Hyprutils::Math::Vector2D m_start;
    Hyprutils::Math::Vector2D m_end;
};
