#pragma once

#include "Engine.hpp"
#include "JobState.hpp"
#include "Recognizer.hpp"

#include "../helpers/Memory.hpp"

#include <functional>
#include <optional>
#include <vector>

#include <hyprutils/math/Box.hpp>
#include <hyprutils/signal/Listener.hpp>
#include <hyprutils/signal/Signal.hpp>

namespace Hyprtoolkit {
    class CTimer;
    class IBackend;
}

class CAnnotations;
class CSelection;
struct SCapture;

namespace OCR {
    // the text of what's selected, with the annotations
    class CLiveText {
      public:
        // nothing is recognized without an engine
        CLiveText(SP<Hyprtoolkit::IBackend> backend, UP<IEngine>&& engine, SP<CSelection> selection, SP<CAnnotations> annotations, SP<std::vector<SCapture>> captures);
        ~CLiveText();

        CLiveText(const CLiveText&) = delete;
        CLiveText(CLiveText&&)      = delete;

        // forgets what the previous one recognized
        void setEngine(UP<IEngine>&& engine);

        // might be a bit behind. Nullopt if nothing was recognized yet
        const std::optional<CResult>& text() const;

        // calls it with text that's not behind, as soon as there is one. Forgotten if the selection is cleared, or the engine is replaced
        void whenCurrent(std::function<void(const CResult&)>&& fn);

        struct {
            Hyprutils::Signal::CSignalT<> changed;
        } m_events;

      private:
        void                                 onSelectionChanged();
        void                                 reset();
        void                                 invalidate();
        void                                 schedule();
        void                                 start();
        void                                 onDone();
        void                                 finish(CResult&& result);
        std::expected<SImage, std::string>   image() const;
        void                                 callWhenCurrent();

        WP<Hyprtoolkit::IBackend>            m_backend;
        SP<CSelection>                       m_selection;
        SP<CAnnotations>                     m_annotations;
        SP<std::vector<SCapture>>            m_captures;

        bool                                 m_enabled = false;
        CRecognizer                          m_recognizer;
        CJobState                            m_state;
        ASP<Hyprtoolkit::CTimer>             m_timer;

        std::optional<Hyprutils::Math::CBox> m_box;
        std::optional<CResult>               m_text;
        std::function<void(const CResult&)>  m_whenCurrent;

        struct {
            Hyprutils::Signal::CHyprSignalListener annotationsChanged;
            Hyprutils::Signal::CHyprSignalListener selectionChanged;
        } m_listeners;
    };
}
