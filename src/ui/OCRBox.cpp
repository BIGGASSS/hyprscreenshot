#include "OCRBox.hpp"
#include "Shorten.hpp"

#include "../i18n/Engine.hpp"

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

constexpr double   MAX_WIDTH  = 320;
constexpr size_t   MAX_LINES  = 15;
constexpr size_t   MAX_LENGTH = 600;

static std::string previewFor(const OCR::CResult& text) {
    if (!text)
        return I18n::engine()->localize(I18n::TXT_KEY_ERROR_OCR, {{"error", text.error()}});

    if (text->empty())
        return I18n::engine()->localize(I18n::TXT_KEY_OCR_NO_TEXT);

    return UI::shorten(*text, MAX_LINES, MAX_LENGTH);
}

// two sheets
static void drawCopy(cairo_t* cairo) {
    cairo_set_line_width(cairo, 0.1);
    cairo_set_line_join(cairo, CAIRO_LINE_JOIN_ROUND);

    cairo_rectangle(cairo, 0.35, 0.35, 0.55, 0.55);
    cairo_stroke(cairo);

    cairo_move_to(cairo, 0.2, 0.65);
    cairo_line_to(cairo, 0.1, 0.65);
    cairo_line_to(cairo, 0.1, 0.1);
    cairo_line_to(cairo, 0.65, 0.1);
    cairo_line_to(cairo, 0.65, 0.2);
    cairo_stroke(cairo);
}

COCRBox::COCRBox(SP<IBackend> backend, SP<IElement> parent) : m_bar(backend, parent, CFloatingBar::DIRECTION_HORIZONTAL, HT_LAYOUT_ALIGN_START) {
    m_text = CTextBuilder::begin()
                 ->color([weak = WP<IBackend>{backend}] { return weak->getPalette()->m_colors.text; })
                 ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                 ->clampSize({MAX_WIDTH, 0.0})
                 ->markup(false)
                 ->noEllipsize(true)
                 ->async(false)
                 ->commence();

    m_button = makeUnique<CBarButton>(backend, CBarButton::withTextColor(backend, drawCopy), [this] { m_events.copy.emit(); });

    m_bar.add(m_text);
    m_bar.add(m_button->element());
}

void COCRBox::setText(const OCR::CResult& text) {
    m_copyable = text && !text->empty();

    m_text->setText(previewFor(text));
    m_button->element()->setVisible(m_copyable);
}

bool COCRBox::copyable() const {
    return m_copyable;
}

void COCRBox::setCompact(bool compact) {
    m_text->setVisible(!compact);
}

CFloatingBar& COCRBox::bar() {
    return m_bar;
}
