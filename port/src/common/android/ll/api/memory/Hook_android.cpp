#include "ll/api/memory/Hook.h"

#include "pl/memory/Hook.hpp"

namespace ll::memory {

bool shouldHookSuspendThreads() {
    // PreLoader Android does not expose a process-wide thread pauser.
    // Do not claim that suspendThreads is honored on this platform.
    return false;
}

int hook(
    FuncPtr target,
    FuncPtr detour,
    FuncPtr* originalFunc,
    HookPriority priority,
    bool suspendThreads
) {
    (void)suspendThreads;
    if (!target || !detour || !originalFunc) {
        return -1;
    }

    return ::pl::memory::hook(
        target,
        detour,
        originalFunc,
        static_cast<::pl::memory::HookPriority>(priority)
    );
}

int hookEx(
    FuncPtr target,
    FuncPtr detour,
    FuncPtr* originalFunc,
    HookPriority priority,
    RegisterSaveOptions options,
    bool suspendThreads
) {
    // PreLoader Android's public Hook API does not expose x64 register-save
    // options. The neutral option maps to its ordinary ARM64 hook; all
    // non-neutral requests fail rather than silently changing semantics.
    if (options != SaveNone) {
        return -1;
    }
    return hook(target, detour, originalFunc, priority, suspendThreads);
}

bool unhook(FuncPtr target, FuncPtr detour, bool suspendThreads) {
    (void)suspendThreads;
    if (!target || !detour) {
        return false;
    }
    return ::pl::memory::unhook(target, detour);
}

bool hookOptions(FuncPtr, RegisterSaveOptions, bool, bool) {
    // Register-save options are not part of the Android PreLoader ABI.
    return false;
}

} // namespace ll::memory
