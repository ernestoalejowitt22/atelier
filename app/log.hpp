// SPDX-License-Identifier: GPL-3.0-or-later
//
// Minimal logging facade.
//
// Small verbose-aware logging facade for startup and diagnostics.
// macros. Output goes to stderr; severity is filtered through a
// global verbosity flag set by `--verbose`.

#pragma once

#include <iostream>
#include <mutex>
#include <string_view>

namespace atelier::log {

void init(bool verbose);

[[nodiscard]] bool verbose();

namespace detail {

inline std::mutex& sink_mutex() {
    static std::mutex m;
    return m;
}

template <typename... Args>
void emit(std::string_view level, Args&&... args) {
    std::scoped_lock guard(sink_mutex());
    std::cerr << "[atelier] " << level << ": ";
    (std::cerr << ... << args);
    std::cerr << "\n";
}

}  // namespace detail

template <typename... Args>
void debug(Args&&... args) {
    if (verbose()) {
        detail::emit("debug", std::forward<Args>(args)...);
    }
}

template <typename... Args>
void info(Args&&... args) {
    detail::emit("info", std::forward<Args>(args)...);
}

template <typename... Args>
void warn(Args&&... args) {
    detail::emit("warn", std::forward<Args>(args)...);
}

template <typename... Args>
void error(Args&&... args) {
    detail::emit("error", std::forward<Args>(args)...);
}

}  // namespace atelier::log
