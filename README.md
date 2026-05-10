# Atelier

> *atelier* (n.) — an artist's or designer's studio or workroom.

A **C++20** application bootstrap for an image-manipulation workshop: command-line
parsing, signal handling, early configuration, single-instance handling, optional
GTK shell, and platform glue. Core libraries avoid hard dependency on GLib where
practical; GTK is linked only when building with GUI support.

> **Status:** scaffolding. The bootstrap pipeline is complete; the GUI shell and
> image engine are intentionally future work.

## Why?

Portable desktop launchers bundle a lot of cross-cutting concerns (Linux, macOS
bundles, Windows console/subsystem, libc tuning, locale). Reimplementing that
structure in modern C++ lets you:

- rely on `std::filesystem`, `std::optional`, RAII, and strong enums;
- split options, signals, config, singleton coordination, and sanity checks into
  small units that are easier to test;
- keep a compact base for experimenting with different UI or imaging backends.

## Build

Requirements:

- A C++20 compiler (GCC ≥ 11, Clang ≥ 14, MSVC ≥ 19.30).
- CMake ≥ 3.20.
- An internet connection on first configure (CMake's `FetchContent`
  pulls in [CLI11](https://github.com/CLIUtils/CLI11)).

Optional: **GTK 4** via pkg-config (`gtk4`) enables the graphical bootstrap. If
GTK is missing, configure still succeeds and the binary runs head-only unless you
pass `--no-interface`.

```bash
cmake -S . -B build
cmake --build build -j
./build/bin/atelier --help
```

Console-only variant (no GUI sources; useful for CI):

```bash
cmake -S . -B build -DATELIER_CONSOLE_BUILD=ON
cmake --build build -j
```

## CLI

```
$ atelier --help
atelier — a C++ image manipulation workshop
Usage: atelier [OPTIONS] [files...]

Positionals:
  files <file>                [FILE|URI...]

Options:
  -h,--help                   Show this help message and exit
  --license                   Show license information and exit
  --verbose                   Be more verbose
  -n,--new-instance           Start a new atelier instance
  -a,--as-new                 Open images as new
  -i,--no-interface           Run without a user interface
  -d,--no-data                Do not load brushes, gradients, patterns, ...
  -f,--no-fonts               Do not load any fonts
  -s,--no-splash              Do not show a splash screen
  --no-shm                    Do not use shared memory
  --no-cpu-accel              Do not use special CPU acceleration
  --quit                      Quit immediately after performing requested actions
  -c,--console-messages       Send messages to console instead of using a dialog
  --debug-handlers            Enable non-fatal debugging signal handlers
  --show-playground           Show a preferences page with experimental features
  --show-debug-menu           Show an image submenu with debug actions
  --session <name>            Use an alternate sessionrc file
  -g,--user-rc <filename>     Use an alternate user atelierrc file
  --system-rc <filename>      Use an alternate system atelierrc file
  -b,--batch <command>        Batch command to run (can be used multiple times)
  --batch-interpreter <proc>  The procedure to process batch commands with
  --stack-trace-mode <mode>   Debug in case of a crash (never|query|always)
  --pdb-compat-mode <mode>    PDB compatibility mode (off|on|warn)
```

## Layout

```
atelier/
├── CMakeLists.txt          # top-level: deps, warnings, options
├── app/
│   ├── CMakeLists.txt
│   ├── main.cpp            # entry point
│   ├── application.{hpp,cpp}
│   ├── options.{hpp,cpp}   # CLI11-based parser
│   ├── version.{hpp,cpp}     # --version / --license output
│   ├── signals.{hpp,cpp}   # fatal signals + backtrace hook
│   ├── early_config.{hpp,cpp} # atelierrc pre-load (locale)
│   ├── unique_instance.{hpp,cpp}
│   ├── sanity.{hpp,cpp}
│   ├── log.{hpp,cpp}
│   ├── i18n.{hpp,cpp}
│   ├── gui/                  # optional GTK shell (when ATELIER_HAVE_GUI)
│   └── platform/
│       ├── platform.hpp
│       ├── platform_macos.cpp
│       ├── platform_windows.cpp
│       └── platform_linux.cpp
└── include/atelier/types.hpp  # RuntimeOptions, enums (public API)
```

## License

GPL-3.0-or-later. See the `LICENSE` file.
