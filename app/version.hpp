// SPDX-License-Identifier: GPL-3.0-or-later
//
// Version and license information.
//
// Version banner and license text for --version / --license.

#pragma once

#include <string_view>

namespace atelier {

class Version {
public:
    static constexpr std::string_view name        = "atelier";
    static constexpr std::string_view full_name   = "Atelier — a C++ image manipulation workshop";
    static constexpr std::string_view version     = "0.1.0";
    static constexpr std::string_view copyright   = "Copyright (c) 2026 Atelier authors";

    // Print version banner to stdout.
    static void show(bool verbose);

    // Returns the SPDX-style short license notice.
    static std::string_view license_text();
};

}  // namespace atelier
