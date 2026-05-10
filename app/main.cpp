// SPDX-License-Identifier: GPL-3.0-or-later
//
// atelier - C++ Image Manipulation Program
//
// Application entry point: platform glue, signal handlers, command-line
// parsing, early configuration, sanity checks, single-instance handling,
// and dispatch into Application::run().

#include "application.hpp"
#include "early_config.hpp"
#include "log.hpp"
#include "options.hpp"
#include "platform/platform.hpp"
#include "sanity.hpp"
#include "signals.hpp"
#include "unique_instance.hpp"
#include "version.hpp"

#include <atelier/types.hpp>

#include <cstdlib>
#include <iostream>
#include <span>

namespace {

[[noreturn]] void abort_with(bool no_interface, const std::string& message) {
    std::cerr << "atelier: aborted: " << message << "\n";
    if (!no_interface) {
        // A real implementation would display a graphical error
        // dialog here. The console fallback is fine for now.
    }
    std::exit(EXIT_FAILURE);
}

}  // namespace

int main(int argc, char** argv) {
    using namespace atelier;

    // ------------------------------------------------------------------
    // 1. Platform-specific preamble (bundle paths, Win32 console, …).
    // ------------------------------------------------------------------
    platform::attach_console();
    platform::early_setup(argc, argv);
    platform::harden();

    // ------------------------------------------------------------------
    // 2. Backtrace + signal handlers must come before anything that
    //    can crash.
    // ------------------------------------------------------------------
    signals::init_backtrace();
    signals::install();

    // ------------------------------------------------------------------
    // 3. Allocator tuning, environment init.
    // ------------------------------------------------------------------
    platform::tune_allocator();

    // ------------------------------------------------------------------
    // 4. Pre-scan argv: --verbose / --no-interface / --version need to
    //    take effect before anything heavy runs.
    // ------------------------------------------------------------------
    bool be_verbose   = false;
    bool no_interface = false;
    bool wants_version = false;
    OptionsParser::prescan(std::span<char* const>(argv, static_cast<std::size_t>(argc)),
                           be_verbose, no_interface, wants_version);
    log::init(be_verbose);

    if (wants_version) {
        Version::show(be_verbose);
        return EXIT_SUCCESS;
    }

#ifdef ATELIER_CONSOLE_COMPILATION
    no_interface = true;
#endif

    // ------------------------------------------------------------------
    // 5. Library init that must run before option callbacks fire.
    // ------------------------------------------------------------------
    Application::libs_init(no_interface);

    // ------------------------------------------------------------------
    // 6. Full command-line parse.
    // ------------------------------------------------------------------
    OptionsParser parser;
    int           early_exit = EXIT_SUCCESS;
    auto          maybe_opts = parser.parse(argc, argv, early_exit);
    if (!maybe_opts) {
        return early_exit;
    }
    RuntimeOptions opts = std::move(*maybe_opts);
    log::init(opts.be_verbose);  // user-supplied verbosity may be richer

    // ------------------------------------------------------------------
    // 7. Apply early configuration from atelierrc (locale, etc).
    // ------------------------------------------------------------------
    EarlyConfig early(opts.system_rc, opts.user_rc, opts.be_verbose);
    early.apply();

    // ------------------------------------------------------------------
    // 8. Single-instance handling.
    // ------------------------------------------------------------------
    UniqueInstance unique;
    if (!opts.new_instance) {
        if (!unique.acquire()) {
            if (opts.be_verbose) {
                std::cout << "Another atelier instance is already running.\n";
            }
            bool ok = UniqueInstance::open_in_running_instance(
                opts.filenames, opts.as_new);
            if (!opts.batch_commands.empty()) {
                ok = ok && UniqueInstance::batch_run(
                    opts.batch_interpreter.value_or(std::string{}),
                    opts.batch_commands);
            }
            return ok ? EXIT_SUCCESS : EXIT_FAILURE;
        }
    }

    // ------------------------------------------------------------------
    // 9. Sanity checks.
    // ------------------------------------------------------------------
    if (auto err = Sanity::check_early(); err) {
        abort_with(opts.no_interface, *err);
    }

    // ------------------------------------------------------------------
    // 10. Hand off to the application object.
    // ------------------------------------------------------------------
    Application app(std::move(opts));
    return app.run(argv[0] ? argv[0] : "", argc, argv);
}
