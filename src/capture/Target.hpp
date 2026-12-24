#pragma once

#include "Capturer.hpp"

#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include <hyprutils/math/Box.hpp>

// what to capture without asking. Everything if nothing is set
struct STarget {
    // in the layout of all outputs, logical
    std::optional<Hyprutils::Math::CBox> region;

    // the port of an output
    std::optional<std::string> monitor;

    // "x,y wxh", same as slurp
    static std::expected<Hyprutils::Math::CBox, std::string> parseRegion(std::string_view str);

    // Only request frames from awake outputs that are part of the target.
    std::expected<std::vector<SP<Hyprtoolkit::IOutput>>, std::string> outputsFor(const std::vector<SP<Hyprtoolkit::IOutput>>& outputs,
                                                                                 const std::vector<std::string>&              sleeping) const;

    // in the layout of all outputs. It's an error if any output that's a part of it wasn't captured
    std::expected<Hyprutils::Math::CBox, std::string> boxFor(const std::vector<SP<Hyprtoolkit::IOutput>>& outputs, const std::vector<SCapture>& captures,
                                                             const std::vector<std::string>& sleeping = {}) const;
};
