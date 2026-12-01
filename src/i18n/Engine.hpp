#pragma once

#include "../helpers/Memory.hpp"

#include <cstdint>
#include <string>

#include <hyprutils/i18n/I18nEngine.hpp>

namespace I18n {
    //NOLINTNEXTLINE
    enum eTextKeys : uint64_t {
        TXT_KEY_TOOLBAR_COPY = 0,
        TXT_KEY_TOOLBAR_SAVE,
        TXT_KEY_TOOLBAR_COPY_AND_SAVE,
        TXT_KEY_TOOLBAR_DONE,

        TXT_KEY_OCR_NO_TEXT,

        TXT_KEY_SETTINGS_ROUNDING,
        TXT_KEY_SETTINGS_SHADOW,
        TXT_KEY_SETTINGS_NOTIFY,
        TXT_KEY_SETTINGS_OCR,
        TXT_KEY_SETTINGS_NO_LANGUAGES,

        TXT_KEY_NOTIF_SAVED_AND_COPIED,
        TXT_KEY_NOTIF_SAVED,
        TXT_KEY_NOTIF_COPIED,
        TXT_KEY_NOTIF_DONE,
        TXT_KEY_NOTIF_FAILED,
        TXT_KEY_NOTIF_STILL_COPIED,
        TXT_KEY_NOTIF_STILL_SAVED,

        TXT_KEY_ERROR_BACKEND,
        TXT_KEY_ERROR_NO_OUTPUTS,
        TXT_KEY_ERROR_LAYER,
        TXT_KEY_ERROR_TARGET,
        TXT_KEY_ERROR_COMPOSE,
        TXT_KEY_ERROR_ENCODE,
        TXT_KEY_ERROR_COPY,
        TXT_KEY_ERROR_COPY_TEXT,
        TXT_KEY_ERROR_SAVE,
        TXT_KEY_ERROR_STDOUT,
        TXT_KEY_ERROR_OCR,

        TXT_KEY_COUNT, // not a text
    };

    class CEngine {
      public:
        CEngine(const std::string& locale);
        ~CEngine() = default;

        std::string localize(eTextKeys key, const Hyprutils::I18n::translationVarMap& vars = {});

        // always in english, e.g. for logs
        std::string fallback(eTextKeys key, const Hyprutils::I18n::translationVarMap& vars = {});

      private:
        Hyprutils::I18n::CI18nEngine m_engine;
        std::string                  m_locale;
    };

    // in the system's locale
    UP<CEngine>& engine();
}
