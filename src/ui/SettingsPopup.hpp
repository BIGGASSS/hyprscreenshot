#pragma once

#include "FloatingBar.hpp"

#include "../app/Settings.hpp"
#include "../helpers/Memory.hpp"

#include <string>
#include <vector>

#include <hyprutils/signal/Listener.hpp>

namespace Hyprtoolkit {
    class CCheckboxElement;
}

class CSettingsPopup {
  public:
    // the languages can only be changed with hasLanguages
    CSettingsPopup(SP<Hyprtoolkit::IBackend> backend, SP<Hyprtoolkit::IElement> parent, SP<CSettings> settings, bool hasLanguages);
    ~CSettingsPopup() = default;

    // before it's shown
    void          prepare();

    CFloatingBar& bar();

  private:
    void                      addSetting(eSetting setting);
    void                      addLanguages();
    SP<Hyprtoolkit::IElement> makeLanguageList(const std::vector<std::string>& languages);
    SP<Hyprtoolkit::IElement> makeText(std::string&& text) const;
    void                      update();

    WP<Hyprtoolkit::IBackend> m_backend;
    SP<CSettings>             m_settings;
    CFloatingBar              m_bar;

    bool                      m_languagesMissing = false;

    struct SSettingBox {
        eSetting                          setting = SETTING_ROUNDING;
        SP<Hyprtoolkit::CCheckboxElement> checkbox;
    };

    struct SLanguageBox {
        std::string                       language;
        SP<Hyprtoolkit::CCheckboxElement> checkbox;
    };

    std::vector<SSettingBox>  m_settingBoxes;
    std::vector<SLanguageBox> m_languageBoxes;

    struct {
        Hyprutils::Signal::CHyprSignalListener changed;
    } m_listeners;
};
