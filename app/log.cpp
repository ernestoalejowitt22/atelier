// SPDX-License-Identifier: GPL-3.0-or-later

#include "log.hpp"

#include <atomic>

namespace atelier::log {

namespace {
std::atomic<bool> g_verbose{false};
}

void init(bool verbose) {
    g_verbose.store(verbose, std::memory_order_relaxed);
}

bool verbose() {
    return g_verbose.load(std::memory_order_relaxed);
}

}  // namespace atelier::log
