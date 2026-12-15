# Android core port overlay

This directory contains original Android platform implementations intended to be overlaid into a matching LeviLamina source checkout.

## Files

- `src/common/android/ll/api/utils/SystemUtils_android.cpp`
  - Android ELF module discovery with `dl_iterate_phdr`
  - `libminecraftpe.so` image range lookup for Bedrock signatures
  - Bionic dynamic-library loading with `dlopen` / `dlsym`
  - Android OS, locale, time and environment helpers
- `src/common/android/ll/api/thread/ThreadName_android.cpp`
  - Current-thread naming through pthread APIs
- `src/common/android/ll/api/memory/Memory_android.cpp`
  - Page-protection adapter using `/proc/self/maps` and `mprotect`

These files implement selected upstream interfaces, but they are **not yet integrated into the full LeviLamina build**. They require the corresponding upstream headers and dependencies.

## Important limits

- `getImageRange()` defaults to `libminecraftpe.so`, not the Android process launcher executable.
- Module-path lookup supports the current process only.
- Thread naming currently supports the current thread only because portable `std::thread::id` to `pthread_t` conversion is unavailable.
- The memory adapter temporarily enables read/write/execute permissions and restores the original mapping permissions. Android may reject this on some devices; the operation throws rather than silently continuing.
- This adapter does not suspend other game threads. It must not be used for live code patching until a safe Android thread-coordination strategy and real-device tests are implemented.

Do not ship these files in an installable package yet. The next steps are source integration, Android runtime data, and compile/runtime validation against the exact Minecraft build.
