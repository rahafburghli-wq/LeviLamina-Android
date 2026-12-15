#include "mc/platform/brstd/function_ref.h"
#include "ll/api/thread/ThreadName.h"

#include <pthread.h>

#include <array>
#include <string>

namespace ll::thread {

std::optional<std::string> getThreadName(std::thread::id id) {
    // libc++ does not expose a portable conversion from std::thread::id to
    // pthread_t. The Android port deliberately supports the current thread
    // until a safe cross-thread registry is added.
    if (id != std::this_thread::get_id()) {
        return {};
    }

    std::array<char, 16> name{};
    if (pthread_getname_np(pthread_self(), name.data(), name.size()) != 0 || name[0] == '\0') {
        return {};
    }
    return std::string(name.data());
}

bool setThreadName(std::string_view name, std::thread::id id) {
    if (id != std::this_thread::get_id() || name.empty() || name.size() > 15) {
        return false;
    }

    const std::string terminated(name);
    return pthread_setname_np(pthread_self(), terminated.c_str()) == 0;
}

} // namespace ll::thread
