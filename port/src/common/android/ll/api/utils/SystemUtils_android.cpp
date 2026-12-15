#include "mc/platform/brstd/function_ref.h"
#include "ll/api/utils/SystemUtils.h"

#include <android/api-level.h>
#include <dlfcn.h>
#include <link.h>
#include <sys/utsname.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <clocale>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <locale>
#include <string>
#include <system_error>
#include <vector>

namespace ll::internal {
void* getCurrentModuleHandle() noexcept {
    Dl_info info{};
    auto* address = __builtin_return_address(0);
    return dladdr(address, &info) != 0 ? info.dli_fbase : nullptr;
}
} // namespace ll::internal

namespace ll::inline utils::sys_utils {
namespace {

struct ModuleInfo {
    void* base{};
    std::uintptr_t begin{static_cast<std::uintptr_t>(-1)};
    std::uintptr_t end{};
    std::uintptr_t executableBegin{static_cast<std::uintptr_t>(-1)};
    std::uintptr_t executableEnd{};
    std::string path;
};

int collectModule(dl_phdr_info* info, size_t, void* opaque) {
    auto& modules = *static_cast<std::vector<ModuleInfo>*>(opaque);
    ModuleInfo module;
    module.base = reinterpret_cast<void*>(info->dlpi_addr);
    module.path = info->dlpi_name ? info->dlpi_name : "";

    for (ElfW(Half) i = 0; i < info->dlpi_phnum; ++i) {
        auto const& header = info->dlpi_phdr[i];
        if (header.p_type != PT_LOAD) {
            continue;
        }

        const auto begin = static_cast<std::uintptr_t>(info->dlpi_addr)
            + static_cast<std::uintptr_t>(header.p_vaddr);
        const auto end = begin + static_cast<std::uintptr_t>(header.p_memsz);
        module.begin = std::min(module.begin, begin);
        module.end = std::max(module.end, end);
        if ((header.p_flags & PF_X) != 0) {
            module.executableBegin = std::min(module.executableBegin, begin);
            module.executableEnd = std::max(module.executableEnd, end);
        }
    }

    if (module.begin != static_cast<std::uintptr_t>(-1) && module.end > module.begin) {
        modules.push_back(std::move(module));
    }
    return 0;
}

std::vector<ModuleInfo> loadedModules() {
    std::vector<ModuleInfo> modules;
    dl_iterate_phdr(collectModule, &modules);
    return modules;
}

std::string modulePathForHandle(void* handle) {
    for (auto const& module : loadedModules()) {
        if (module.base == handle) {
            if (!module.path.empty()) {
                return module.path;
            }
            std::error_code ec;
            auto path = std::filesystem::read_symlink("/proc/self/exe", ec);
            return ec ? std::string{} : path.string();
        }
    }
    return {};
}

} // namespace

HandleT getModuleHandle(void* addr) {
    if (!addr) {
        return nullptr;
    }
    Dl_info info{};
    return dladdr(addr, &info) != 0 ? info.dli_fbase : nullptr;
}

std::optional<std::filesystem::path> getModulePath(HandleT handle, HandleT process) {
    // Android's implementation supports the current process only.
    if (process != nullptr || handle == nullptr) {
        return {};
    }
    auto path = modulePathForHandle(handle);
    if (path.empty()) {
        return {};
    }
    return std::filesystem::path(path);
}

std::string getModuleFileName(HandleT handle, HandleT process) {
    auto path = getModulePath(handle, process);
    return path ? path->stem().string() : "unknown module";
}

std::span<std::byte> getImageRange(std::string_view name) {
    // Minecraft's Android client code is normally mapped from libminecraftpe.so.
    // Do not silently search the LeviLamina mod library: signatures are meant
    // to resolve against the Bedrock image.
    const std::string wanted = name.empty() ? "libminecraftpe.so" : std::string(name);
    for (auto const& module : loadedModules()) {
        if (module.path.find(wanted) != std::string::npos) {
            // LeviLamina signatures resolve executable routines. Returning
            // the RX PT_LOAD segment avoids scanning gaps between separate
            // ELF mappings as if they were one contiguous PE image.
            const auto begin = module.executableEnd > module.executableBegin
                ? module.executableBegin
                : module.begin;
            const auto end = module.executableEnd > module.executableBegin
                ? module.executableEnd
                : module.end;
            return {
                reinterpret_cast<std::byte*>(begin),
                static_cast<std::size_t>(end - begin)
            };
        }
    }
    return {};
}

std::filesystem::path normalizePath(std::filesystem::path const& path) {
    std::error_code ec;
    auto normalized = std::filesystem::weakly_canonical(path, ec);
    return ec ? path.lexically_normal() : normalized;
}

std::string getSystemLocaleCode() {
    const char* locale = std::getenv("LC_ALL");
    if (!locale || !*locale) {
        locale = std::getenv("LANG");
    }
    if (!locale || !*locale) {
        locale = std::setlocale(LC_MESSAGES, nullptr);
    }
    if (!locale || !*locale || std::strcmp(locale, "C") == 0 || std::strcmp(locale, "POSIX") == 0) {
        return "en-US";
    }

    std::string result(locale);
    if (auto dot = result.find('.'); dot != std::string::npos) {
        result.resize(dot);
    }
    if (auto at = result.find('@'); at != std::string::npos) {
        result.resize(at);
    }
    std::replace(result.begin(), result.end(), '_', '-');
    return result;
}

std::string const& getSystemName() {
    static const std::string name = [] {
        utsname info{};
        if (uname(&info) == 0) {
            return std::string("Android (") + info.sysname + " " + info.release + ")";
        }
        return std::string("Android");
    }();
    return name;
}

data::TmWithMs getLocalTime() {
    using namespace std::chrono;
    const auto now = system_clock::now();
    const auto secondsSinceEpoch = time_point_cast<seconds>(now);
    const auto millisecondsPart = duration_cast<milliseconds>(now - secondsSinceEpoch).count();

    const auto time = system_clock::to_time_t(now);
    std::tm local{};
    localtime_r(&time, &local);

    data::TmWithMs result{};
    static_cast<std::tm&>(result) = local;
    result.ms = static_cast<ushort>(millisecondsPart);
    return result;
}

std::string getEnvironmentVariable(std::string_view name) {
    const std::string key(name);
    const char* value = std::getenv(key.c_str());
    return value ? std::string(value) : std::string{};
}

bool setEnvironmentVariable(std::string_view name, std::string_view value) {
    const std::string key(name);
    const std::string data(value);
    return ::setenv(key.c_str(), data.c_str(), 1) == 0;
}

bool addOrSetEnvironmentVariable(std::string_view name, std::string_view value) {
    auto existing = getEnvironmentVariable(name);
    if (!existing.empty()) {
        existing.push_back(':');
    }
    existing.append(value);
    return setEnvironmentVariable(name, existing);
}

bool isStdoutSupportAnsi() {
    if (!::isatty(STDOUT_FILENO) || std::getenv("NO_COLOR")) {
        return false;
    }
    const char* term = std::getenv("TERM");
    return term && *term && std::strcmp(term, "dumb") != 0;
}

bool isWine() {
    return false;
}

data::Version getSystemVersion() {
    const int apiLevel = android_get_device_api_level();
    return data::Version{
        static_cast<uint16>(apiLevel > 0 ? apiLevel : 0),
        0,
        0
    };
}

std::optional<std::system_error> DynamicLibrary::load(std::filesystem::path const& path) noexcept {
    if (lib) {
        return std::system_error{std::make_error_code(std::errc::device_or_resource_busy)};
    }

    dlerror();
    lib = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!lib) {
        const char* error = dlerror();
        return std::system_error{
            std::make_error_code(std::errc::no_such_file_or_directory),
            error ? error : "dlopen failed"
        };
    }
    return {};
}

std::optional<std::system_error> DynamicLibrary::free() noexcept {
    if (!lib) {
        return {};
    }
    if (dlclose(lib) != 0) {
        const char* error = dlerror();
        return std::system_error{
            std::make_error_code(std::errc::invalid_argument),
            error ? error : "dlclose failed"
        };
    }
    lib = nullptr;
    return {};
}

void* DynamicLibrary::getAddress(char const* name) noexcept {
    if (!lib || !name) {
        return nullptr;
    }
    dlerror();
    return dlsym(lib, name);
}

} // namespace ll::inline utils::sys_utils
