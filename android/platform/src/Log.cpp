#include "ll/android/Log.hpp"

#include <android/log.h>

#include <string>

namespace ll::android {
namespace {

int toAndroidPriority(LogLevel level) noexcept {
    switch (level) {
    case LogLevel::Verbose:
        return ANDROID_LOG_VERBOSE;
    case LogLevel::Debug:
        return ANDROID_LOG_DEBUG;
    case LogLevel::Info:
        return ANDROID_LOG_INFO;
    case LogLevel::Warning:
        return ANDROID_LOG_WARN;
    case LogLevel::Error:
        return ANDROID_LOG_ERROR;
    case LogLevel::Fatal:
        return ANDROID_LOG_FATAL;
    }

    return ANDROID_LOG_DEFAULT;
}

} // namespace

void writeLog(
    LogLevel level,
    std::string_view tag,
    std::string_view message
) noexcept {
    try {
        std::string safeTag(tag.empty() ? "LeviLamina" : tag);
        // Android's historical log-tag limit is 23 bytes.
        if (safeTag.size() > 23) {
            safeTag.resize(23);
        }

        const std::string safeMessage(message);
        __android_log_write(
            toAndroidPriority(level),
            safeTag.c_str(),
            safeMessage.c_str()
        );
    } catch (...) {
        __android_log_write(
            ANDROID_LOG_ERROR,
            "LeviLamina",
            "Android log adapter failed to allocate its message."
        );
    }
}

} // namespace ll::android
