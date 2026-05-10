// SPDX-License-Identifier: GPL-3.0-or-later
//
// Single-instance handling.
//
// Single-instance guard and forwarding open requests. The implementation
// here uses a filesystem lock-file under the user's runtime directory
// so the project remains free of GUI dependencies.

#pragma once

#include <filesystem>
#include <span>
#include <string>
#include <vector>

namespace atelier {

class UniqueInstance {
public:
    UniqueInstance();
    ~UniqueInstance();

    UniqueInstance(const UniqueInstance&)            = delete;
    UniqueInstance& operator=(const UniqueInstance&) = delete;

    // Try to acquire the singleton lock. Returns true if this process
    // is now the sole live instance; false if another instance was
    // already running. In the latter case, callers should forward the
    // file list to that running instance via open_in_running_instance().
    [[nodiscard]] bool acquire();

    // Forward the requested files / batch commands to the existing
    // running instance. Returns true on success.
    [[nodiscard]] static bool open_in_running_instance(
        std::span<const std::filesystem::path> files,
        bool                                    as_new);

    [[nodiscard]] static bool batch_run(
        const std::string&              interpreter,
        std::span<const std::string>    commands);

private:
    std::filesystem::path lock_path_;
    int                   lock_fd_ = -1;
    bool                  acquired_ = false;
};

}  // namespace atelier
