#include "Recognizer.hpp"
#include "Scale.hpp"

#include <utility>

#include <sys/eventfd.h>

OCR::CRecognizer::CRecognizer(UP<IEngine>&& engine) :
    m_engine(std::move(engine)), m_done(eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK)), m_thread([this](std::stop_token stop) { run(stop); }) {
    ;
}

OCR::CRecognizer::~CRecognizer() {
    m_thread.request_stop();
    m_engine->cancel();
    m_thread.join();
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
    // right away, so that it's ready once there is something
    const auto INIT = m_engine->init();

    while (true) {
        SImage image;

        {
            std::unique_lock lock(m_mutex);
            if (!m_submitted.wait(lock, stop, [this] { return m_image.has_value(); }) || stop.stop_requested())
                return;

            image = *std::exchange(m_image, std::nullopt);
        }

        auto result = INIT ? m_engine->recognize(scaleUp(std::move(image.pixels), image.scale)) : CResult{std::unexpected(INIT.error())};

        {
            std::lock_guard lock(m_mutex);
            m_result = std::move(result);
        }

        eventfd_write(m_done.get(), 1);
    }
}
