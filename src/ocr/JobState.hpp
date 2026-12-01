#pragma once

namespace OCR {
    // decides when to recognize. There's only one job at a time, what changes while it's running is for the next one
    class CJobState {
      public:
        CJobState()  = default;
        ~CJobState() = default;

        // what has to be recognized changed
        void invalidate();

        // there's nothing to recognize anymore
        void clear();

        bool shouldStart() const;
        void start();

        // returns whether the result can be used
        bool finish();

        // whether the last result is of what has to be recognized now
        bool current() const;

      private:
        bool m_dirty     = false;
        bool m_running   = false;
        bool m_discarded = false;
    };
}
