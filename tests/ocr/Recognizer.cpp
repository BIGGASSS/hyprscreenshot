#include "ocr/Recognizer.hpp"

#include <gtest/gtest.h>

#include <atomic>
#include <memory>

#include <poll.h>

using namespace Hyprtoolkit;
using namespace OCR;

// not a WP, that's not atomic
struct SEngineState {
    std::atomic<bool> recognizing = false;
    std::atomic<bool> cancelled   = false;
};

// the text is the width. Without a width, it's busy until it's cancelled
class CTestEngine : public IEngine {
  public:
    CTestEngine(std::shared_ptr<SEngineState> state, std::expected<void, std::string> init = {}) : m_state(state), m_init(init) {
        ;
    }

    virtual std::expected<void, std::string> init() {
        return m_init;
    }

    virtual CResult recognize(const SPixelBuffer& image) {
        m_state->recognizing = true;
        m_state->recognizing.notify_all();

        if (image.size.x > 0)
            return std::to_string(sc<int>(image.size.x));

        m_state->cancelled.wait(false);
        return std::unexpected("cancelled");
    }

    virtual void cancel() {
        m_state->cancelled = true;
        m_state->cancelled.notify_all();
    }

  private:
    std::shared_ptr<SEngineState>    m_state;
    std::expected<void, std::string> m_init;
};

static bool waitFor(const CRecognizer& recognizer) {
    pollfd fd = {.fd = recognizer.fd(), .events = POLLIN, .revents = 0};
    return poll(&fd, 1, 5000) == 1;
}

TEST(Recognizer, recognizesOneAfterAnother) {
    CRecognizer recognizer{makeUnique<CTestEngine>(std::make_shared<SEngineState>())};

    EXPECT_FALSE(recognizer.take());

    for (int i = 1; i < 4; ++i) {
        recognizer.submit({.pixels = {.size = {sc<double>(i), 1.0}}, .scale = 2});

        ASSERT_TRUE(waitFor(recognizer));
        EXPECT_EQ(recognizer.take(), CResult{std::to_string(i)});
        EXPECT_FALSE(recognizer.take());
    }
}

TEST(Recognizer, failedInit) {
    CRecognizer recognizer{makeUnique<CTestEngine>(std::make_shared<SEngineState>(), std::unexpected("no such language"))};

    recognizer.submit({.pixels = {.size = {1, 1}}, .scale = 2});

    ASSERT_TRUE(waitFor(recognizer));
    EXPECT_EQ(recognizer.take(), CResult{std::unexpected("no such language")});
}

TEST(Recognizer, isCancelledWhenDestroyed) {
    const auto STATE = std::make_shared<SEngineState>();

    {
        CRecognizer recognizer{makeUnique<CTestEngine>(STATE)};
        recognizer.submit({.scale = 2});
        STATE->recognizing.wait(false);
    }

    EXPECT_TRUE(STATE->cancelled);
}

TEST(Recognizer, replacingTheEngineCancelsIt) {
    const auto  STATE = std::make_shared<SEngineState>();
    CRecognizer recognizer{makeUnique<CTestEngine>(STATE)};

    recognizer.submit({.scale = 2});
    STATE->recognizing.wait(false);

    recognizer.setEngine(makeUnique<CTestEngine>(std::make_shared<SEngineState>()));

    ASSERT_TRUE(waitFor(recognizer));
    EXPECT_EQ(recognizer.take(), CResult{std::unexpected("cancelled")});

    recognizer.submit({.pixels = {.size = {1, 1}}, .scale = 2});

    ASSERT_TRUE(waitFor(recognizer));
    EXPECT_EQ(recognizer.take(), CResult{"1"});
}

TEST(Recognizer, replacingAnEngineThatFailed) {
    CRecognizer recognizer{makeUnique<CTestEngine>(std::make_shared<SEngineState>(), std::unexpected("no such language"))};

    recognizer.submit({.pixels = {.size = {1, 1}}, .scale = 2});
    ASSERT_TRUE(waitFor(recognizer));
    EXPECT_FALSE(*recognizer.take());

    recognizer.setEngine(makeUnique<CTestEngine>(std::make_shared<SEngineState>()));

    recognizer.submit({.pixels = {.size = {1, 1}}, .scale = 2});
    ASSERT_TRUE(waitFor(recognizer));
    EXPECT_EQ(recognizer.take(), CResult{"1"});
}

TEST(Recognizer, withoutAnEngine) {
    CRecognizer recognizer{nullptr};

    recognizer.setEngine(makeUnique<CTestEngine>(std::make_shared<SEngineState>()));
    recognizer.submit({.pixels = {.size = {1, 1}}, .scale = 2});
    ASSERT_TRUE(waitFor(recognizer));
    EXPECT_EQ(recognizer.take(), CResult{"1"});

    // still has to be done, whoever submitted it waits for that
    recognizer.setEngine(nullptr);
    recognizer.submit({.pixels = {.size = {1, 1}}, .scale = 2});
    ASSERT_TRUE(waitFor(recognizer));
    EXPECT_FALSE(*recognizer.take());
}
