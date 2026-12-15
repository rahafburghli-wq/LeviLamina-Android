# Android PreLoader and platform bridge

Last updated: 2026-12-15

## Pinned interfaces

The compile check uses these source snapshots:

- LeviLamina: f77f0159e1b104022b2ccdc8b6143557149fe412
- Android PreLoader: cc08b40a31471d3e2dedb267f5f17b28da2b0604 (submodule commit in the unlocked LeviLauncher source)
- Android NDK: 30.0.16248370
- ABI/API: arm64-v8a, Android API 26 minimum

The PreLoader project exposes a C++ lifecycle registration symbol through PL_REGISTER_MOD. It also exposes a public hook API in pl::memory::Hook.hpp.

## Platform adapters authored

| Adapter | Current behavior | Important limitation |
| --- | --- | --- |
| SystemUtils_android.cpp | ELF module enumeration, dladdr, dlopen, dlsym, OS and locale helpers | Signature image range is the executable ELF segment; verify against each Minecraft build |
| Memory_android.cpp | Page-aligned mprotect, reads /proc/self/maps, restores original page permissions | Does not suspend other game threads; runtime code patching is not yet validated |
| MemoryAllocator_android.cpp | Bionic malloc, posix_memalign, malloc_usable_size | Allocator behavior must be tested under Bedrock's actual memory workload |
| MemoryAllocator_android.cpp dual mapping | Creates separate RW and RX mappings from memfd_create | Android may deny executable mapping; failures throw rather than silently falling back |
| Hook_android.cpp | Bridges ll::memory::hook and unhook to pl::memory::hook and unhook | SaveNone only; register-save options are unsupported |
| Symbol_android.cpp | Looks up dynamic symbols via RTLD_DEFAULT, then libminecraftpe.so | Does not resolve stripped/local ELF symbols or provide a debug-symbol provider |
| Signature_android.cpp | Wildcard byte-pattern scanner over the supplied ELF image span | The pattern implementation is portable, but target signatures and offsets still need Android 1.26.70 runtime data |
| ThreadName_android.cpp | Current-thread names via pthread APIs | Cross-thread std::thread::id mapping is unsupported |
| GlobalThreadPauser_android.cpp | Defines the generic type's symbols | It is intentionally a no-op; shouldHookSuspendThreads() is false on Android |
| FileUtils_android.cpp | Standard filesystem reads and writes | Windows PE VERSIONINFO is not present in ELF; getVersion() returns no value |

## Compile-time scope

GitHub Actions compiles the Android adapter sources against pinned LeviLamina public API headers and the Android PreLoader public headers from the launcher submodule commit. A narrow, compile-check-only shim substitutes the generated Bedrock include umbrella and unrelated helper APIs; it is not copied into a runtime build.

PreLoaderLifecycleCompileCheck.cpp checks that the current PL_REGISTER_MOD C++ lifecycle macro and load/enable/disable/unload signatures compile. It is not the actual LeviLamina entrypoint and does not initialize Minecraft.

A green compile check establishes source compatibility for these adapter files only. It does not establish that the full LeviLamina core can be linked, that Bedrock hooks resolve, or that a native module loads in LeviLauncher.

## Runtime integration still missing

1. An Android client entrypoint that runs LeviLamina initialization through PL_REGISTER_MOD.
2. Android replacements for upstream Memory.cpp, Symbol.cpp, Hook.cpp, Windows crash handling, Windows-only client hooks, and memory-operator integration in the actual core source build.
3. An Android ARM64 Minecraft 1.26.70 runtime-data package, including generated class layouts, symbols, signatures and vtable indices.
4. A full core build and link against Android PreLoader and its ARM64 hook library.
5. On-device tests: startup, world join, world leave, repeated load/unload, executable mappings, hook behavior, and crash recovery.

## Known runtime-data mismatch

The upstream bedrock-runtime-data client manifest inspected for this port declares a windows-x64 variant at 26.60.5-client.22. That is not Android runtime data and is not the requested Minecraft 1.26.70 Android target. Do not copy its offsets or generated layouts into an Android build.