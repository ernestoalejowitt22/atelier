// SPDX-License-Identifier: GPL-3.0-or-later
//
// Windows-specific platform glue.
// Win32 startup (DLL search-path
// tightening, SetProcessDEPPolicy, AppUserModelID, console attach).

#include "platform.hpp"

#include "../log.hpp"

#include <cstring>
#include <string>
#include <windows.h>
#include <io.h>

namespace atelier::platform {

namespace {

void set_app_user_model_id() {
    using SetIdFn = HRESULT(WINAPI*)(PCWSTR);
    HMODULE shell = GetModuleHandleW(L"shell32.dll");
    if (shell == nullptr) {
        return;
    }
    auto* fn = reinterpret_cast<SetIdFn>(
        GetProcAddress(shell, "SetCurrentProcessExplicitAppUserModelID"));
    if (fn != nullptr) {
        fn(L"atelier.AtelierApplication");
    }
}

void enable_dep() {
#ifndef _WIN64
    using DepFn = BOOL(WINAPI*)(DWORD);
    HMODULE k32 = GetModuleHandleW(L"kernel32.dll");
    if (k32 == nullptr) {
        return;
    }
    auto* fn = reinterpret_cast<DepFn>(
        GetProcAddress(k32, "SetProcessDEPPolicy"));
    if (fn != nullptr) {
        constexpr DWORD kEnable        = 0x00000001;
        constexpr DWORD kDisableAtlEmu = 0x00000002;
        fn(kEnable | kDisableAtlEmu);
    }
#endif
}

}  // namespace

void early_setup(int& /*argc*/, char**& /*argv*/) {
    SetDllDirectoryW(L"");
    enable_dep();
    set_app_user_model_id();
}

void tune_allocator() {}

void attach_console() {
    if (std::getenv("TERM") || std::getenv("SHELL")) {
        // Non-native shell: leave stdio alone.
        return;
    }
    if (AttachConsole(ATTACH_PARENT_PROCESS) == 0) {
        return;
    }
    FILE* dummy = nullptr;
    freopen_s(&dummy, "CONOUT$", "r+", stdout);
    freopen_s(&dummy, "CONOUT$", "r+", stderr);
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD  mode = 0;
    if (GetConsoleMode(hIn, &mode)) {
        SetConsoleMode(hIn, mode | ENABLE_PROCESSED_INPUT);
    }
}

void harden() {
    SetDllDirectoryW(L"");
    enable_dep();
}

}  // namespace atelier::platform
