#include "SizeLabel.hpp"

#include <format>

#include <hyprtoolkit/core/Backend.hpp>
#include <hyprtoolkit/element/Text.hpp>
#include <hyprtoolkit/palette/Palette.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

CSizeLabel::CSizeLabel(SP<IBackend> backend, SP<IElement> parent) : m_bar(backend, parent, CFloatingBar::DIRECTION_HORIZONTAL) {
    m_text = CTextBuilder::begin()
                 ->color([weak = WP<IBackend>{backend}] { return weak->getPalette()->m_colors.text; })
                 ->size({CDynamicSize::HT_SIZE_AUTO, CDynamicSize::HT_SIZE_AUTO, {1, 1}})
                 ->noEllipsize(true)
                 ->async(false)
                 ->commence();

    m_bar.add(m_text);
    m_bar.setClickThrough();
}

void CSizeLabel::setSize(const Vector2D& size) {
    m_text->setText(std::format("{:.0f}×{:.0f}", size.x, size.y));
}

CFloatingBar& CSizeLabel::bar() {
    return m_bar;
}
