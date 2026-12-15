#include <gsl/gsl>

#include "mc/platform/brstd/function_ref.h"
#include "ll/api/memory/Memory.h"
#include "mc/deps/core/memory/IMemoryAllocator.h"

#include <malloc.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <linux/memfd.h>

#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <limits>
#include <new>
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

class AndroidMemoryAllocator final : public ::Bedrock::Memory::IMemoryAllocator {
public:
    void* _allocate(uint64 size) override {
        return std::malloc(static_cast<std::size_t>(size == 0 ? 1 : size));
    }

    void _release(::gsl::not_null<void*> ptr) override {
        std::free(ptr.get());
    }

    void* _alignedAllocate(uint64 size, uint64 alignment) override {
        void* result = nullptr;
        const auto requestedSize = static_cast<std::size_t>(size == 0 ? 1 : size);
        const auto requestedAlignment = static_cast<std::size_t>(alignment);
        if (requestedAlignment < sizeof(void*) ||
            (requestedAlignment & (requestedAlignment - 1)) != 0) {
            return nullptr;
        }
        if (::posix_memalign(&result, requestedAlignment, requestedSize) != 0) {
            return nullptr;
        }
        return result;
    }

    void _alignedRelease(::gsl::not_null<void*> ptr) override {
        std::free(ptr.get());
    }

    uint64 _getUsableSize(::gsl::not_null<void*> ptr, bool) override {
        return static_cast<uint64>(::malloc_usable_size(ptr.get()));
    }

    void* _realloc(::gsl::not_null<void*> ptr, uint64 newSize) override {
        return std::realloc(ptr.get(), static_cast<std::size_t>(newSize == 0 ? 1 : newSize));
    }

    void* _alignedRealloc(::gsl::not_null<void*> ptr, uint64 newSize, uint64 alignment) override {
        const auto requestedSize = static_cast<std::size_t>(newSize == 0 ? 1 : newSize);
        const auto requestedAlignment = static_cast<std::size_t>(alignment);
        if (requestedAlignment < sizeof(void*) ||
            (requestedAlignment & (requestedAlignment - 1)) != 0) {
            return nullptr;
        }

        void* replacement = nullptr;
        if (::posix_memalign(&replacement, requestedAlignment, requestedSize) != 0) {
            return nullptr;
        }

        const auto oldSize = static_cast<std::size_t>(::malloc_usable_size(ptr.get()));
        std::memcpy(replacement, ptr.get(), std::min(oldSize, requestedSize));
        std::free(ptr.get());
        return replacement;
    }
};

int createDualMappingFile() {
#if defined(SYS_memfd_create)
    return static_cast<int>(::syscall(SYS_memfd_create, "levilamina-dual-map", MFD_CLOEXEC));
#else
    errno = ENOSYS;
    return -1;
#endif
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

::Bedrock::Memory::IMemoryAllocator& getDefaultAllocator() {
    static AndroidMemoryAllocator allocator;
    return allocator;
}

size_t getUsableSize(void* ptr) {
    return ptr == nullptr ? 0 : static_cast<size_t>(::malloc_usable_size(ptr));
}

[[noreturn]] void throwMemoryException(size_t size) {
    if (size == std::numeric_limits<size_t>::max()) {
        throw std::bad_array_new_length();
    }
    throw std::bad_alloc();
}

std::optional<uint> getVtableIndex(FuncPtr) noexcept {
    // Android ARM64's function-pointer representation does not expose a
    // portable vtable slot. Use the versioned runtime-data vtable index.
    return std::nullopt;
}

void DualMapping::alloc(size_t size) {
    free();
    if (size == 0) {
        return;
    }

    const int fd = createDualMappingFile();
    if (fd < 0) {
        throw std::system_error(errno, std::generic_category(), "memfd_create for dual mapping");
    }

    if (::ftruncate(fd, static_cast<off_t>(size)) != 0) {
        const int error = errno;
        ::close(fd);
        throw std::system_error(error, std::generic_category(), "ftruncate for dual mapping");
    }

    void* writable = ::mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (writable == MAP_FAILED) {
        const int error = errno;
        ::close(fd);
        throw std::system_error(error, std::generic_category(), "mmap writable dual mapping");
    }

    void* executable = ::mmap(nullptr, size, PROT_READ | PROT_EXEC, MAP_SHARED, fd, 0);
    if (executable == MAP_FAILED) {
        const int error = errno;
        ::munmap(writable, size);
        ::close(fd);
        throw std::system_error(error, std::generic_category(), "mmap executable dual mapping");
    }

    ::close(fd);
    rw = writable;
    rx = executable;
    memSize = size;
}

void DualMapping::free() {
    if (rw) {
        ::munmap(rw, memSize);
    }
    if (rx) {
        ::munmap(rx, memSize);
    }
    rw = nullptr;
    rx = nullptr;
    memSize = 0;
}

} // namespace ll::memory
