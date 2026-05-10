// SPDX-License-Identifier: GPL-3.0-or-later
//
// Top-level Application object.
//
// Owns long-lived subsystems and orchestrates startup and shutdown via RAII.

#pragma once

#include <atelier/types.hpp>

#include <filesystem>
#include <string>

namespace atelier {

class Application {
public:
    explicit Application(RuntimeOptions opts);
    ~Application();

    Application(const Application&)            = delete;
    Application& operator=(const Application&) = delete;

    // Initialise libraries that must be configured *before* the
    // option parser callbacks fire.
    static void libs_init(bool no_interface);

    // Run the application main loop. Returns the exit status to
    // propagate to the OS.
    [[nodiscard]] int run(const std::string& program_path,
                          int argc,
                          char** argv);

private:
    void init_subsystems();
    int  enter_main_loop(int argc, char** argv);
    int  run_batch();

    RuntimeOptions opts_;
};

}  // namespace atelier
