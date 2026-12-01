#pragma once

#include "../helpers/Memory.hpp"

#include <vector>

#include <hyprutils/math/Box.hpp>
#include <hyprutils/math/Vector2D.hpp>
#include <hyprutils/signal/Signal.hpp>

class IAnnotation;
struct SDrawTarget;

// what was drawn onto the screens
class CAnnotations {
  public:
    CAnnotations();
    ~CAnnotations();

    void begin(UP<IAnnotation>&& annotation, const Hyprutils::Math::Vector2D& pos);
    void move(const Hyprutils::Math::Vector2D& pos, bool constrained = false);

    // drops it if it's empty
    void end();

    // drops what is being drawn. Returns whether there was anything
    bool                                cancel();

    void                                undo();
    void                                redo();

    bool                                drawing() const;
    const std::vector<UP<IAnnotation>>& items() const;

    // only what's in the region
    void draw(const SDrawTarget& target) const;

    struct {
        // what has to be drawn again
        Hyprutils::Signal::CSignalT<Hyprutils::Math::CBox> changed;
    } m_events;

  private:
    std::vector<UP<IAnnotation>> m_items;

    // the last one is the first to come back
    std::vector<UP<IAnnotation>> m_undone;

    bool                         m_drawing = false;

    // where the cursor was last
    Hyprutils::Math::Vector2D m_pos;
};
