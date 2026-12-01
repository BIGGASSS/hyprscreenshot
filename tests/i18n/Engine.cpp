#include "i18n/Engine.hpp"
#include "helpers/Memory.hpp"

#include <gtest/gtest.h>

using namespace I18n;

TEST(I18n, everythingIsTranslated) {
    CEngine english{"en_US"};

    for (uint64_t k = 0; k < TXT_KEY_COUNT; ++k) {
        EXPECT_FALSE(english.localize(sc<eTextKeys>(k)).empty()) << k;
    }

    for (const auto& locale : {"ja_JP", "pl_PL"}) {
        CEngine engine{locale};

        // a missing one is in english
        for (uint64_t k = 0; k < TXT_KEY_COUNT; ++k) {
            EXPECT_NE(engine.localize(sc<eTextKeys>(k)), english.localize(sc<eTextKeys>(k))) << locale << ": " << k;
        }
    }
}

TEST(I18n, variablesAreReplaced) {
    for (const auto& locale : {"en_US", "ja_JP", "pl_PL"}) {
        CEngine engine{locale};

        EXPECT_TRUE(engine.localize(TXT_KEY_NOTIF_STILL_SAVED, {{"path", "/a.png"}}).ends_with(": /a.png")) << locale;

        for (const auto& k : {TXT_KEY_ERROR_TARGET, TXT_KEY_ERROR_COMPOSE, TXT_KEY_ERROR_ENCODE, TXT_KEY_ERROR_COPY, TXT_KEY_ERROR_COPY_TEXT, TXT_KEY_ERROR_SAVE,
                              TXT_KEY_ERROR_STDOUT, TXT_KEY_ERROR_OCR}) {
            EXPECT_TRUE(engine.localize(k, {{"error", "{error} one"}}).ends_with(": {error} one")) << locale << ": " << k;
        }
    }
}

TEST(I18n, locales) {
    EXPECT_EQ(CEngine{"pl"}.localize(TXT_KEY_TOOLBAR_COPY), "Kopiuj");

    for (const auto& locale : {"de_DE", "C", ""}) {
        EXPECT_EQ(CEngine{locale}.localize(TXT_KEY_TOOLBAR_COPY), "Copy") << locale;
    }

    EXPECT_EQ(CEngine{"pl_PL"}.fallback(TXT_KEY_TOOLBAR_COPY), "Copy");
}
