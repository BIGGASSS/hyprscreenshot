#include "capture/Target.hpp"

#include <hyprtoolkit/core/Output.hpp>
#include <hyprtoolkit/core/Screencopy.hpp>

#include <gtest/gtest.h>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

class CTestOutput : public IOutput {
  public:
    CTestOutput(const std::string& port, const CBox& box) : m_port(port), m_box(box) {
        ;
    }

    virtual uint32_t handle() {
        return 0;
    }

    virtual std::string port() {
        return m_port;
    }

    virtual std::string desc() {
        return "";
    }

    virtual uint32_t fps() {
        return 60;
    }

    virtual CBox logicalBox() {
        return m_box;
    }

  private:
    std::string m_port;
    CBox        m_box;
};

class CTargetTest : public testing::Test {
  protected:
    void SetUp() override {
        addOutput("DP-1", {0, 100, 1920, 1080});
        addOutput("DP-2", {1920, -200, 1280, 2000});
    }

    void addOutput(const std::string& port, const CBox& box) {
        m_outputs.emplace_back(makeShared<CTestOutput>(port, box));
        m_captures.emplace_back(SCapture{.output = m_outputs.back(), .box = box});
    }

    std::vector<SP<IOutput>> m_outputs;
    std::vector<SCapture>    m_captures;
};

TEST(Target, parseRegion) {
    EXPECT_EQ(STarget::parseRegion("10,20 300x400"), (CBox{10, 20, 300, 400}));
    EXPECT_EQ(STarget::parseRegion("-1920,-5 1x1"), (CBox{-1920, -5, 1, 1}));
}

TEST(Target, parseRegionInvalid) {
    for (const auto& str : {"", "10", "10,20", "10,20 300", "10,20 300x", "10,20 300x400 ", "10,20 300x400x5", "10 20 300x400", "10,20,300x400", " 10,20 300x400", "a,20 300x400",
                            "10,20 0x400", "10,20 300x-1", "10.5,20 300x400", "10,20 99999999999x400"}) {
        EXPECT_FALSE(STarget::parseRegion(str)) << str;
    }
}

TEST_F(CTargetTest, everything) {
    EXPECT_EQ(STarget{}.boxFor(m_outputs, m_captures), (CBox{0, -200, 3200, 2000}));
}

TEST_F(CTargetTest, monitor) {
    EXPECT_EQ(STarget{.monitor = "DP-2"}.boxFor(m_outputs, m_captures), (CBox{1920, -200, 1280, 2000}));
    EXPECT_FALSE(STarget{.monitor = "DP-3"}.boxFor(m_outputs, m_captures));
    EXPECT_FALSE(STarget{.monitor = "DP"}.boxFor(m_outputs, m_captures));
}

TEST_F(CTargetTest, region) {
    EXPECT_EQ((STarget{.region = CBox{1900, 300, 100, 50}}.boxFor(m_outputs, m_captures)), (CBox{1900, 300, 100, 50}));
    EXPECT_FALSE((STarget{.region = CBox{0, 0, 100, 100}}.boxFor(m_outputs, m_captures)));
}

TEST_F(CTargetTest, onlyRequestsNeededFrames) {
    const std::vector<SP<IOutput>> FIRST  = {m_outputs.front()};
    const std::vector<SP<IOutput>> SECOND = {m_outputs.back()};

    EXPECT_EQ(STarget{}.outputsFor(m_outputs, {}), m_outputs);
    EXPECT_EQ(STarget{}.outputsFor(m_outputs, {"DP-1"}), SECOND);
    EXPECT_EQ(STarget{.monitor = "DP-1"}.outputsFor(m_outputs, {}), FIRST);
    EXPECT_FALSE(STarget{.monitor = "DP-1"}.outputsFor(m_outputs, {"DP-1"}));
    EXPECT_FALSE((STarget{.region = CBox{1900, 300, 100, 50}}.outputsFor(m_outputs, {"DP-2"})));
    EXPECT_EQ((STarget{.region = CBox{1920, 300, 100, 50}}.outputsFor(m_outputs, {})), SECOND);
}

TEST_F(CTargetTest, sleepingOutput) {
    m_captures.pop_back();
    const std::vector<std::string> SLEEPING = {"DP-2"};

    EXPECT_EQ(STarget{}.boxFor(m_outputs, m_captures, SLEEPING), m_captures.front().box);
    EXPECT_FALSE(STarget{}.boxFor(m_outputs, {}, {"DP-1", "DP-2"}));
}

TEST_F(CTargetTest, failsIfAPartWasNotCaptured) {
    m_captures.pop_back();

    EXPECT_FALSE(STarget{}.boxFor(m_outputs, m_captures));
    EXPECT_FALSE(STarget{.monitor = "DP-2"}.boxFor(m_outputs, m_captures));
    EXPECT_FALSE((STarget{.region = CBox{1900, 300, 100, 50}}.boxFor(m_outputs, m_captures)));

    // doesn't matter for these
    EXPECT_TRUE(STarget{.monitor = "DP-1"}.boxFor(m_outputs, m_captures));
    EXPECT_TRUE((STarget{.region = CBox{1800, 300, 100, 50}}.boxFor(m_outputs, m_captures)));
}
