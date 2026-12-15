#include "ll/android/Log.hpp"
#include "ll/core/io/Output.h"

#include <string_view>

namespace ll::io {

void defaultOutputImpl(std::string_view message) {
    // LeviLamina's console output is routed to Android logcat on Android.
    // Log messages stay visible through the system log even when the game
    // process has no usable stdout/stderr terminal.
    ll::android::writeLog(ll::android::LogLevel::Info, "LeviLamina", message);
}

} // namespace ll::io
