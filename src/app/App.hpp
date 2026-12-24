#pragma once

#include "../helpers/Memory.hpp"
#include "../capture/Capturer.hpp"
#include "../capture/Target.hpp"
#include "../i18n/Engine.hpp"
#include "../ocr/Engine.hpp"
#include "../output/Decorations.hpp"
#include "../output/File.hpp"
#include "../output/Notification.hpp"
#include "../ui/Toolbar.hpp"

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include <hyprutils/os/FileDescriptor.hpp>

namespace Hyprtoolkit {
    class IBackend;
    struct SPixelBuffer;
}

namespace OCR {
    class CLiveText;
}

class CAnnotations;
class COverlay;
class CSelection;
class CSettings;
class CTools;

struct SAppOptions {
    // the default one if not set
    std::optional<std::filesystem::path> outputDir;

    // a pattern
    std::string          filename{Output::DEFAULT_NAME};

    Output::SDecorations decorations;

    // about how it went
    bool notify = false;

    // whether the cursor is captured, too
    bool cursor = false;

    // the user selects it if not set
    std::optional<STarget> target;

    // only for targets
    eToolbarAction action = TOOLBAR_ACTION_COPY_AND_SAVE;

    // for recognizing text, until the user changes the languages. Not set if there are none
    std::vector<std::string> ocrLanguages;
    UP<OCR::IEngine>         ocrEngine;

    // where to write the image to, instead of copying or saving it
    Hyprutils::OS::CFileDescriptor stdoutFD;
};

class CApp {
  public:
    CApp(SAppOptions&& options);
    ~CApp();

    // returns the exit code
    int run();

  private:
    void                      startCapture();
    void                      onCaptured(const std::vector<SCapture>& captures);
    void                      finishTarget(const STarget& target);
    void                      addOverlay(const SCapture& capture);
    void                      removeOverlay(WP<COverlay> overlay);
    void                      resetSelection();
    void                      finish(eToolbarAction action);
    void                      copyText();
    void                      updateOCREngine();
    void                      finishText(const OCR::CResult& text);
    Output::SResult           output(eToolbarAction action, Hyprtoolkit::SPixelBuffer& image, double scale);
    void                      cancel();
    void                      fail(I18n::eTextKeys error, const Hyprutils::I18n::translationVarMap& vars = {});
    void                      notify(const Output::SResult& result);
    void                      quit(int exitCode);

    SP<Hyprtoolkit::IBackend> m_backend;
    UP<CCapturer>             m_capturer;
    std::vector<std::string>  m_sleeping;
    SP<CSelection>            m_selection;
    SP<CAnnotations>          m_annotations;
    SP<CTools>                m_tools;
    SP<OCR::CLiveText>        m_liveText;
    SP<std::vector<SCapture>> m_captures = makeShared<std::vector<SCapture>>();
    std::vector<SP<COverlay>> m_overlays;

    SAppOptions               m_options;
    SP<CSettings>             m_settings;
    bool                      m_finishing = false;
    int                       m_exitCode  = 0;
};
