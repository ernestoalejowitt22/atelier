// SPDX-License-Identifier: GPL-3.0-or-later

#include "options.hpp"

#include "version.hpp"

#include <CLI/CLI.hpp>

#include <cstring>
#include <iostream>
#include <stdexcept>

namespace atelier {

OptionsParser::OptionsParser() = default;

StackTraceMode OptionsParser::parse_stack_trace_mode(const std::string& value) {
    if (value == "never")  return StackTraceMode::Never;
    if (value == "query")  return StackTraceMode::Query;
    if (value == "always") return StackTraceMode::Always;
    throw CLI::ValidationError(
        "stack-trace-mode", "must be one of: never, query, always");
}

PdbCompatMode OptionsParser::parse_pdb_compat_mode(const std::string& value) {
    if (value == "off")  return PdbCompatMode::Off;
    if (value == "on")   return PdbCompatMode::On;
    if (value == "warn") return PdbCompatMode::Warn;
    throw CLI::ValidationError(
        "pdb-compat-mode", "must be one of: off, on, warn");
}

void OptionsParser::prescan(std::span<char* const> argv,
                            bool&                   be_verbose,
                            bool&                   no_interface,
                            bool&                   wants_version) {
    for (std::size_t i = 1; i < argv.size(); ++i) {
        const char* arg = argv[i];
        if (arg == nullptr || arg[0] != '-') {
            continue;
        }
        if (std::strcmp(arg, "--verbose") == 0) {
            be_verbose = true;
        } else if (std::strcmp(arg, "--no-interface") == 0 ||
                   std::strcmp(arg, "-i") == 0) {
            no_interface = true;
        } else if (std::strcmp(arg, "--version") == 0 ||
                   std::strcmp(arg, "-v") == 0) {
            wants_version = true;
        }
    }
}

std::optional<RuntimeOptions> OptionsParser::parse(int    argc,
                                                   char** argv,
                                                   int&   exit_code) {
    RuntimeOptions opts;

    CLI::App app{"atelier — a C++ image manipulation workshop"};
    app.set_help_flag("-h,--help", "Show this help message and exit");

    bool show_license = false;
    std::string stack_trace_value;
    std::string pdb_compat_value;
    std::vector<std::string> filenames_raw;

    app.add_flag_callback("--license", [&] { show_license = true; },
                          "Show license information and exit");

    app.add_flag("--verbose",          opts.be_verbose,
                 "Be more verbose");
    app.add_flag("-n,--new-instance",  opts.new_instance,
                 "Start a new atelier instance");
    app.add_flag("-a,--as-new",        opts.as_new,
                 "Open images as new");
    app.add_flag("-i,--no-interface",  opts.no_interface,
                 "Run without a user interface");
    app.add_flag("-d,--no-data",       opts.no_data,
                 "Do not load brushes, gradients, patterns, ...");
    app.add_flag("-f,--no-fonts",      opts.no_fonts,
                 "Do not load any fonts");
    app.add_flag("-s,--no-splash",     opts.no_splash,
                 "Do not show a splash screen");
    app.add_flag("--no-shm",           "Do not use shared memory")
        ->each([&](const std::string&) { opts.use_shm = false; });
    app.add_flag("--no-cpu-accel",     "Do not use special CPU acceleration")
        ->each([&](const std::string&) { opts.use_cpu_accel = false; });
    app.add_flag("--quit",             opts.quit,
                 "Quit immediately after performing requested actions");
    app.add_flag("-c,--console-messages", opts.console_messages,
                 "Send messages to console instead of using a dialog");
    app.add_flag("--debug-handlers",   opts.use_debug_handler,
                 "Enable non-fatal debugging signal handlers");
    app.add_flag("--show-playground",  opts.show_playground,
                 "Show a preferences page with experimental features");
    app.add_flag("--show-debug-menu",  opts.show_debug_menu,
                 "Show an image submenu with debug actions");

    std::string session_value;
    auto* session_opt = app.add_option("--session", session_value,
                                       "Use an alternate sessionrc file");
    session_opt->type_name("<name>");

    std::string user_rc_value;
    auto* user_rc_opt = app.add_option("-g,--user-rc", user_rc_value,
                                       "Use an alternate user atelierrc file");
    user_rc_opt->type_name("<filename>")
              ->check(CLI::ExistingFile);

    std::string system_rc_value;
    auto* system_rc_opt = app.add_option("--system-rc", system_rc_value,
                                         "Use an alternate system atelierrc file");
    system_rc_opt->type_name("<filename>")
                ->check(CLI::ExistingFile);

    auto* batch_opt = app.add_option("-b,--batch", opts.batch_commands,
                                     "Batch command to run (can be used multiple times)");
    batch_opt->type_name("<command>")
             ->type_size(1)
             ->allow_extra_args(false);

    std::string batch_interpreter_value;
    auto* interpreter_opt = app.add_option("--batch-interpreter",
                                           batch_interpreter_value,
                                           "The procedure to process batch commands with");
    interpreter_opt->type_name("<proc>");

    app.add_option("--stack-trace-mode", stack_trace_value,
                   "Debug in case of a crash (never|query|always)")
        ->type_name("<mode>")
        ->check(CLI::IsMember({"never", "query", "always"}));

    app.add_option("--pdb-compat-mode", pdb_compat_value,
                   "PDB compatibility mode (off|on|warn)")
        ->type_name("<mode>")
        ->check(CLI::IsMember({"off", "on", "warn"}));

    app.add_option("files", filenames_raw, "[FILE|URI...]")
        ->type_name("<file>");

    try {
        app.parse(argc, argv);
    } catch (const CLI::CallForHelp& e) {
        exit_code = app.exit(e);
        return std::nullopt;
    } catch (const CLI::CallForAllHelp& e) {
        exit_code = app.exit(e);
        return std::nullopt;
    } catch (const CLI::ParseError& e) {
        exit_code = app.exit(e);
        return std::nullopt;
    }

    if (show_license) {
        Version::show(opts.be_verbose);
        std::cout << "\n" << Version::license_text() << "\n\n";
        exit_code = EXIT_SUCCESS;
        return std::nullopt;
    }

    if (!session_value.empty()) {
        opts.session_name = std::move(session_value);
    }
    if (!user_rc_value.empty()) {
        opts.user_rc = std::filesystem::path{user_rc_value};
    }
    if (!system_rc_value.empty()) {
        opts.system_rc = std::filesystem::path{system_rc_value};
    }
    if (!batch_interpreter_value.empty()) {
        opts.batch_interpreter = std::move(batch_interpreter_value);
    }
    if (!stack_trace_value.empty()) {
        opts.stack_trace_mode = parse_stack_trace_mode(stack_trace_value);
    }
    if (!pdb_compat_value.empty()) {
        opts.pdb_compat_mode = parse_pdb_compat_mode(pdb_compat_value);
    }

    opts.filenames.reserve(filenames_raw.size());
    for (auto& f : filenames_raw) {
        opts.filenames.emplace_back(std::move(f));
    }

    if (opts.no_interface) {
        opts.new_instance = true;
    }

    return opts;
}

}  // namespace atelier
