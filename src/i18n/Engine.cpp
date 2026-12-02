#include "Engine.hpp"

using namespace Hyprutils::I18n;

constexpr const char* FALLBACK_LOCALE = "en_US";

I18n::CEngine::CEngine(const std::string& locale) : m_locale(locale) {
    m_engine.setFallbackLocale(FALLBACK_LOCALE);

    // en_US (English)
    m_engine.registerEntry("en_US", TXT_KEY_TOOLBAR_COPY, "Copy");
    m_engine.registerEntry("en_US", TXT_KEY_TOOLBAR_SAVE, "Save");
    m_engine.registerEntry("en_US", TXT_KEY_TOOLBAR_COPY_AND_SAVE, "Copy and save");
    m_engine.registerEntry("en_US", TXT_KEY_TOOLBAR_DONE, "Done");

    m_engine.registerEntry("en_US", TXT_KEY_OCR_NO_TEXT, "No text found");

    m_engine.registerEntry("en_US", TXT_KEY_SETTINGS_ROUNDING, "Rounded corners");
    m_engine.registerEntry("en_US", TXT_KEY_SETTINGS_SHADOW, "Shadow");
    m_engine.registerEntry("en_US", TXT_KEY_SETTINGS_NOTIFY, "Notification");
    m_engine.registerEntry("en_US", TXT_KEY_SETTINGS_OCR, "Text recognition");
    m_engine.registerEntry("en_US", TXT_KEY_SETTINGS_NO_LANGUAGES, "No languages installed");

    m_engine.registerEntry("en_US", TXT_KEY_NOTIF_SAVED_AND_COPIED, "Saved & Copied!");
    m_engine.registerEntry("en_US", TXT_KEY_NOTIF_SAVED, "Saved!");
    m_engine.registerEntry("en_US", TXT_KEY_NOTIF_COPIED, "Copied!");
    m_engine.registerEntry("en_US", TXT_KEY_NOTIF_DONE, "Done!");
    m_engine.registerEntry("en_US", TXT_KEY_NOTIF_FAILED, "Screenshot failed");
    m_engine.registerEntry("en_US", TXT_KEY_NOTIF_STILL_COPIED, "It was copied, though");
    m_engine.registerEntry("en_US", TXT_KEY_NOTIF_STILL_SAVED, "It was saved, though: {path}");

    m_engine.registerEntry("en_US", TXT_KEY_ERROR_BACKEND, "Failed creating a backend");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_NO_OUTPUTS, "Couldn't capture any outputs");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_LAYER, "Couldn't open a layer. Does your compositor support layer-shell?");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_TARGET, "Couldn't take the screenshot: {error}");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_COMPOSE, "Couldn't create an image: {error}");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_ENCODE, "Couldn't encode the image: {error}");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_COPY, "Couldn't copy the image: {error}");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_COPY_TEXT, "Couldn't copy the text: {error}");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_SAVE, "Couldn't save the image: {error}");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_STDOUT, "Couldn't write the image to stdout: {error}");
    m_engine.registerEntry("en_US", TXT_KEY_ERROR_OCR, "Couldn't recognize the text: {error}");

    // fr_FR (French)
    m_engine.registerEntry("fr_FR", TXT_KEY_TOOLBAR_COPY, "Copier");
    m_engine.registerEntry("fr_FR", TXT_KEY_TOOLBAR_SAVE, "Enregistrer");
    m_engine.registerEntry("fr_FR", TXT_KEY_TOOLBAR_COPY_AND_SAVE, "Copier et enregistrer");
    m_engine.registerEntry("fr_FR", TXT_KEY_TOOLBAR_DONE, "Terminé");

    m_engine.registerEntry("fr_FR", TXT_KEY_OCR_NO_TEXT, "Aucun texte détecté");

    m_engine.registerEntry("fr_FR", TXT_KEY_SETTINGS_ROUNDING, "Coins arrondis");
    m_engine.registerEntry("fr_FR", TXT_KEY_SETTINGS_SHADOW, "Ombre");
    m_engine.registerEntry("fr_FR", TXT_KEY_SETTINGS_NOTIFY, "Notification");
    m_engine.registerEntry("fr_FR", TXT_KEY_SETTINGS_OCR, "Reconnaissance de texte");
    m_engine.registerEntry("fr_FR", TXT_KEY_SETTINGS_NO_LANGUAGES, "Aucune langue installée");

    m_engine.registerEntry("fr_FR", TXT_KEY_NOTIF_SAVED_AND_COPIED, "Enregistré et copié !");
    m_engine.registerEntry("fr_FR", TXT_KEY_NOTIF_SAVED, "Enregistré !");
    m_engine.registerEntry("fr_FR", TXT_KEY_NOTIF_COPIED, "Copié !");
    m_engine.registerEntry("fr_FR", TXT_KEY_NOTIF_DONE, "Terminé !");
    m_engine.registerEntry("fr_FR", TXT_KEY_NOTIF_FAILED, "Échec de la capture d'écran");
    m_engine.registerEntry("fr_FR", TXT_KEY_NOTIF_STILL_COPIED, "L'image a tout de même été copiée");
    m_engine.registerEntry("fr_FR", TXT_KEY_NOTIF_STILL_SAVED, "L'image a tout de même été enregistrée : {path}");

    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_BACKEND, "Impossible de créer un backend");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_NO_OUTPUTS, "Impossible de capturer un écran");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_LAYER, "Impossible d'ouvrir un calque. Votre compositeur prend-il en charge layer-shell ?");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_TARGET, "Impossible de prendre la capture d'écran : {error}");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_COMPOSE, "Impossible de créer l'image : {error}");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_ENCODE, "Impossible d'encoder l'image : {error}");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_COPY, "Impossible de copier l'image : {error}");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_COPY_TEXT, "Impossible de copier le texte : {error}");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_SAVE, "Impossible d'enregistrer l'image : {error}");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_STDOUT, "Impossible d'écrire l'image sur la sortie standard : {error}");
    m_engine.registerEntry("fr_FR", TXT_KEY_ERROR_OCR, "Impossible de reconnaître le texte : {error}");

    // ja_JP (Japanese)
    m_engine.registerEntry("ja_JP", TXT_KEY_TOOLBAR_COPY, "コピー");
    m_engine.registerEntry("ja_JP", TXT_KEY_TOOLBAR_SAVE, "保存");
    m_engine.registerEntry("ja_JP", TXT_KEY_TOOLBAR_COPY_AND_SAVE, "コピーして保存");
    m_engine.registerEntry("ja_JP", TXT_KEY_TOOLBAR_DONE, "完了");

    m_engine.registerEntry("ja_JP", TXT_KEY_OCR_NO_TEXT, "テキストが見つかりません");

    m_engine.registerEntry("ja_JP", TXT_KEY_SETTINGS_ROUNDING, "角を丸くする");
    m_engine.registerEntry("ja_JP", TXT_KEY_SETTINGS_SHADOW, "影");
    m_engine.registerEntry("ja_JP", TXT_KEY_SETTINGS_NOTIFY, "通知");
    m_engine.registerEntry("ja_JP", TXT_KEY_SETTINGS_OCR, "テキスト認識");
    m_engine.registerEntry("ja_JP", TXT_KEY_SETTINGS_NO_LANGUAGES, "言語がインストールされていません");

    m_engine.registerEntry("ja_JP", TXT_KEY_NOTIF_SAVED_AND_COPIED, "保存してコピーしました");
    m_engine.registerEntry("ja_JP", TXT_KEY_NOTIF_SAVED, "保存しました");
    m_engine.registerEntry("ja_JP", TXT_KEY_NOTIF_COPIED, "コピーしました");
    m_engine.registerEntry("ja_JP", TXT_KEY_NOTIF_DONE, "完了しました");
    m_engine.registerEntry("ja_JP", TXT_KEY_NOTIF_FAILED, "スクリーンショットに失敗しました");
    m_engine.registerEntry("ja_JP", TXT_KEY_NOTIF_STILL_COPIED, "ただし、画像はコピーされています");
    m_engine.registerEntry("ja_JP", TXT_KEY_NOTIF_STILL_SAVED, "ただし、画像は保存されています: {path}");

    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_BACKEND, "バックエンドを作成できませんでした");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_NO_OUTPUTS, "どの画面もキャプチャできませんでした");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_LAYER, "レイヤーを開けませんでした。コンポジターは layer-shell に対応していますか？");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_TARGET, "スクリーンショットを撮影できませんでした: {error}");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_COMPOSE, "画像を作成できませんでした: {error}");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_ENCODE, "画像をエンコードできませんでした: {error}");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_COPY, "画像をコピーできませんでした: {error}");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_COPY_TEXT, "テキストをコピーできませんでした: {error}");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_SAVE, "画像を保存できませんでした: {error}");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_STDOUT, "画像を標準出力に書き込めませんでした: {error}");
    m_engine.registerEntry("ja_JP", TXT_KEY_ERROR_OCR, "テキストを認識できませんでした: {error}");

    // pl_PL (Polish)
    m_engine.registerEntry("pl_PL", TXT_KEY_TOOLBAR_COPY, "Kopiuj");
    m_engine.registerEntry("pl_PL", TXT_KEY_TOOLBAR_SAVE, "Zapisz");
    m_engine.registerEntry("pl_PL", TXT_KEY_TOOLBAR_COPY_AND_SAVE, "Kopiuj i zapisz");
    m_engine.registerEntry("pl_PL", TXT_KEY_TOOLBAR_DONE, "Gotowe");

    m_engine.registerEntry("pl_PL", TXT_KEY_OCR_NO_TEXT, "Nie znaleziono tekstu");

    m_engine.registerEntry("pl_PL", TXT_KEY_SETTINGS_ROUNDING, "Zaokrąglone rogi");
    m_engine.registerEntry("pl_PL", TXT_KEY_SETTINGS_SHADOW, "Cień");
    m_engine.registerEntry("pl_PL", TXT_KEY_SETTINGS_NOTIFY, "Powiadomienie");
    m_engine.registerEntry("pl_PL", TXT_KEY_SETTINGS_OCR, "Rozpoznawanie tekstu");
    m_engine.registerEntry("pl_PL", TXT_KEY_SETTINGS_NO_LANGUAGES, "Brak zainstalowanych języków");

    m_engine.registerEntry("pl_PL", TXT_KEY_NOTIF_SAVED_AND_COPIED, "Zapisano i skopiowano!");
    m_engine.registerEntry("pl_PL", TXT_KEY_NOTIF_SAVED, "Zapisano!");
    m_engine.registerEntry("pl_PL", TXT_KEY_NOTIF_COPIED, "Skopiowano!");
    m_engine.registerEntry("pl_PL", TXT_KEY_NOTIF_DONE, "Gotowe!");
    m_engine.registerEntry("pl_PL", TXT_KEY_NOTIF_FAILED, "Zrzut ekranu nie powiódł się");
    m_engine.registerEntry("pl_PL", TXT_KEY_NOTIF_STILL_COPIED, "Obraz został jednak skopiowany");
    m_engine.registerEntry("pl_PL", TXT_KEY_NOTIF_STILL_SAVED, "Obraz został jednak zapisany: {path}");

    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_BACKEND, "Nie udało się utworzyć backendu");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_NO_OUTPUTS, "Nie udało się przechwycić żadnego ekranu");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_LAYER, "Nie udało się otworzyć warstwy. Czy twój kompozytor obsługuje layer-shell?");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_TARGET, "Nie udało się zrobić zrzutu ekranu: {error}");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_COMPOSE, "Nie udało się utworzyć obrazu: {error}");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_ENCODE, "Nie udało się zakodować obrazu: {error}");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_COPY, "Nie udało się skopiować obrazu: {error}");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_COPY_TEXT, "Nie udało się skopiować tekstu: {error}");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_SAVE, "Nie udało się zapisać obrazu: {error}");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_STDOUT, "Nie udało się wypisać obrazu na stdout: {error}");
    m_engine.registerEntry("pl_PL", TXT_KEY_ERROR_OCR, "Nie udało się rozpoznać tekstu: {error}");
}

std::string I18n::CEngine::localize(eTextKeys key, const translationVarMap& vars) {
    return m_engine.localizeEntry(m_locale, key, vars);
}

std::string I18n::CEngine::fallback(eTextKeys key, const translationVarMap& vars) {
    return m_engine.localizeEntry(FALLBACK_LOCALE, key, vars);
}

UP<I18n::CEngine>& I18n::engine() {
    static auto engine = makeUnique<CEngine>(CI18nEngine{}.getSystemLocale().locale());
    return engine;
}
