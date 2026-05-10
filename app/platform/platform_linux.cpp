// SPDX-License-Identifier: GPL-3.0-or-later
//
// Linux / generic Unix platform glue.

#include "platform.hpp"

#if defined(__GLIBC__)
#include <malloc.h>
#endif

namespace atelier::platform {

void early_setup(int& /*argc*/, char**& /*argv*/) {
    // Nothing to do on Linux right now; the kernel + libc give us a
    // sane execution environment by default.
}

void tune_allocator() {
#if defined(__GLIBC__) && 0
    // Placeholder for libc tuning when enabled on this platform.
    constexpr int kTileWidth  = 64;
    constexpr int kTileHeight = 64;
    mallopt(M_MMAP_THRESHOLD, kTileWidth * kTileHeight);
#endif
}

void attach_console() {
    // No-op: stdio is already wired up.
}

void harden() {
    // No-op.
}

}  // namespace atelier::platform
