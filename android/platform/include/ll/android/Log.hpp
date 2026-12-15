#pragma once

#include <string_view>

namespace ll::android {

enum class LogLevel {
    Verbose,
    Debug,
    Info,
    Warning,
    Error,
    Fatal,
};

// Writes to Android logcat. This is a platform utility only; it is not a
// replacement for LeviLamina's full logging subsystem.
void writeLog(
    LogLevel level,
    std::string_view tag,
    std::string_view message
) noexcept;

} // namespace ll::android
