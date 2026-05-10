// SPDX-License-Identifier: GPL-3.0-or-later

#include "version.hpp"

#include <iostream>

namespace atelier {

void Version::show(bool verbose) {
    std::cout << name << " " << version << " - " << full_name << "\n"
              << copyright << "\n";
    if (verbose) {
        std::cout << "Built with " <<
#if defined(__clang__)
            "clang " << __clang_major__ << "." << __clang_minor__
#elif defined(__GNUC__)
            "gcc " << __GNUC__ << "." << __GNUC_MINOR__
#elif defined(_MSC_VER)
            "MSVC " << _MSC_VER
#else
            "unknown compiler"
#endif
            << " (C++ standard " << __cplusplus << ")\n";
    }
}

std::string_view Version::license_text() {
    return
        "This program is free software: you can redistribute it and/or modify\n"
        "it under the terms of the GNU General Public License as published by\n"
        "the Free Software Foundation, either version 3 of the License, or\n"
        "(at your option) any later version.\n"
        "\n"
        "This program is distributed in the hope that it will be useful,\n"
        "but WITHOUT ANY WARRANTY; without even the implied warranty of\n"
        "MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the\n"
        "GNU General Public License for more details.\n";
}

}  // namespace atelier
