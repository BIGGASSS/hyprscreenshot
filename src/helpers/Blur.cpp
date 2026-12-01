#include "Blur.hpp"
#include "Memory.hpp"

#include <cmath>

static void boxBlurHorizontal(const Blur::SMask& from, Blur::SMask& to, size_t radius) {
    const float NORM = 1.F / sc<float>((radius * 2) + 1);

    for (size_t y = 0; y < from.height; ++y) {
        const auto ROW = from.data.begin() + sc<ptrdiff_t>(y * from.width);
        const auto OUT = to.data.begin() + sc<ptrdiff_t>(y * from.width);
        double     sum = 0;

        for (size_t x = 0; x < from.width + radius; ++x) {
            if (x < from.width)
                sum += ROW[x];
            if (x > radius * 2)
                sum -= ROW[x - (radius * 2) - 1];
            if (x >= radius)
                OUT[x - radius] = sc<float>(sum) * NORM;
        }
    }
}

// whole rows at once, going down columns is slow
static void boxBlurVertical(const Blur::SMask& from, Blur::SMask& to, size_t radius) {
    const float         NORM = 1.F / sc<float>((radius * 2) + 1);
    std::vector<double> sums(from.width);

    const auto          ROW = [&](size_t y) { return from.data.begin() + sc<ptrdiff_t>(y * from.width); };

    for (size_t y = 0; y < from.height + radius; ++y) {
        for (size_t x = 0; y < from.height && x < from.width; ++x) {
            sums[x] += ROW(y)[x];
        }

        for (size_t x = 0; y > radius * 2 && x < from.width; ++x) {
            sums[x] -= ROW(y - (radius * 2) - 1)[x];
        }

        if (y < radius)
            continue;

        const auto OUT = to.data.begin() + sc<ptrdiff_t>((y - radius) * from.width);
        for (size_t x = 0; x < from.width; ++x) {
            OUT[x] = sc<float>(sums[x]) * NORM;
        }
    }
}

// a few box blurs are very close to a gaussian one
void Blur::gaussian(SMask& mask, double sigma) {
    constexpr int PASSES = 3;

    // https://www.peterkovesi.com/papers/FastGaussianSmoothing.pdf
    const double IDEAL   = std::sqrt((12 * sigma * sigma / PASSES) + 1);
    const int    SMALLER = ((sc<int>(IDEAL) - 1) / 2 * 2) + 1;
    const double SMALL   = std::round(((12 * sigma * sigma) - (PASSES * SMALLER * SMALLER) - (4 * PASSES * SMALLER) - (3 * PASSES)) / ((-4 * SMALLER) - 4));

    SMask        temp = {.width = mask.width, .height = mask.height, .data = std::vector<float>(mask.data.size())};

    for (int i = 0; i < PASSES; ++i) {
        const size_t RADIUS = (i < SMALL ? SMALLER : SMALLER + 2) / 2;
        boxBlurHorizontal(mask, temp, RADIUS);
        boxBlurVertical(temp, mask, RADIUS);
    }
}
