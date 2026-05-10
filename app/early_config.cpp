// SPDX-License-Identifier: GPL-3.0-or-later

#include "early_config.hpp"

#include "i18n.hpp"
#include "log.hpp"

#include <fstream>
#include <sstream>
#include <string>
#include <utility>

namespace atelier {

EarlyConfig::EarlyConfig(std::optional<std::filesystem::path> system_rc,
                         std::optional<std::filesystem::path> user_rc,
                         bool                                   verbose)
    : system_rc_(std::move(system_rc)),
      user_rc_(std::move(user_rc)),
      verbose_(verbose) {}

namespace {

// Tiny `key = value` parser. Full configs may use richer syntax; this stub
// recognises a single `(language "xx")` line as
// well as the simpler `language = xx` form to keep the bootstrap
// useful without dragging in a full config parser.
std::string read_language(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in) {
        return {};
    }
    for (std::string line; std::getline(in, line); ) {
        const auto pos = line.find("language");
        if (pos == std::string::npos) {
            continue;
        }
        // Skip past key + any quotes / whitespace / '=' / '('.
        std::string remainder = line.substr(pos + std::string_view{"language"}.size());
        std::string value;
        for (char c : remainder) {
            if (c == '"' || c == '(' || c == ')' || c == '=' || std::isspace(static_cast<unsigned char>(c))) {
                if (!value.empty()) break;
                continue;
            }
            value += c;
        }
        if (!value.empty()) {
            return value;
        }
    }
    return {};
}

}  // namespace

void EarlyConfig::load() {
    language_.clear();

    if (user_rc_) {
        if (verbose_) {
            log::info("reading user atelierrc: ", user_rc_->string());
        }
        language_ = read_language(*user_rc_);
    }
    if (language_.empty() && system_rc_) {
        if (verbose_) {
            log::info("reading system atelierrc: ", system_rc_->string());
        }
        language_ = read_language(*system_rc_);
    }
}

void EarlyConfig::apply() {
    load();

    // Language must be applied before any other context is created.
    i18n::init(language_, verbose_);
}

}  // namespace atelier
