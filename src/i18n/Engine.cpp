#include "Engine.hpp"

using namespace Hyprutils::I18n;

constexpr const char* FALLBACK_LOCALE = "en_US";

I18n::CEngine::CEngine(const std::string& locale) : m_locale(locale) {
    m_engine.setFallbackLocale(FALLBACK_LOCALE);

    // de_CH (Swiss German)
    m_engine.registerEntry("de_CH", TXT_KEY_TOOLBAR_COPY, "Kopiere");
    m_engine.registerEntry("de_CH", TXT_KEY_TOOLBAR_SAVE, "Spichere");
    m_engine.registerEntry("de_CH", TXT_KEY_TOOLBAR_COPY_AND_SAVE, "Kopiere ond spichere");
    m_engine.registerEntry("de_CH", TXT_KEY_TOOLBAR_DONE, "Fertig");

    m_engine.registerEntry("de_CH", TXT_KEY_OCR_NO_TEXT, "Kei text gfonde");

    m_engine.registerEntry("de_CH", TXT_KEY_SETTINGS_ROUNDING, "Abgrondeti Egge");
    m_engine.registerEntry("de_CH", TXT_KEY_SETTINGS_SHADOW, "Schatte");
    m_engine.registerEntry("de_CH", TXT_KEY_SETTINGS_NOTIFY, "Benochrichtigung");
    m_engine.registerEntry("de_CH", TXT_KEY_SETTINGS_OCR, "Texterkönnig");
    m_engine.registerEntry("de_CH", TXT_KEY_SETTINGS_NO_LANGUAGES, "Kei sproche installiert");

    m_engine.registerEntry("de_CH", TXT_KEY_NOTIF_SAVED_AND_COPIED, "Gspicheret & kopiert!");
    m_engine.registerEntry("de_CH", TXT_KEY_NOTIF_SAVED, "Gspicheret!");
    m_engine.registerEntry("de_CH", TXT_KEY_NOTIF_COPIED, "Kopiert!");
    m_engine.registerEntry("de_CH", TXT_KEY_NOTIF_DONE, "Fertig!");
    m_engine.registerEntry("de_CH", TXT_KEY_NOTIF_FAILED, "Screenshot fählgschlage");
    m_engine.registerEntry("de_CH", TXT_KEY_NOTIF_STILL_COPIED, "Es esch aber kopiert worde");
    m_engine.registerEntry("de_CH", TXT_KEY_NOTIF_STILL_SAVED, "Es esch aber gspicheret worde: {path}");

    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_BACKEND, "S backend hed ned chönne erstellt wärde");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_NO_OUTPUTS, "Kei output hed chönne uufgno wärde");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_LAYER, "En layer hed ned chönne göffnet wärde. Onderstötzt din Compositor layer-shell?");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_TARGET, "Screenshot hed ned chönne gmacht wärde: {error}");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_COMPOSE, "Beld hed ned chönne gmacht wärde: {error}");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_ENCODE, "Beld hed ned chönne kodiert wärde: {error}");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_COPY, "Beld hed ned chönne kopiert wärde: {error}");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_COPY_TEXT, "Text hed ned chönne kopiert wärde: {error}");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_SAVE, "Beld hed ned chönne gspicheret wärde: {error}");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_STDOUT, "Beld hed ned chönne i stdout gscherbe wärde: {error}");
    m_engine.registerEntry("de_CH", TXT_KEY_ERROR_OCR, "Text hed ned chönne erkönnt wärde: {error}");

    // de_DE (German)
    m_engine.registerEntry("de_DE", TXT_KEY_TOOLBAR_COPY, "Kopieren");
    m_engine.registerEntry("de_DE", TXT_KEY_TOOLBAR_SAVE, "Speichern");
    m_engine.registerEntry("de_DE", TXT_KEY_TOOLBAR_COPY_AND_SAVE, "Kopieren & Speichern");
    m_engine.registerEntry("de_DE", TXT_KEY_TOOLBAR_DONE, "Fertig");

    m_engine.registerEntry("de_DE", TXT_KEY_OCR_NO_TEXT, "Kein Text gefunden");

    m_engine.registerEntry("de_DE", TXT_KEY_SETTINGS_ROUNDING, "Abgerundete Ecken");
    m_engine.registerEntry("de_DE", TXT_KEY_SETTINGS_SHADOW, "Schatten");
    m_engine.registerEntry("de_DE", TXT_KEY_SETTINGS_NOTIFY, "Benachrichtigen");
    m_engine.registerEntry("de_DE", TXT_KEY_SETTINGS_OCR, "Texterkennung");
    m_engine.registerEntry("de_DE", TXT_KEY_SETTINGS_NO_LANGUAGES, "Keine Sprachen installiert");

    m_engine.registerEntry("de_DE", TXT_KEY_NOTIF_SAVED_AND_COPIED, "Gespeichert & Kopiert!");
    m_engine.registerEntry("de_DE", TXT_KEY_NOTIF_SAVED, "Gespeichert!");
    m_engine.registerEntry("de_DE", TXT_KEY_NOTIF_COPIED, "Kopiert!");
    m_engine.registerEntry("de_DE", TXT_KEY_NOTIF_DONE, "Fertig!");
    m_engine.registerEntry("de_DE", TXT_KEY_NOTIF_FAILED, "Aufnahme fehlgeschlagen");
    m_engine.registerEntry("de_DE", TXT_KEY_NOTIF_STILL_COPIED, "Es wurde aber kopiert");
    m_engine.registerEntry("de_DE", TXT_KEY_NOTIF_STILL_SAVED, "Es wurde aber gespeichert: {path}");

    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_BACKEND, "Backend konnte nicht erstellt werden");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_NO_OUTPUTS, "Kein Bildschirm konnte aufgenommen werden");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_LAYER, "Layer konnte nicht geöffnet werden. Unterstützt dein Compositor layer-shell?");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_TARGET, "Aufnahme fehlgeschlagen: {error}");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_COMPOSE, "Bild konnte nicht erstellt werden: {error}");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_ENCODE, "Bild konnte nicht kodiert werden: {error}");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_COPY, "Bild konnte nicht kopiert werden: {error}");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_COPY_TEXT, "Text konnte nicht kopiert werden: {error}");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_SAVE, "Bild konnte nicht gespeichert werden: {error}");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_STDOUT, "Bild konnte nicht in den stdout geschrieben werden: {error}");
    m_engine.registerEntry("de_DE", TXT_KEY_ERROR_OCR, "Text konnte nicht erkannt werden: {error}");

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

    // it_IT (Italian)
    m_engine.registerEntry("it_IT", TXT_KEY_TOOLBAR_COPY, "Copia");
    m_engine.registerEntry("it_IT", TXT_KEY_TOOLBAR_SAVE, "Salva");
    m_engine.registerEntry("it_IT", TXT_KEY_TOOLBAR_COPY_AND_SAVE, "Copia e Salva");
    m_engine.registerEntry("it_IT", TXT_KEY_TOOLBAR_DONE, "Fatto");

    m_engine.registerEntry("it_IT", TXT_KEY_OCR_NO_TEXT, "Nessun testo trovato");

    m_engine.registerEntry("it_IT", TXT_KEY_SETTINGS_ROUNDING, "Angoli arrotondati");
    m_engine.registerEntry("it_IT", TXT_KEY_SETTINGS_SHADOW, "Ombra");
    m_engine.registerEntry("it_IT", TXT_KEY_SETTINGS_NOTIFY, "Notifica");
    m_engine.registerEntry("it_IT", TXT_KEY_SETTINGS_OCR, "Riconoscimento del testo");
    m_engine.registerEntry("it_IT", TXT_KEY_SETTINGS_NO_LANGUAGES, "Nessuna lingua installata");

    m_engine.registerEntry("it_IT", TXT_KEY_NOTIF_SAVED_AND_COPIED, "Salvato & Copiato!");
    m_engine.registerEntry("it_IT", TXT_KEY_NOTIF_SAVED, "Salvato!");
    m_engine.registerEntry("it_IT", TXT_KEY_NOTIF_COPIED, "Copiato!");
    m_engine.registerEntry("it_IT", TXT_KEY_NOTIF_DONE, "Fatto!");
    m_engine.registerEntry("it_IT", TXT_KEY_NOTIF_FAILED, "Cattura fallita");
    m_engine.registerEntry("it_IT", TXT_KEY_NOTIF_STILL_COPIED, "Tuttavia, è stato copiato");
    m_engine.registerEntry("it_IT", TXT_KEY_NOTIF_STILL_SAVED, "Tuttavia, è stato salvato: {path}");

    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_BACKEND, "Impossibile creare il backend");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_NO_OUTPUTS, "Impossibile catturare alcuno schermo");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_LAYER, "Impossibile aprire il layer. Il tuo compositor supporta layer-shell?");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_TARGET, "Impossibile catturare: {error}");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_COMPOSE, "Impossibile creare l'immagine: {error}");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_ENCODE, "Impossibile codificare l'immagine: {error}");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_COPY, "Impossibile copiare l'immagine: {error}");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_COPY_TEXT, "Impossibile copiare il testo: {error}");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_SAVE, "Impossibile salvare l'immagine: {error}");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_STDOUT, "Impossibile scrivere l'immagine in stdout: {error}");
    m_engine.registerEntry("it_IT", TXT_KEY_ERROR_OCR, "Impossibile riconoscere il testo: {error}");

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

    // sr_RS (Serbian)
    m_engine.registerEntry("sr_RS", TXT_KEY_TOOLBAR_COPY, "Копирај");
    m_engine.registerEntry("sr_RS", TXT_KEY_TOOLBAR_SAVE, "Сачувај");
    m_engine.registerEntry("sr_RS", TXT_KEY_TOOLBAR_COPY_AND_SAVE, "Копирај и сачувај");
    m_engine.registerEntry("sr_RS", TXT_KEY_TOOLBAR_DONE, "Готово");

    m_engine.registerEntry("sr_RS", TXT_KEY_OCR_NO_TEXT, "Текст није пронађен");

    m_engine.registerEntry("sr_RS", TXT_KEY_SETTINGS_ROUNDING, "Заобљени углови");
    m_engine.registerEntry("sr_RS", TXT_KEY_SETTINGS_SHADOW, "Сенка");
    m_engine.registerEntry("sr_RS", TXT_KEY_SETTINGS_NOTIFY, "Обавештење");
    m_engine.registerEntry("sr_RS", TXT_KEY_SETTINGS_OCR, "Препознавање текста");
    m_engine.registerEntry("sr_RS", TXT_KEY_SETTINGS_NO_LANGUAGES, "Нема инсталираних језика");

    m_engine.registerEntry("sr_RS", TXT_KEY_NOTIF_SAVED_AND_COPIED, "Сачувано и копирано!");
    m_engine.registerEntry("sr_RS", TXT_KEY_NOTIF_SAVED, "Сачувано!");
    m_engine.registerEntry("sr_RS", TXT_KEY_NOTIF_COPIED, "Копирано!");
    m_engine.registerEntry("sr_RS", TXT_KEY_NOTIF_DONE, "Готово!");
    m_engine.registerEntry("sr_RS", TXT_KEY_NOTIF_FAILED, "Снимак екрана неуспешан");
    m_engine.registerEntry("sr_RS", TXT_KEY_NOTIF_STILL_COPIED, "Ипак је копиран");
    m_engine.registerEntry("sr_RS", TXT_KEY_NOTIF_STILL_SAVED, "Ипак је сачуван: {path}");

    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_BACKEND, "Неуспешно креирање бекенда");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_NO_OUTPUTS, "Неуспешно хватање излаза");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_LAYER, "Неуспешно отварање слоја. Да ли ваш композитор подржава layer-shell?");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_TARGET, "Неуспешан снимак екрана: {error}");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_COMPOSE, "Неуспешно креирање слике: {error}");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_ENCODE, "Неуспешно енкодирање слике: {error}");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_COPY, "Неуспешно копирање слике: {error}");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_COPY_TEXT, "Неуспешно копирање текста: {error}");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_SAVE, "Неуспешно чување слике: {error}");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_STDOUT, "Неуспешно писање слике у stdout: {error}");
    m_engine.registerEntry("sr_RS", TXT_KEY_ERROR_OCR, "Неуспешно препознавање текста: {error}");

    // sr_RS@latin (Serbian Latin)
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_TOOLBAR_COPY, "Kopiraj");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_TOOLBAR_SAVE, "Sačuvaj");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_TOOLBAR_COPY_AND_SAVE, "Kopiraj i sačuvaj");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_TOOLBAR_DONE, "Gotovo");

    m_engine.registerEntry("sr_RS@latin", TXT_KEY_OCR_NO_TEXT, "Tekst nije pronađen");

    m_engine.registerEntry("sr_RS@latin", TXT_KEY_SETTINGS_ROUNDING, "Zaobljeni uglovi");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_SETTINGS_SHADOW, "Senka");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_SETTINGS_NOTIFY, "Obaveštenje");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_SETTINGS_OCR, "Prepoznavanje teksta");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_SETTINGS_NO_LANGUAGES, "Nema instaliranih jezika");

    m_engine.registerEntry("sr_RS@latin", TXT_KEY_NOTIF_SAVED_AND_COPIED, "Sačuvano i kopirano!");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_NOTIF_SAVED, "Sačuvano!");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_NOTIF_COPIED, "Kopirano!");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_NOTIF_DONE, "Gotovo!");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_NOTIF_FAILED, "Snimak ekrana neuspešan");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_NOTIF_STILL_COPIED, "Ipak je kopiran");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_NOTIF_STILL_SAVED, "Ipak je sačuvan: {path}");

    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_BACKEND, "Neuspešno kreiranje bekenda");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_NO_OUTPUTS, "Neuspešno hvatanje izlaza");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_LAYER, "Neuspešno otvaranje sloja. Da li vaš kompozitor podržava layer-shell?");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_TARGET, "Neuspešan snimak ekrana: {error}");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_COMPOSE, "Neuspešno kreiranje slike: {error}");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_ENCODE, "Neuspešno enkodiranje slike: {error}");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_COPY, "Neuspešno kopiranje slike: {error}");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_COPY_TEXT, "Neuspešno kopiranje teksta: {error}");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_SAVE, "Neuspešno čuvanje slike: {error}");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_STDOUT, "Neuspešno pisanje slike u stdout: {error}");
    m_engine.registerEntry("sr_RS@latin", TXT_KEY_ERROR_OCR, "Neuspešno prepoznavanje teksta: {error}");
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
