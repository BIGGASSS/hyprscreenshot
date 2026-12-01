#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include <hyprutils/math/Box.hpp>
#include <hyprutils/math/Vector2D.hpp>
#include <hyprutils/signal/Signal.hpp>

// what's selected, in the layout of all outputs. Can span more than one.
class CSelection {
  public:
    CSelection()  = default;
    ~CSelection() = default;

    // clears the selection
    void                                        setScreens(std::vector<Hyprutils::Math::CBox>&& screens);

    const std::vector<Hyprutils::Math::CBox>&   screens() const;
    const std::optional<Hyprutils::Math::CBox>& box() const;
    bool                                        dragging() const;

    void                                        press(const Hyprutils::Math::Vector2D& pos);
    void                                        move(const Hyprutils::Math::Vector2D& pos);
    void                                        release();

    struct {
        Hyprutils::Signal::CSignalT<> changed;
    } m_events;

  private:
    enum eDragMode : uint8_t {
        DRAG_NONE = 0,
        // pressed, but it might still be a click
        DRAG_PENDING,
        DRAG_RESIZE,
    };

    void                                 resizeTo(const Hyprutils::Math::Vector2D& pos);
    void                                 selectScreenAt(const Hyprutils::Math::Vector2D& pos);

    std::vector<Hyprutils::Math::CBox>   m_screens;
    Hyprutils::Math::CBox                m_bounds;
    std::optional<Hyprutils::Math::CBox> m_box;

    struct {
        eDragMode                 mode = DRAG_NONE;
        Hyprutils::Math::Vector2D start;

        // the corner that stays where it is
        Hyprutils::Math::Vector2D anchor;
    } m_drag;
};
