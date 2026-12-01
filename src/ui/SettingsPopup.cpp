#include "SettingsPopup.hpp"

#include "../helpers/Logger.hpp"
#include "../i18n/Engine.hpp"
#include "../ocr/Engine.hpp"

#include <algorithm>
#include <array>
#include <functional>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Checkbox.hpp>
#include <hyprtoolkit/element/ColumnLayout.hpp>
#include <hyprtoolkit/element/ScrollArea.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr size_t LANGUAGE_GAP = 6;

// more than that have to be scrolled
constexpr size_t MAX_LANGUAGES = 8;

// in the order they're shown in
constexpr std::array SETTINGS = {SETTING_ROUNDING, SETTING_SHADOW, SETTING_NOTIFY};

static std::string   labelFor(eSetting setting) {
    switch (setting) {
        case SETTING_ROUNDING: return I18n::engine()->localize(I18n::TXT_KEY_SETTINGS_ROUNDING);
        case SETTING_SHADOW: return I18n::engine()->localize(I18n::TXT_KEY_SETTINGS_SHADOW);
        case SETTING_NOTIFY: return I18n::engine()->localize(I18n::TXT_KEY_SETTINGS_NOTIFY);
        case SETTING_COUNT: break;
    }

    return "";
}

static SP<CCheckboxElement> makeCheckbox(std::string&& label, bool toggled, std::function<void(bool)>&& onToggled) {
    return CCheckboxBuilder::begin()
        ->label(std::move(label))
        ->markup(false)
        ->toggled(toggled)
        ->onToggled([onToggled = std::move(onToggled)](SP<CCheckboxElement>, bool on) { onToggled(on); })
        ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
        ->commence();
}

// what's installed, and what the user wanted even if it's not
static std::vector<std::string> languagesFor(const CSettings& settings) {
    const auto AVAILABLE = OCR::availableLanguages();
    if (!AVAILABLE)
        g_logger->log(LOG_WARN, "Couldn't get the languages for OCR: {}", AVAILABLE.error());

    auto result = AVAILABLE.value_or({});

    for (const auto& l : settings.languages()) {
        if (!std::ranges::contains(result, l))
            result.emplace_back(l);
    }

    return result;
}

CSettingsPopup::CSettingsPopup(SP<IBackend> backend, SP<IElement> parent, SP<CSettings> settings, bool hasLanguages) :
    m_backend(backend), m_settings(settings), m_bar(backend, parent, CFloatingBar::DIRECTION_VERTICAL, HT_LAYOUT_ALIGN_START), m_languagesMissing(hasLanguages) {
    for (const auto& s : SETTINGS) {
        addSetting(s);
    }

    m_listeners.changed = m_settings->m_events.changed.listen([this] { update(); });
}

void CSettingsPopup::prepare() {
    // takes a bit, so only if it's needed
    if (m_languagesMissing)
        addLanguages();
}

CFloatingBar& CSettingsPopup::bar() {
    return m_bar;
}

void CSettingsPopup::addSetting(eSetting setting) {
    const auto CHECKBOX = makeCheckbox(labelFor(setting), m_settings->enabled(setting), [this, setting](bool on) { m_settings->setEnabled(setting, on); });

    m_bar.add(CHECKBOX);
    m_settingBoxes.emplace_back(SSettingBox{.setting = setting, .checkbox = CHECKBOX});
}

void CSettingsPopup::addLanguages() {
    m_languagesMissing = false;

    m_bar.add(makeText(I18n::engine()->localize(I18n::TXT_KEY_SETTINGS_OCR)));

    if (const auto LANGUAGES = languagesFor(*m_settings); LANGUAGES.empty())
        m_bar.add(makeText(I18n::engine()->localize(I18n::TXT_KEY_SETTINGS_NO_LANGUAGES)));
    else
        m_bar.add(makeLanguageList(LANGUAGES));
}

SP<IElement> CSettingsPopup::makeLanguageList(const std::vector<std::string>& languages) {
    const auto LIST =
        CColumnLayoutBuilder::begin()->gap(LANGUAGE_GAP)->align(HT_LAYOUT_ALIGN_START)->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})->commence();

    for (const auto& l : languages) {
        const bool ENABLED  = std::ranges::contains(m_settings->languages(), l);
        const auto CHECKBOX = makeCheckbox(std::string{l}, ENABLED, [this, l](bool on) { m_settings->setLanguageEnabled(l, on); });

        LIST->addChild(CHECKBOX);
        m_languageBoxes.emplace_back(SLanguageBox{.language = l, .checkbox = CHECKBOX});
    }

    if (languages.size() <= MAX_LANGUAGES)
        return LIST;

    const double ROW    = (LIST->measure().y + LANGUAGE_GAP) / languages.size();
    const double HEIGHT = (ROW * MAX_LANGUAGES) - LANGUAGE_GAP;
    const auto   SCROLL =
        CScrollAreaBuilder::begin()->scrollY(true)->showScrollbar(true)->size({CDynamicSize::HT_SIZE_PERCENT, CDynamicSize::HT_SIZE_ABSOLUTE, {1.0, HEIGHT}})->commence();

    SCROLL->addChild(LIST);
    return SCROLL;
}

SP<IElement> CSettingsPopup::makeText(std::string&& text) const {
    return CTextBuilder::begin()
        ->text(std::move(text))
        ->color([weak = m_backend] { return weak->getPalette()->m_colors.text; })
        ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
        ->noEllipsize(true)
        ->async(false)
        ->commence();
}

// other screens have one, too
void CSettingsPopup::update() {
    for (const auto& [setting, checkbox] : m_settingBoxes) {
        checkbox->setState(m_settings->enabled(setting));
    }

    for (const auto& [language, checkbox] : m_languageBoxes) {
        checkbox->setState(std::ranges::contains(m_settings->languages(), language));
    }
}
