// SPDX-License-Identifier: GPL-3.0-or-later
//
// Internationalisation initialisation.
//
// Locale / gettext-style initialization for the UI.

#pragma once

#include <string_view>

namespace atelier::i18n {

// Initialise the locale according to environment variables. May be
// called more than once; the second call applies an explicit user
// language override loaded from atelierrc.
void init(std::string_view language = {}, bool verbose = false);

}  // namespace atelier::i18n
