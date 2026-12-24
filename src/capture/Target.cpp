#include "Target.hpp"

#include "../helpers/Bounds.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cstddef>
#include <format>

#include <hyprtoolkit/core/Output.hpp>

using namespace Hyprtoolkit;
using namespace Hyprutils::Math;

std::expected<CBox, std::string> STarget::parseRegion(std::string_view str) {
    constexpr std::array<std::string_view, 4> SEPARATORS = {",", " ", "x", ""};

    const auto                                INVALID = std::unexpected(std::format("\"{}\" is not a region like \"10,20 300x400\"", str));
    std::array<int, SEPARATORS.size()>        numbers = {};

    for (size_t i = 0; i < numbers.size(); ++i) {
        const auto [ptr, err] = std::from_chars(str.data(), str.data() + str.size(), numbers[i]);
        if (err != std::errc{})
            return INVALID;

        str.remove_prefix(ptr - str.data());
        if (!str.starts_with(SEPARATORS[i]))
            return INVALID;

        str.remove_prefix(SEPARATORS[i].size());
    }

    const auto [X, Y, W, H] = numbers;

    if (!str.empty() || W <= 0 || H <= 0)
        return INVALID;

    return CBox{sc<double>(X), sc<double>(Y), sc<double>(W), sc<double>(H)};
}

std::expected<std::vector<SP<IOutput>>, std::string> STarget::outputsFor(const std::vector<SP<IOutput>>& outputs, const std::vector<std::string>& sleeping) const {
    std::vector<SP<IOutput>> selected;

    for (const auto& o : outputs) {
        if (monitor && o->port() != *monitor)
            continue;

        if (region && o->logicalBox().intersection(*region).empty())
            continue;

        // --all covers awake outputs. Never silently crop an explicit target.
        if (std::ranges::contains(sleeping, o->port())) {
            if (monitor || region)
                return std::unexpected(std::format("{} is powered off", o->port()));

            continue;
        }

        selected.emplace_back(o);
    }

    return selected;
}

std::expected<CBox, std::string> STarget::boxFor(const std::vector<SP<IOutput>>& outputs, const std::vector<SCapture>& captures, const std::vector<std::string>& sleeping) const {
    const auto SELECTED = outputsFor(outputs, sleeping);
    if (!SELECTED)
        return std::unexpected(SELECTED.error());

    std::vector<CBox> boxes;
    for (const auto& o : *SELECTED) {
        const auto CAPTURE = std::ranges::find(captures, o, &SCapture::output);
        if (CAPTURE == captures.end())
            return std::unexpected(std::format("couldn't capture {}", o->port()));

        boxes.emplace_back(CAPTURE->box);
    }

    if (!boxes.empty())
        return region.value_or(boundsOf(boxes));

    return std::unexpected(monitor ? std::format("there is no monitor {}", *monitor) : "it's not on any monitor");
}
