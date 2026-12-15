#include "ll/api/thread/GlobalThreadPauser.h"

namespace ll::thread {

// The Android PreLoader hook ABI does not currently expose a safe global
// thread suspend/resume facility. Hook_android.cpp therefore reports that
// thread suspension is unavailable and does not construct this guard.
// Keep the type's symbols defined so generic hook-registration code links.

GlobalThreadPauser::GlobalThreadPauser() = default;
GlobalThreadPauser::~GlobalThreadPauser() = default;

} // namespace ll::thread
