// SPDX-License-Identifier: GPL-3.0-or-later
//
// Early sanity checks.
//
// Validates that
// required runtime libraries / locales / filesystem assumptions
// are met before the application proceeds.

#pragma once

#include <optional>
#include <string>

namespace atelier {

class Sanity {
public:
    // Returns nullopt on success, or a human-readable error message
    // describing why the check failed.
    [[nodiscard]] static std::optional<std::string> check_early();
};

}  // namespace atelier
