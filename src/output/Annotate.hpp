#pragma once

#include <vector>

struct SStroke;

namespace Output {
    struct SComposition;

    // draws onto what's there, so not onto the gaps between outputs
    void annotate(SComposition& composition, const std::vector<SStroke>& strokes);
}
