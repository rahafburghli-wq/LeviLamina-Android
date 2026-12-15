#include "mc/platform/brstd/function_ref.h"
#include "ll/api/memory/Memory.h"

#include <sys/mman.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

namespace ll::memory {
namespace {

struct ProtectionRange {
    std::uintptr_t begin{};
    std::uintptr_t end{};
    int protection{};
};

int parseProtection(char const* permissions) {
    int result = 0;
    if (permissions[0] == 'r') result |= PROT_READ;
    if (permissions[1] == 'w') result |= PROT_WRITE;
    if (permissions[2] == 'x') result |= PROT_EXEC;
    return result;
}

std::vector<ProtectionRange> findProtectionRanges(
    std::uintptr_t begin,
    std::uintptr_t end
) {
    std::ifstream maps("/proc/self/maps");
    if (!maps) {
        throw std::system_error(errno, std::generic_category(), "open /proc/self/maps");
    }

    std::vector<ProtectionRange> ranges;
    std::string line;
    while (std::getline(maps, line)) {
        unsigned long long mapBegin = 0;
        unsigned long long mapEnd = 0;
        char permissions[5]{};
        if (std::sscanf(line.c_str(), "%llx-%llx %4s", &mapBegin, &mapEnd, permissions) != 3) {
            continue;
        }

        const auto first = std::max(begin, static_cast<std::uintptr_t>(mapBegin));
        const auto last = std::min(end, static_cast<std::uintptr_t>(mapEnd));
        if (first < last) {
            ranges.push_back({first, last, parseProtection(permissions)});
        }
    }

    std::sort(ranges.begin(), ranges.end(), [](auto const& a, auto const& b) {
        return a.begin < b.begin;
    });

    std::uintptr_t covered = begin;
    for (auto const& range : ranges) {
        if (range.begin > covered) {
            throw std::runtime_error("Memory range contains an unmapped gap");
        }
        covered = std::max(covered, range.end);
    }
    if (covered < end) {
        throw std::runtime_error("Memory range is not fully mapped");
    }
    return ranges;
}

void setProtection(ProtectionRange const& range, int protection) {
    const auto size = static_cast<std::size_t>(range.end - range.begin);
    if (::mprotect(reinterpret_cast<void*>(range.begin), size, protection) != 0) {
        throw std::system_error(errno, std::generic_category(), "mprotect");
    }
}

} // namespace

void modify(void* ptr, size_t len, brstd::function_ref<void()> callback) {
    if (len == 0) {
        callback();
        return;
    }
    if (!ptr || len > std::numeric_limits<std::uintptr_t>::max() - reinterpret_cast<std::uintptr_t>(ptr)) {
        throw std::invalid_argument("Invalid memory range passed to ll::memory::modify");
    }

    const long pageSizeResult = ::sysconf(_SC_PAGESIZE);
    if (pageSizeResult <= 0) {
        throw std::system_error(errno, std::generic_category(), "sysconf(_SC_PAGESIZE)");
    }
    const auto pageSize = static_cast<std::uintptr_t>(pageSizeResult);
    const auto address = reinterpret_cast<std::uintptr_t>(ptr);
    const auto begin = address - (address % pageSize);
    const auto rawEnd = address + len;
    if (rawEnd > std::numeric_limits<std::uintptr_t>::max() - (pageSize - 1)) {
        throw std::invalid_argument("Memory range overflows page alignment");
    }
    const auto end = ((rawEnd + pageSize - 1) / pageSize) * pageSize;

    auto originalRanges = findProtectionRanges(begin, end);
    std::vector<ProtectionRange> changed;
    changed.reserve(originalRanges.size());

    try {
        for (auto const& range : originalRanges) {
            setProtection(range, range.protection | PROT_READ | PROT_WRITE | PROT_EXEC);
            changed.push_back(range);
        }
        callback();
    } catch (...) {
        for (auto it = changed.rbegin(); it != changed.rend(); ++it) {
            // Best-effort restoration while preserving the original exception.
            ::mprotect(
                reinterpret_cast<void*>(it->begin),
                static_cast<std::size_t>(it->end - it->begin),
                it->protection
            );
        }
        throw;
    }

    for (auto it = changed.rbegin(); it != changed.rend(); ++it) {
        setProtection(*it, it->protection);
    }
}

} // namespace ll::memory
