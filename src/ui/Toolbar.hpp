#pragma once

#include "../helpers/Memory.hpp"

#include <cstdint>

#include <hyprutils/math/Vector2D.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class CRectangleElement;
    class CRowLayoutElement;
    class IBackend;
    class IElement;
}

enum eToolbarAction : uint8_t {
    TOOLBAR_ACTION_COPY = 0,
    TOOLBAR_ACTION_SAVE,
    TOOLBAR_ACTION_COPY_AND_SAVE,
};

class CToolbar {
  public:
    CToolbar(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent);
    ~CToolbar() = default;

    Hyprutils::Math::Vector2D size() const;

    void                      show(const Hyprutils::Math::Vector2D& pos);
    void                      hide();

    struct {
        Hyprutils::Signal::CSignalT<eToolbarAction> action;
    } m_events;

  private:
    void                               addButton(std::string&& label, eToolbarAction action);

    SP<Hyprtoolkit::IElement>          m_parent;
    SP<Hyprtoolkit::CRectangleElement> m_background;
    SP<Hyprtoolkit::CRowLayoutElement> m_layout;
};
