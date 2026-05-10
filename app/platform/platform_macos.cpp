// SPDX-License-Identifier: GPL-3.0-or-later
//
// macOS-specific platform glue.
// macOS bundle environment and related startup adjustments.

#include "platform.hpp"

#include "../log.hpp"

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <sys/resource.h>

namespace atelier::platform {

namespace {

void strip_macos_session_args(int& argc, char**& argv) {
    int newargc = 0;
    for (int i = 0; i < argc; ++i) {
        if (argv[i] == nullptr ||
            std::strncmp(argv[i], "-psn_", 5) != 0) {
            argv[newargc++] = argv[i];
        }
    }
    if (newargc < argc) {
        argv[newargc] = nullptr;
        argc          = newargc;
    }
}

void raise_open_file_limit() {
    rlimit limit{};
    limit.rlim_cur = 10000;
    limit.rlim_max = 10000;
    ::setrlimit(RLIMIT_NOFILE, &limit);
}

void configure_relocatable_env(const char* progname) {
    if (progname == nullptr || std::getenv("ATELIER_NO_WRAPPER") != nullptr) {
        return;
    }

    namespace fs = std::filesystem;
    std::error_code ec;
    fs::path resolved = fs::weakly_canonical(progname, ec);
    if (ec || resolved.empty()) {
        return;
    }
    fs::path bin_dir = resolved.parent_path();

    if (bin_dir.filename() == "MacOS") {
        log::debug("atelier started as macOS application");
    } else {
        log::debug("atelier started in build / prefix layout");
    }

    std::string current_path = std::getenv("PATH") ? std::getenv("PATH") : "";
    std::string new_path     = bin_dir.string();
    if (!current_path.empty()) {
        new_path += ":";
        new_path += current_path;
    }
    ::setenv("PATH", new_path.c_str(), 1);
}

}  // namespace

void early_setup(int& argc, char**& argv) {
    strip_macos_session_args(argc, argv);
    raise_open_file_limit();
    configure_relocatable_env(argc > 0 ? argv[0] : nullptr);
}

void tune_allocator() {
    // macOS has no glibc-style mallopt knobs.
}

void attach_console() {
    // No-op: stdout/stderr are already attached on macOS.
}

void harden() {
    // No-op: covered by SIP and code signing.
}

}  // namespace atelier::platform
