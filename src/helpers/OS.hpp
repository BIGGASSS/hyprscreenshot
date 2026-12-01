#pragma once

#include <string_view>

namespace OS {
    // a detached process can't tell us it doesn't exist
    bool inPath(std::string_view binary);
}
