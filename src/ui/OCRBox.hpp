#pragma once

#include "BarButton.hpp"
#include "FloatingBar.hpp"

#include "../helpers/Memory.hpp"
#include "../ocr/Engine.hpp"

#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class CTextElement;
}

// a preview of recognized text, and a button to copy all of it
class COCRBox {
  public:
    COCRBox(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent);
    ~COCRBox() = default;

    void setText(const OCR::CResult& text);

    // whether there's anything to copy
    bool copyable() const;

    // only the button
    void          setCompact(bool compact);

    CFloatingBar& bar();

    struct {
        Hyprutils::Signal::CSignalT<> copy;
    } m_events;

  private:
    CFloatingBar                  m_bar;
    SP<Hyprtoolkit::CTextElement> m_text;
    UP<CBarButton>                m_button;
    bool                          m_copyable = false;
};
