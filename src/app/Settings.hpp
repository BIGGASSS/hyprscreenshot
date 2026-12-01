#pragma once

#include "../output/Decorations.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include <hyprutils/signal/Signal.hpp>

enum eSetting : uint8_t {
    SETTING_ROUNDING = 0,
    SETTING_SHADOW,
    SETTING_NOTIFY,

    SETTING_COUNT, // not a setting
};

// what the user can change while selecting. Never saved
class CSettings {
  public:
    CSettings(const Output::SDecorations& decorations, bool notify, const std::vector<std::string>& languages);
    ~CSettings() = default;

    bool enabled(eSetting setting) const;
    void setEnabled(eSetting setting, bool enabled);

    // with the sizes from the start, or the default ones if there were none
    Output::SDecorations decorations() const;

    // of text to recognize, the most important one first. No text is recognized if there are none
    const std::vector<std::string>& languages() const;
    void                            setLanguageEnabled(const std::string& language, bool enabled);

    // whether the user is changing them. Only one screen shows them, but all of them can close them
    bool shown() const;
    void setShown(bool shown);

    struct {
        Hyprutils::Signal::CSignalT<> changed;

        // emitted after changed
        Hyprutils::Signal::CSignalT<> languagesChanged;
    } m_events;

  private:
    double                          m_rounding = 0;
    double                          m_shadow   = 0;

    std::array<bool, SETTING_COUNT> m_enabled = {};
    std::vector<std::string>        m_languages;
    bool                            m_shown = false;
};
