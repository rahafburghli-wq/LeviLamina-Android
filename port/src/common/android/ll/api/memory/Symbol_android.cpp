#include "ll/api/memory/Symbol.h"

#include <dlfcn.h>

#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>

namespace ll::memory {
namespace {

void* resolveDynamicSymbol(std::string_view symbol) {
    if (symbol.empty()) {
        return nullptr;
    }

    const std::string name(symbol);

    dlerror();
    if (void* address = ::dlsym(RTLD_DEFAULT, name.c_str())) {
        return address;
    }

#if defined(RTLD_NOLOAD)
    // Minecraft is already loaded by the app process. RTLD_NOLOAD avoids
    // accidentally loading a second copy into another linker namespace.
    void* minecraft = ::dlopen("libminecraftpe.so", RTLD_NOW | RTLD_NOLOAD);
    if (minecraft) {
        dlerror();
        void* address = ::dlsym(minecraft, name.c_str());
        ::dlclose(minecraft);
        if (address) {
            return address;
        }
    }
#endif

    return nullptr;
}

} // namespace

void* SymbolView::resolve(bool disableErrorOutput) const {
    static std::mutex mutex;
    static std::unordered_map<std::string, void*> cache;

    const std::string name(raw());
    {
        std::lock_guard lock(mutex);
        auto it = cache.find(name);
        if (it != cache.end()) {
            return it->second;
        }
    }

    void* address = resolveDynamicSymbol(name);
    if (address) {
        std::lock_guard lock(mutex);
        cache.emplace(name, address);
    }

    // Logging is intentionally left to the caller. Android symbol resolution
    // only searches dynamic symbols; stripped/non-exported ELF symbols need a
    // future debug-symbol provider rather than an invented fallback.
    (void)disableErrorOutput;
    return address;
}

std::string SymbolView::toString() const {
    return std::string(raw());
}

FuncPtr resolveSymbol(char const* symbol) {
    return symbol ? resolveDynamicSymbol(symbol) : nullptr;
}

} // namespace ll::memory
