#include "ocr/ProcessEngine.hpp"

#include "TextImage.hpp"

#include <gtest/gtest.h>

using namespace OCR;

static constexpr const char* TEXT = "The quick brown fox";

TEST(ProcessEngine, recognizes) {
    const auto ENGINE = CProcessEngine::find("eng");
    if (!ENGINE)
        GTEST_SKIP() << "tesseract is not installed";

    EXPECT_TRUE((*ENGINE)->init());
    EXPECT_EQ((*ENGINE)->recognize(imageOf(TEXT, 32)), TEXT);
    EXPECT_EQ((*ENGINE)->recognize(imageOf("", 32)), "");
}

TEST(ProcessEngine, unknownLanguage) {
    const auto ENGINE = CProcessEngine::find("definitelynotalanguage");
    if (!ENGINE)
        GTEST_SKIP() << "tesseract is not installed";

    EXPECT_FALSE((*ENGINE)->recognize(imageOf(TEXT, 32)));
}
