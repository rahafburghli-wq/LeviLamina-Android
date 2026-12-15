# Upstream portability audit

Reviewed upstream snapshot:
- Repository: https://github.com/LiteLDev/LeviLamina
- Commit: `f77f0159e1b104022b2ccdc8b6143557149fe412`

This audit is a source inventory, not a complete migration plan. The upstream checkout pinned in CI is the reference for the current Android adapter compile check.

## Confirmed build-system blockers

### Target architecture is explicitly Windows x64

The upstream `xmake.lua` sets both server and client default/allowed architecture to `windows|x64`. Android `arm64-v8a` is not currently an accepted target. The build configuration also sets Windows-specific toolchain and runtime options in the Windows branch.

### Runtime data is Windows-specific and version-pinned

The same build file only adds `bedrockdata` for Windows:
- Server: `26.60.6-server.21`
- Client: `26.60.5-client.22`

The package manifest at that snapshot targets Minecraft 1.26.60. An Android 1.26.70 port needs matching Android client runtime data, generated bindings and symbol/layout definitions. A Windows client/server data package cannot safely stand in for the Android binary.

### Loader and hook dependencies are not automatically interchangeable

The upstream build declares `preloader`, `symbolprovider` and `trampoline` from the LeviMC xmake repository. Android PreLoader is a distinct project and API boundary. Its public mod interface includes `pl::` lifecycle registration and a `PLGetModRegistration` entry point; that is not equivalent to the entire LeviLamina `ll::` API.

## Confirmed Windows platform code

The following source files use Win32 APIs and need Android equivalents or deliberate feature exclusions:

| Upstream source | Windows-specific dependency | Android port direction |
| --- | --- | --- |
| `src/common/common/ll/api/utils/SystemUtils_win.cpp` | `HMODULE`, `GetModuleHandle`, `GetModuleInformation`, `LoadLibrary`, `GetProcAddress` | Android ELF loader APIs: `dladdr`, `dl_iterate_phdr`, `dlopen`, `dlsym` |
| `src/common/common/ll/api/memory/win/Memory.cpp` | `VirtualProtect` | Bionic `mprotect` plus original protection restoration |
| `src/common/common/ll/api/memory/win/Signature.cpp` | libhat signature scanning | Android `SignatureView` wildcard scanner; verify actual patterns against the Android client image |
| `src/common/common/ll/api/thread/ThreadName_win.cpp` | Win32 thread handles and MSVC-specific thread ID extraction | pthread naming API with documented current-thread-only support initially |
| `src/common/common/ll/api/thread/GlobalThreadPauser_win.cpp` | Win32 process/thread suspension | Not safely implemented; Android bridge is deliberately a no-op until a safe suspension mechanism exists |
| `src/common/common/ll/api/io/win/FileUtils.cpp` | PE VERSIONINFO resources | Standard filesystem I/O; no fabricated PE version metadata for ELF |
| `src/common/common/ll/api/io/win/StdoutRedirector.cpp` | Windows CRT descriptor conversion and duplication | POSIX `dup`/`dup2` for stdout/stderr redirection |
| `src/common/common/ll/core/io/Output_win.cpp` | `WriteConsoleW`, Win32 console handles and `_isatty` | Route LeviLamina default console output to Android logcat |
| `src/common/common/ll/core/tweak/MemoryOperators_win.cpp` | MSVC allocation annotations and upstream allocator integration | Android global allocation operators reuse the Bionic `IMemoryAllocator` |
| `src/client/common/ll/core/main_win.cpp` | `DllMain`, Windows client hooks and Windows pack/runtime assumptions | Android PreLoader lifecycle bridge and separately validated Bedrock ARM64 hook entry points |
| `src/common/common/ll/core/CrashLogger_win.cpp` | Windows crash dump APIs | Android tombstone/logcat integration or an explicit initial exclusion |
| `src/common/common/ll/api/utils/ErrorUtils_win.cpp` | MSVC exception internals and Win32 exception handling | Needs an Android/Clang exception implementation or documented initial exclusion |
| `src/common/common/ll/api/utils/FontUtils_win.cpp` | DirectWrite APIs | Android font service implementation or documented initial exclusion |
| `src/common/common/ll/api/utils/StacktraceUtils_win.cpp` | DbgHelp, Win32 thread context and symbol APIs | Android unwind/backtrace and ELF symbol support; remote-thread stack tracing remains unavailable until safe suspension is solved |
| `src/common/common/ll/api/utils/StringUtils_win.cpp` | Windows console and platform-specific formatting helpers | Split portable string helpers from platform-only console color formatting |

