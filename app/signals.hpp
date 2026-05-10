// SPDX-License-Identifier: GPL-3.0-or-later
//
// Signal / fatal-error handler installation.
//
// POSIX signal handlers and optional backtrace capture in a small,
// self-contained form using POSIX <csignal> where possible.

#pragma once

#include <filesystem>
#include <optional>

namespace atelier::signals {

// Install handlers for SIGSEGV/SIGABRT/SIGFPE/SIGILL/SIGBUS that
// print a short banner before the process terminates. On supported
// platforms a backtrace will be appended to `backtrace_file`.
//
// Returns the file actually used for the backtrace, if any.
std::optional<std::filesystem::path> install();

// Initialise platform-specific backtrace machinery. No-op on most
// targets; on Windows it registers a SetUnhandledExceptionFilter.
void init_backtrace();

}  // namespace atelier::signals
