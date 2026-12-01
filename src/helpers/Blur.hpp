#pragma once

#include <cstddef>
#include <vector>

namespace Blur {
    struct SMask {
        size_t             width = 0, height = 0;
        std::vector<float> data;
    };

    // what's outside is 0
    void gaussian(SMask& mask, double sigma);
}
