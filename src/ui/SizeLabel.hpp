#pragma once

#include "FloatingBar.hpp"

#include "../helpers/Memory.hpp"

#include <hyprutils/math/Vector2D.hpp>

namespace Hyprtoolkit {
    class CTextElement;
}

class CSizeLabel {
  public:
    CSizeLabel(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent);
    ~CSizeLabel() = default;

    void          setSize(const Hyprutils::Math::Vector2D& size);

    CFloatingBar& bar();

  private:
    CFloatingBar                  m_bar;
    SP<Hyprtoolkit::CTextElement> m_text;
};