Additional source-level assumptions outside these platform adapters still need review, especially client startup, crash commands, external symbol providers and memory hooks.

## Existing upstream source-layout opportunity

Upstream source collection looks for both common and target-side source folders, under common and the selected platform. This gives Android source roots such as:

- `src/common/android`
- `src/client/android`

The original port files in this repository are stored under `port/src/common/android` and will be copied or applied to the matching upstream source root as part of the future build integration. They are not yet part of an upstream full-core build.

## Port work already authored

- `SystemUtils_android.cpp` implements Android module discovery, Bedrock image-range lookup from the executable ELF segment, dynamic library APIs, time, locale, system info and environment helpers.
- `Memory_android.cpp` implements page-protection changes using `/proc/self/maps` and `mprotect`; it does not pause other game threads.
- `MemoryAllocator_android.cpp` implements Bionic allocation, `malloc_usable_size`, dual RW/RX mappings backed by `memfd_create`, and the Android vtable-index unsupported result.
- `MemoryOperators_android.cpp` defines LeviLamina's global C++ allocation operators using the Bionic allocator. It is compile-checked, not yet validated in a running Minecraft process.
- `Hook_android.cpp` bridges the `ll::` hook API to the public Android PreLoader hook API. Only `SaveNone` is supported; register-save options return failure.
- `Symbol_android.cpp` resolves dynamic ELF symbols only; non-exported/stripped symbols remain unsupported.
- `Signature_android.cpp` implements wildcard byte-pattern scanning within a supplied span. It is compiled against the upstream `SignatureView` API, but the game-specific patterns/offsets still require runtime-data validation.
- `ThreadName_android.cpp` implements current-thread names using pthread APIs. `GlobalThreadPauser_android.cpp` is a no-op because safe global suspension is not exposed.
- `FileUtils_android.cpp` implements standard filesystem reads/writes. PE version-resource lookup returns no value on Android.
- `StdoutRedirector_android.cpp` uses POSIX descriptor duplication to redirect and restore stdout/stderr using the provided Android file descriptor.
- `Output_android.cpp` implements upstream `ll::io::defaultOutputImpl` by sending core console output to the Android logcat helper. A separate ARM64 link probe verifies this adapter links against the Android logcat platform library.
- `PreLoaderLifecycleCompileCheck.cpp` verifies the PL C++ lifecycle registration shape at compile time only.

The current CI compiles these source adapters against pinned upstream LeviLamina and Android PreLoader headers. The PreLoader pin is the exact `cc08b40a31471d3e2dedb267f5f17b28da2b0604` submodule commit referenced by the unlocked launcher source. The check uses narrow test-only shims for generated Bedrock headers. It is not a full core build or a Minecraft runtime test.

## Remaining integration gates

1. Convert upstream xmake configuration to accept Android ARM64 without pulling Windows-only dependencies.
2. Define a legally valid dependency boundary for Android PreLoader and the native hook implementation.
3. Obtain Minecraft 1.26.70 Android runtime data and generated ARM64 bindings.
4. Implement an Android client lifecycle entry point to replace the Windows `DllMain` path.
5. Port or explicitly exclude the remaining Windows-only core services.
6. Compile and link the core, then validate each hook against the exact game binary.
7. Test world entry/exit, repeated launches and clean unload on physical Android devices.
