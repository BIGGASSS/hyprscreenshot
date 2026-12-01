#include "Recognizer.hpp"
#include "Scale.hpp"

#include <utility>

#include <sys/eventfd.h>

OCR::CRecognizer::CRecognizer(UP<IEngine>&& engine) :
    m_done(eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK)), m_nextEngine(std::move(engine)), m_thread([this](std::stop_token stop) { run(stop); }) {
    ;
}

OCR::CRecognizer::~CRecognizer() {
    m_thread.request_stop();

    {
        std::lock_guard lock(m_mutex);
        cancel();
    }

    m_thread.join();
}

void OCR::CRecognizer::setEngine(UP<IEngine>&& engine) {
    {
        std::lock_guard lock(m_mutex);
        cancel();
        m_nextEngine = std::move(engine);
    }

    m_submitted.notify_one();
}

void OCR::CRecognizer::cancel() {
    if (m_engine)
        m_engine->cancel();
}

void OCR::CRecognizer::submit(SImage&& image) {
    {
        std::lock_guard lock(m_mutex);
        m_image = std::move(image);
    }

    m_submitted.notify_one();
}

int OCR::CRecognizer::fd() const {
    return m_done.get();
}

std::optional<OCR::CResult> OCR::CRecognizer::take() {
    eventfd_t count = 0;
    if (eventfd_read(m_done.get(), &count) != 0)
        return std::nullopt;

    std::lock_guard lock(m_mutex);
    return std::exchange(m_result, std::nullopt);
}

void OCR::CRecognizer::run(std::stop_token stop) {
    std::expected<void, std::string> init = std::unexpected("no engine");

    while (true) {
        std::optional<SImage> image;
        UP<IEngine>           previous;
        bool                  replaced = false;

        {
            std::unique_lock lock(m_mutex);
            if (!m_submitted.wait(lock, stop, [this] { return m_image || m_nextEngine; }) || stop.stop_requested())
                return;

            if (m_nextEngine) {
                previous = std::exchange(m_engine, std::move(*m_nextEngine));
                m_nextEngine.reset();
                replaced = true;
            }

            image = std::exchange(m_image, std::nullopt);
        }

        // right away, so that it's ready once there is something
        if (replaced) {
            previous.reset();
            init = m_engine ? m_engine->init() : std::unexpected("no engine");
        }

        if (!image)
            continue;

        auto result = init ? m_engine->recognize(scaleUp(std::move(image->pixels), image->scale)) : CResult{std::unexpected(init.error())};

        {
            std::lock_guard lock(m_mutex);
            m_result = std::move(result);
        }

        eventfd_write(m_done.get(), 1);
    }
}
