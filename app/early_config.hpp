// SPDX-License-Identifier: GPL-3.0-or-later
//
// Early configuration loading.
//
// Load minimal settings before full startup. The point is to
// read just enough of the user's `atelierrc` to determine settings
// that must be applied before any other library has a chance to run
// initialisation code (notably: preferred UI language).

#pragma once

#include <atelier/types.hpp>

#include <filesystem>
#include <optional>
#include <string>

namespace atelier {

class EarlyConfig {
public:
    EarlyConfig(std::optional<std::filesystem::path> system_rc,
                std::optional<std::filesystem::path> user_rc,
                bool                                   verbose);

    // Apply early settings: locale, environment overrides, etc.
    void apply();

    // Resolved language, or empty if not configured.
    [[nodiscard]] const std::string& language() const noexcept { return language_; }

private:
    void load();

    std::optional<std::filesystem::path> system_rc_;
    std::optional<std::filesystem::path> user_rc_;
    bool                                  verbose_;
    std::string                           language_;
};

}  // namespace atelier
