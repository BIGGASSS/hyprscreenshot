#pragma once

#include "Engine.hpp"

#include "../helpers/Memory.hpp"

#include <condition_variable>
#include <mutex>
#include <optional>
#include <thread>

#include <hyprtoolkit/core/Screencopy.hpp>
#include <hyprutils/os/FileDescriptor.hpp>

namespace OCR {
    struct SImage {
        Hyprtoolkit::SPixelBuffer pixels;

        // pixels per logical pixel
        double scale = 1;
    };

    // runs an engine in a thread, for one image at a time
    class CRecognizer {
      public:
        CRecognizer(UP<IEngine>&& engine);
        ~CRecognizer();

        CRecognizer(const CRecognizer&) = delete;
        CRecognizer(CRecognizer&&)      = delete;

        // only once the last one is done
        void submit(SImage&& image);

        // readable once it's done
        int fd() const;

        // nullopt if it's not done
        std::optional<CResult> take();

      private:
        void                           run(std::stop_token stop);

        UP<IEngine>                    m_engine;
        Hyprutils::OS::CFileDescriptor m_done;

        std::mutex                     m_mutex;
        std::condition_variable_any    m_submitted;
        std::optional<SImage>          m_image;
        std::optional<CResult>         m_result;

        // the last one, it needs everything else
        std::jthread m_thread;
    };
}
