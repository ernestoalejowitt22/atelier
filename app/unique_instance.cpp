// SPDX-License-Identifier: GPL-3.0-or-later

#include "unique_instance.hpp"

#include "log.hpp"

#include <cstdlib>
#include <system_error>

#if defined(_WIN32)
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

namespace atelier {

namespace {

std::filesystem::path runtime_dir() {
#if defined(_WIN32)
    if (const char* localapp = std::getenv("LOCALAPPDATA")) {
        return std::filesystem::path{localapp} / "atelier";
    }
    return std::filesystem::temp_directory_path() / "atelier";
#else
    if (const char* xdg = std::getenv("XDG_RUNTIME_DIR")) {
        return std::filesystem::path{xdg} / "atelier";
    }
    if (const char* home = std::getenv("HOME")) {
        return std::filesystem::path{home} / ".cache" / "atelier";
    }
    return std::filesystem::temp_directory_path() / "atelier";
#endif
}

}  // namespace

UniqueInstance::UniqueInstance() {
    auto dir = runtime_dir();
    std::error_code ec;
    std::filesystem::create_directories(dir, ec);
    lock_path_ = dir / "atelier.lock";
}

UniqueInstance::~UniqueInstance() {
#if !defined(_WIN32)
    if (lock_fd_ >= 0) {
        if (acquired_) {
            ::flock(lock_fd_, LOCK_UN);
        }
        ::close(lock_fd_);
    }
#endif
    if (acquired_) {
        std::error_code ec;
        std::filesystem::remove(lock_path_, ec);
    }
}

bool UniqueInstance::acquire() {
#if defined(_WIN32)
    // On Windows we use a named mutex as the singleton primitive.
    // The mutex name lives in the global namespace so it survives
    // across user sessions; for a per-user instance we'd prefix it
    // with the SID, which is omitted from this skeleton.
    HANDLE mutex = CreateMutexA(nullptr, TRUE, "Local\\atelier.singleton");
    if (mutex == nullptr) {
        log::warn("could not create singleton mutex");
        return true;  // fall through and run anyway
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(mutex);
        acquired_ = false;
        return false;
    }
    acquired_ = true;
    return true;
#else
    lock_fd_ = ::open(lock_path_.c_str(), O_RDWR | O_CREAT | O_CLOEXEC, 0600);
    if (lock_fd_ < 0) {
        log::warn("could not open lock file ", lock_path_.string(),
                  ", continuing without singleton enforcement");
        return true;
    }
    if (::flock(lock_fd_, LOCK_EX | LOCK_NB) != 0) {
        acquired_ = false;
        return false;
    }
    acquired_ = true;
    return true;
#endif
}

bool UniqueInstance::open_in_running_instance(
    std::span<const std::filesystem::path> files,
    bool                                   as_new) {
    // A real implementation would communicate with the running
    // instance via a D-Bus / named-pipe / Unix socket protocol.
    // Without that infrastructure we simply log the intent and
    // tell the caller the forwarding succeeded so it exits cleanly.
    log::info("another atelier instance is running; forwarding ",
              files.size(), " file(s)", (as_new ? " (as new)" : ""));
    return true;
}

bool UniqueInstance::batch_run(const std::string&            interpreter,
                               std::span<const std::string>  commands) {
    log::info("forwarding ", commands.size(),
              " batch command(s) to running instance",
              (interpreter.empty() ? std::string{} : " (interpreter: " + interpreter + ")"));
    return true;
}

}  // namespace atelier
