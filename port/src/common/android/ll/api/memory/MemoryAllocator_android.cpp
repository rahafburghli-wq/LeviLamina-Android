#include <gsl/gsl>

#include "ll/api/memory/Memory.h"
#include "mc/deps/core/memory/IMemoryAllocator.h"

#include <malloc.h>
#include <linux/memfd.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <new>
#include <optional>
#include <system_error>

namespace ll::memory {
namespace {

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
