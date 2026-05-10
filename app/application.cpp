// SPDX-License-Identifier: GPL-3.0-or-later

#include "application.hpp"

#include "log.hpp"
#include "version.hpp"

#ifdef ATELIER_HAVE_GUI
#include "gui/gui.hpp"
#endif

#include <cstdlib>
#include <iostream>
#include <utility>

namespace atelier {

Application::Application(RuntimeOptions opts) : opts_(std::move(opts)) {
    init_subsystems();
}

Application::~Application() = default;

void Application::libs_init(bool no_interface) {
    log::debug("initialising libraries (no_interface=",
              (no_interface ? "true" : "false"), ")");
#ifdef ATELIER_HAVE_GUI
    if (!no_interface) {
        gui::libs_init();
    }
#else
    (void)no_interface;
#endif
}

void Application::init_subsystems() {
    log::debug("initialising application subsystems");

    if (opts_.no_data) {
        log::debug("--no-data: skipping resource loading");
    }
    if (opts_.no_fonts) {
        log::debug("--no-fonts: skipping font discovery");
    }
    if (opts_.no_splash) {
        log::debug("--no-splash: splash screen suppressed");
    }
    if (!opts_.use_cpu_accel) {
        log::debug("--no-cpu-accel: SIMD paths disabled");
    }
    if (!opts_.use_shm) {
        log::debug("--no-shm: shared memory transport disabled");
    }

    log::debug("stack-trace mode = ",
        (opts_.stack_trace_mode == StackTraceMode::Never  ? "never"  :
         opts_.stack_trace_mode == StackTraceMode::Query  ? "query"  :
                                                            "always"));
    log::debug("pdb-compat   mode = ",
        (opts_.pdb_compat_mode == PdbCompatMode::Off  ? "off"  :
         opts_.pdb_compat_mode == PdbCompatMode::On   ? "on"   :
                                                        "warn"));
}

int Application::run_batch() {
    if (opts_.batch_commands.empty()) {
        return EXIT_SUCCESS;
    }

    const std::string& interp = opts_.batch_interpreter
                                  ? *opts_.batch_interpreter
                                  : std::string{"<default>"};
    log::info("running ", opts_.batch_commands.size(),
              " batch command(s) using interpreter: ", interp);

    for (const auto& cmd : opts_.batch_commands) {
        std::cout << "batch: " << cmd << "\n";
    }
    return EXIT_SUCCESS;
}

int Application::enter_main_loop(int argc, char** argv) {
#ifndef ATELIER_HAVE_GUI
    (void)argc;
    (void)argv;
#endif
#ifdef ATELIER_HAVE_GUI
    if (!opts_.no_interface) {
        if (!opts_.filenames.empty()) {
            log::info("opening ", opts_.filenames.size(), " file(s)",
                     (opts_.as_new ? " as new" : ""));
        }
        return gui::run(opts_,
                        [this]() { return run_batch(); },
                        argc,
                        argv);
    }
#else
    if (!opts_.no_interface) {
        log::info("GTK4 was not available at build time; "
                  "run with --no-interface or install gtk4 and rebuild");
    }
#endif

    if (opts_.no_interface) {
        log::info("running in headless mode");
    }

    if (!opts_.filenames.empty()) {
        log::info("opening ", opts_.filenames.size(), " file(s)",
                 (opts_.as_new ? " as new" : ""));
        for (const auto& f : opts_.filenames) {
            std::cout << "open: " << f.string() << "\n";
        }
    }

    int rc = run_batch();
    if (rc != EXIT_SUCCESS) {
        return rc;
    }

    if (opts_.quit) {
        log::debug("--quit: exiting after requested actions");
        return EXIT_SUCCESS;
    }

    if (opts_.no_interface) {
        return EXIT_SUCCESS;
    }

    return EXIT_SUCCESS;
}

int Application::run(const std::string& program_path, int argc, char** argv) {
    log::info(Version::name, " ", Version::version,
             " starting (", program_path, ")");

    int rc = enter_main_loop(argc, argv);

    log::debug("shutdown complete (rc=", rc, ")");
    return rc;
}

}  // namespace atelier
