#include "app/Settings.hpp"

#include <gtest/gtest.h>

using CLanguages = std::vector<std::string>;

TEST(Settings, decorationsKeepTheirSize) {
    CSettings settings{{.rounding = 8.5}, false, {}};

    EXPECT_TRUE(settings.enabled(SETTING_ROUNDING));
    EXPECT_EQ(settings.decorations().rounding, 8.5);

    settings.setEnabled(SETTING_ROUNDING, false);
    EXPECT_EQ(settings.decorations().rounding, std::nullopt);

    settings.setEnabled(SETTING_ROUNDING, true);
    EXPECT_EQ(settings.decorations().rounding, 8.5);
}

TEST(Settings, decorationsWithoutASizeUseTheDefault) {
    CSettings settings{{.rounding = 0}, false, {}};

    EXPECT_FALSE(settings.enabled(SETTING_ROUNDING));
    EXPECT_FALSE(settings.enabled(SETTING_SHADOW));
    EXPECT_EQ(settings.decorations().rounding, std::nullopt);
    EXPECT_EQ(settings.decorations().shadow, std::nullopt);

    settings.setEnabled(SETTING_ROUNDING, true);
    settings.setEnabled(SETTING_SHADOW, true);
    EXPECT_EQ(settings.decorations().rounding, Output::DEFAULT_ROUNDING);
    EXPECT_EQ(settings.decorations().shadow, Output::DEFAULT_SHADOW);
}

TEST(Settings, languagesKeepTheirOrder) {
    CSettings settings{{}, false, {"jpn", "eng"}};

    settings.setLanguageEnabled("deu", true);
    settings.setLanguageEnabled("eng", true);
    EXPECT_EQ(settings.languages(), (CLanguages{"jpn", "eng", "deu"}));

    settings.setLanguageEnabled("jpn", false);
    EXPECT_EQ(settings.languages(), (CLanguages{"eng", "deu"}));

    settings.setLanguageEnabled("jpn", true);
    EXPECT_EQ(settings.languages(), (CLanguages{"eng", "deu", "jpn"}));
}

TEST(Settings, onlyEmitsChanges) {
    CSettings settings{{}, true, {"eng"}};

    int       changed = 0, languagesChanged = 0;
    settings.m_events.changed.listenStatic([&changed] { ++changed; });
    settings.m_events.languagesChanged.listenStatic([&languagesChanged] { ++languagesChanged; });

    settings.setEnabled(SETTING_NOTIFY, true);
    settings.setLanguageEnabled("eng", true);
    settings.setLanguageEnabled("jpn", false);
    EXPECT_EQ(changed, 0);

    settings.setEnabled(SETTING_NOTIFY, false);
    EXPECT_EQ(changed, 1);
    EXPECT_EQ(languagesChanged, 0);

    // off
    settings.setLanguageEnabled("eng", false);
    EXPECT_EQ(changed, 2);
    EXPECT_EQ(languagesChanged, 1);
}
