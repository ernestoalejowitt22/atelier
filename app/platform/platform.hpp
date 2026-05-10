// SPDX-License-Identifier: GPL-3.0-or-later
//
// Platform abstraction layer.
//
// Per-OS preamble: macOS bundle env
// fixups, Windows DLL search-path tightening, libc memory tuning,
// console attachment, etc.

#pragma once

namespace atelier::platform {

// Called once, *before* any other initialisation. May mutate
// argv (e.g. to strip macOS `-psn_*` session identifiers) or set
// process-global environment variables.
void early_setup(int& argc, char**& argv);

// Apply libc / allocator tuning.
void tune_allocator();

// Attach a console window to the process when launched as a
// subsystem:windows program. No-op on non-Windows platforms.
void attach_console();

// Reduce process surface area where possible (DLL search path,
// DEP, etc). No-op outside Windows.
void harden();

}  // namespace atelier::platform
