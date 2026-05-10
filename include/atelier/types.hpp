// SPDX-License-Identifier: GPL-3.0-or-later
//
// Core enums and runtime option aggregate for the Atelier launcher.
//
// This file declares the small set of types used to drive command-line
// options and runtime behaviour (stack-trace policy, PDB compatibility,
// configuration paths, etc.).

#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace atelier {

enum class StackTraceMode : std::uint8_t {
    Never,
    Query,
    Always,
};

enum class PdbCompatMode : std::uint8_t {
    Off,
    On,
    Warn,
};

enum class ConfigDumpFormat : std::uint8_t {
    None,
    UserRc,
    SystemRc,
    Manpage,
};

// Aggregate of every flag/value parsed from the command line.
struct RuntimeOptions {
    // Positional arguments (files / URIs to open at startup).
    std::vector<std::filesystem::path> filenames;

    // Alternate configuration files (user and system atelierrc).
    std::optional<std::filesystem::path> system_rc;
    std::optional<std::filesystem::path> user_rc;
    std::optional<std::string>           session_name;

    // Batch processing.
    std::optional<std::string>           batch_interpreter;
    std::vector<std::string>             batch_commands;

    // Behaviour flags.
    bool quit              = false;
    bool as_new            = false;
    bool no_interface      = false;
    bool no_data           = false;
    bool no_fonts          = false;
    bool no_splash         = false;
    bool be_verbose        = false;
    bool new_instance      = false;
    bool use_shm           = true;
    bool use_cpu_accel     = true;
    bool console_messages  = false;
    bool use_debug_handler = false;
    bool show_playground   = false;
    bool show_debug_menu   = false;

    StackTraceMode stack_trace_mode = StackTraceMode::Query;
    PdbCompatMode  pdb_compat_mode  = PdbCompatMode::Warn;
};

}  // namespace atelier
