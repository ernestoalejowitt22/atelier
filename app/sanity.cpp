// SPDX-License-Identifier: GPL-3.0-or-later

#include "sanity.hpp"

#include <clocale>
#include <filesystem>
#include <sstream>

namespace atelier {

std::optional<std::string> Sanity::check_early() {
    if (std::setlocale(LC_ALL, "") == nullptr) {
        return std::string{"failed to initialise locale"};
    }

    // Verify temp directory is reachable - otherwise the rest of
    // bootstrap (lock files, scratch storage) will fail later.
    std::error_code ec;
    auto tmp = std::filesystem::temp_directory_path(ec);
    if (ec || !std::filesystem::is_directory(tmp, ec)) {
        std::ostringstream oss;
        oss << "temp directory unavailable: "
            << (ec ? ec.message() : "not a directory");
        return oss.str();
    }

    return std::nullopt;
}

}  // namespace atelier
