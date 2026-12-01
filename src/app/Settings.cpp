#include "Settings.hpp"

#include <algorithm>
#include <optional>

static bool isUsed(const std::optional<double>& size) {
    return size.value_or(0) > 0;
}

CSettings::CSettings(const Output::SDecorations& decorations, bool notify, const std::vector<std::string>& languages) :
    m_rounding(isUsed(decorations.rounding) ? *decorations.rounding : Output::DEFAULT_ROUNDING),
    m_shadow(isUsed(decorations.shadow) ? *decorations.shadow : Output::DEFAULT_SHADOW), m_languages(languages) {
    m_enabled[SETTING_ROUNDING] = isUsed(decorations.rounding);
    m_enabled[SETTING_SHADOW]   = isUsed(decorations.shadow);
    m_enabled[SETTING_NOTIFY]   = notify;
}

bool CSettings::enabled(eSetting setting) const {
    return m_enabled[setting];
}

void CSettings::setEnabled(eSetting setting, bool enabled) {
    if (m_enabled[setting] == enabled)
        return;

    m_enabled[setting] = enabled;

    m_events.changed.emit();
}

Output::SDecorations CSettings::decorations() const {
    Output::SDecorations result;

    if (enabled(SETTING_ROUNDING))
        result.rounding = m_rounding;

    if (enabled(SETTING_SHADOW))
        result.shadow = m_shadow;

    return result;
}

const std::vector<std::string>& CSettings::languages() const {
    return m_languages;
}

void CSettings::setLanguageEnabled(const std::string& language, bool enabled) {
    if (std::ranges::contains(m_languages, language) == enabled)
        return;

    if (enabled)
        m_languages.emplace_back(language);
    else
        std::erase(m_languages, language);

    m_events.changed.emit();
    m_events.languagesChanged.emit();
}

bool CSettings::shown() const {
    return m_shown;
}

void CSettings::setShown(bool shown) {
    if (m_shown == shown)
        return;

    m_shown = shown;

    m_events.changed.emit();
}
