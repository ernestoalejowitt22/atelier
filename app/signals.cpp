// SPDX-License-Identifier: GPL-3.0-or-later

#include "signals.hpp"

#include "log.hpp"

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>

#if !defined(_WIN32)
#include <execinfo.h>
#include <unistd.h>
#endif

namespace atelier::signals {

namespace {

[[noreturn]] void fatal_handler(int signum) {
    const char* name = "UNKNOWN";
    switch (signum) {
        case SIGSEGV: name = "SIGSEGV"; break;
        case SIGABRT: name = "SIGABRT"; break;
        case SIGFPE:  name = "SIGFPE";  break;
        case SIGILL:  name = "SIGILL";  break;
#ifdef SIGBUS
        case SIGBUS:  name = "SIGBUS";  break;
#endif
        default: break;
    }

    // Use raw, async-signal-safe writes only.
    constexpr char prefix[] = "\natelier: fatal signal received: ";
    ::write(STDERR_FILENO, prefix, sizeof(prefix) - 1);
    ::write(STDERR_FILENO, name, std::strlen(name));
    ::write(STDERR_FILENO, "\n", 1);

#if !defined(_WIN32)
    void* frames[64];
    int   n = ::backtrace(frames, 64);
    ::backtrace_symbols_fd(frames, n, STDERR_FILENO);
#endif

    // Re-raise with default disposition so the OS can produce a core dump.
    std::signal(signum, SIG_DFL);
    std::raise(signum);
    std::_Exit(EXIT_FAILURE);
}

}  // namespace

std::optional<std::filesystem::path> install() {
    constexpr int handled[] = {
        SIGSEGV, SIGABRT, SIGFPE, SIGILL,
#ifdef SIGBUS
        SIGBUS,
#endif
    };

    for (int sig : handled) {
        std::signal(sig, fatal_handler);
    }

#if !defined(_WIN32)
    // Ignore SIGPIPE; we rely on EPIPE error returns instead.
    std::signal(SIGPIPE, SIG_IGN);
#endif

    log::debug("signal handlers installed");
    return std::nullopt;
}

void init_backtrace() {
    // Placeholder. A future implementation may set up symbol resolution
    // (e.g. via libunwind or DbgHelp on Windows).
    log::debug("backtrace subsystem initialised");
}

}  // namespace atelier::signals
