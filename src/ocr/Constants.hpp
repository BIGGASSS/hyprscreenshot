#pragma once

namespace OCR {
    // PSM_AUTO, anything else mixes up columns
    constexpr int PAGE_SEGMENTATION = 3;

    // otherwise it's guessed
    constexpr int DPI = 192;
}
