// SPDX-License-Identifier: GPL-3.0-or-later
//
// GTK front-end bootstrap: optional libs hook, splash, main window, event loop.

#pragma once

#include <atelier/types.hpp>

#include <functional>

namespace atelier::gui {

// Register GTK-oriented library setup before argv is fully parsed.
void libs_init();

// Runs the GtkApplication loop: optional splash, phased startup status,
// main window, then batch commands / --quit handling.
[[nodiscard]] int run(const RuntimeOptions&          opts,
                      const std::function<int()>&     batch_fn,
                      int                             argc,
                      char**                          argv);

}  // namespace atelier::gui
