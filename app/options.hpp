// SPDX-License-Identifier: GPL-3.0-or-later
//
// Command-line option parsing.
//
// Command-line parsing built on CLI11 (compare with typical
// GOptionContext-style launchers).

#pragma once

#include <atelier/types.hpp>

#include <span>
#include <string>

namespace atelier {

class OptionsParser {
public:
    OptionsParser();

    // Parse argv. Returns the runtime options when parsing succeeds,
    // or std::nullopt when the program should exit (e.g. --help, --version).
    // `exit_code` is populated with the requested exit status in that case.
    [[nodiscard]] std::optional<RuntimeOptions> parse(int argc, char** argv, int& exit_code);

    // Pre-scan argv for early-effect flags (--verbose, --no-interface,
    // --version) before the full parse runs, mirroring the loop in main().
    static void prescan(std::span<char* const> argv,
                        bool&                   be_verbose,
                        bool&                   no_interface,
                        bool&                   wants_version);

private:
    static StackTraceMode parse_stack_trace_mode(const std::string& value);
    static PdbCompatMode  parse_pdb_compat_mode(const std::string& value);
};

}  // namespace atelier
