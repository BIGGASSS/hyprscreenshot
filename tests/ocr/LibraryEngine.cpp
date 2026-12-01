#include "ocr/LibraryEngine.hpp"

#include "TextImage.hpp"

#include <gtest/gtest.h>

using namespace OCR;

static constexpr const char* TEXT = "The quick brown fox";

TEST(LibraryEngine, recognizes) {
    const auto ENGINE = CLibraryEngine::load("eng");
    if (!ENGINE || !(*ENGINE)->init())
        GTEST_SKIP() << "libtesseract or its languages are not installed";

    EXPECT_EQ((*ENGINE)->recognize(imageOf(TEXT, 32)), TEXT);

    // it can be used again
    EXPECT_EQ((*ENGINE)->recognize(imageOf("", 32)), "");
    EXPECT_EQ((*ENGINE)->recognize(imageOf(TEXT, 32)), TEXT);

    (*ENGINE)->cancel();
    EXPECT_FALSE((*ENGINE)->recognize(imageOf(TEXT, 32)));
}

TEST(LibraryEngine, unknownLanguage) {
    const auto ENGINE = CLibraryEngine::load("definitelynotalanguage");
    if (!ENGINE)
        GTEST_SKIP() << "libtesseract is not installed";

    EXPECT_FALSE((*ENGINE)->init());
}
