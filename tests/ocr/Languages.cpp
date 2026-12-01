#include "ocr/Engine.hpp"
#include "ocr/Languages.hpp"
#include "ocr/LibraryEngine.hpp"
#include "ocr/ProcessEngine.hpp"

#include <gtest/gtest.h>

using namespace OCR;

using CLanguages = std::vector<std::string>;

TEST(Languages, parse) {
    EXPECT_EQ(parseLanguages("eng"), CLanguages{"eng"});
    EXPECT_EQ(parseLanguages("jpn+eng+script/Latin"), (CLanguages{"jpn", "eng", "script/Latin"}));
    EXPECT_EQ(parseLanguages("jpn++eng+jpn+"), (CLanguages{"jpn", "eng"}));

    EXPECT_TRUE(parseLanguages("").empty());
    EXPECT_TRUE(parseLanguages("+ +").empty());
}

TEST(Languages, join) {
    EXPECT_EQ(joinLanguages({}), "");
    EXPECT_EQ(joinLanguages({"eng"}), "eng");
    EXPECT_EQ(joinLanguages({"jpn", "eng"}), "jpn+eng");
}

TEST(Languages, parseList) {
    EXPECT_EQ(parseLanguageList("List of available languages in \"/tessdata/\" (4):\neng\nequ\nosd\nscript/Latin\n"), (CLanguages{"eng", "script/Latin"}));
    EXPECT_TRUE(parseLanguageList("List of available languages in \"/tessdata/\" (0):\n").empty());
    EXPECT_TRUE(parseLanguageList("").empty());
}

TEST(Languages, enginesAgree) {
    const auto LIBRARY = CLibraryEngine::languages();
    const auto PROCESS = CProcessEngine::languages();
    if (!LIBRARY || !PROCESS)
        GTEST_SKIP() << "libtesseract or tesseract are not installed";

    EXPECT_EQ(*LIBRARY, *PROCESS);
    EXPECT_EQ(availableLanguages(), LIBRARY);
}
