cmake_minimum_required(VERSION 3.20)

# ---------------------------------------------------------------------------
# macOS architecture pinning
#
# On Apple Silicon, depending on how Cursor / the terminal / cmake itself
# was launched, the toolchain can silently emit x86_64 binaries that then
# run under Rosetta. This breaks the debugger arch detection and makes
# `libRosetta.dylib` show up in the loaded-modules list.
#
# We detect the actual *hardware* via `sysctl hw.optional.arm64` (which
# is a hardware feature flag, immune to the calling process's
# architecture — so it works even when `cmake` itself is an x86_64
# binary running under Rosetta, e.g. an Intel Homebrew install at
# /usr/local/bin/cmake). When we're on Apple Silicon, force the build
# to arm64 so it doesn't get translated.
# ---------------------------------------------------------------------------
if(APPLE AND NOT DEFINED CMAKE_OSX_ARCHITECTURES)
    execute_process(
        COMMAND sysctl -n hw.optional.arm64
        OUTPUT_VARIABLE _atelier_is_arm64_hw
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    if(_atelier_is_arm64_hw STREQUAL "1")
        set(_atelier_host_arch "arm64")
    else()
        set(_atelier_host_arch "x86_64")
    endif()
    set(CMAKE_OSX_ARCHITECTURES "${_atelier_host_arch}"
        CACHE STRING "Build architectures for macOS" FORCE)
    message(STATUS
        "Atelier: pinning CMAKE_OSX_ARCHITECTURES to host hardware '${_atelier_host_arch}'")
endif()

project(atelier
    VERSION     0.1.0
    DESCRIPTION "Atelier — C++ image manipulation application bootstrap"
    LANGUAGES   CXX
)

# ---------------------------------------------------------------------------
# Project-wide options
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD          20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "RelWithDebInfo" CACHE STRING "Build type" FORCE)
endif()

option(ATELIER_CONSOLE_BUILD      "Build a console-only variant (no GUI bootstrap)" OFF)
option(ATELIER_ENABLE_WARNINGS    "Enable a strong baseline of compiler warnings"   ON)
option(ATELIER_WARNINGS_AS_ERRORS "Treat warnings as errors"                        OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

# ---------------------------------------------------------------------------
# Third-party dependencies (CLI11, header-only argument parser)
# ---------------------------------------------------------------------------
include(FetchContent)

FetchContent_Declare(
    cli11
    GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
    GIT_TAG        v2.4.2
)
FetchContent_MakeAvailable(cli11)

# ---------------------------------------------------------------------------
# Compile flags
# ---------------------------------------------------------------------------
add_library(atelier_warnings INTERFACE)

if(ATELIER_ENABLE_WARNINGS)
    if(MSVC)
        target_compile_options(atelier_warnings INTERFACE /W4 /permissive-)
        if(ATELIER_WARNINGS_AS_ERRORS)
            target_compile_options(atelier_warnings INTERFACE /WX)
        endif()
    else()
        target_compile_options(atelier_warnings INTERFACE
            -Wall -Wextra -Wpedantic
            -Wshadow -Wnon-virtual-dtor -Wold-style-cast
            -Wcast-align -Wunused -Woverloaded-virtual
            -Wconversion -Wsign-conversion -Wnull-dereference
            -Wdouble-promotion -Wformat=2
        )
        if(ATELIER_WARNINGS_AS_ERRORS)
            target_compile_options(atelier_warnings INTERFACE -Werror)
        endif()
    endif()
endif()

# ---------------------------------------------------------------------------
# Subdirectories
# ---------------------------------------------------------------------------
add_subdirectory(app)
