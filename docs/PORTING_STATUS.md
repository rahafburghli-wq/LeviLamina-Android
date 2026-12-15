# Porting status

Last reviewed: 2026-12-15

## Current state

**Early porting code exists, but there is no working LeviLamina Android runtime or installable release yet.**

| Area | State | Notes |
| --- | --- | --- |
| GitHub repository | Done | Public Android-only workspace |
| Android NDK / CMake scaffold | Added | ARM64-only compile target |
| Android logcat utility | Compiled | Low-level Android logcat writer |
| Android core console-output adapter | Compiled + link-checked | Implements upstream `ll::io::defaultOutputImpl` and links against the Android logcat platform library; not yet linked into the full core |
| Android stdout/stderr redirector | Compiled | POSIX `dup`/`dup2` adapter for an Android file descriptor; not yet runtime-tested |
| Android global allocation operators | Compiled | Reuses the Bionic `IMemoryAllocator` for LeviLamina `new`/`delete`; full-core allocator behavior is not yet runtime-tested |
| Android system utilities | Compiled | ELF module lookup, dynamic loading, OS/time/locale; executable image range narrowed to ELF RX segment |
| Android memory adapter | Compiled | mprotect protection changes; no thread suspension; runtime code patching remains unvalidated |
| Android allocator | Compiled | Bionic malloc/posix_memalign/malloc_usable_size; dual mapping depends on Android allowing memfd-backed RW/RX mappings |
| Android thread names | Compiled | Current-thread pthread naming only |
| Android filesystem helpers | Compiled | Standard reads/writes; PE version metadata not applicable |
| CI workflow | Passing | ARM64 adapter compile check against pinned LeviLamina and Android PreLoader headers, plus link-only output probe; test-only shims cover unrelated generated Bedrock headers |
| Upstream source inventory | Started | See [UPSTREAM_AUDIT.md](UPSTREAM_AUDIT.md); Windows x64 is the upstream target at the pinned snapshot |
| Android PreLoader API bridge | Compiled | Hook bridge plus compile-only PL_REGISTER_MOD lifecycle probe; actual LeviLamina entrypoint is not implemented |
| LeviLamina core port | Not started | No upstream core implementation is built here yet |
| Android Bedrock runtime data | Blocked | Must obtain data matching the Android 1.26.70 client binary |
| ARM64 hook, symbol and signature layer | Partial | pl::memory hook/unhook bridge, exported ELF symbol lookup and wildcard SignatureView scanner; no hidden-symbol resolver or thread suspension |
| LeviLamina API compatibility | Not started | pl lifecycle hooks alone are not the complete ll API |
| On-device test | Not started | No package is ready to install |

## Initial target

- Minecraft Bedrock: 1.26.70
- Android ABI: arm64-v8a
- Native language: C++20
- Build: Android NDK r30 LTS + CMake
- Loader integration target: Android PreLoader in the LeviLauncher environment

## Immediate next milestones

### M1 — Reproducible Android adapter build

- [x] Add an Android-only CMake target.
- [x] Add an ARM64 compile workflow.
- [x] Confirm the minimal Android platform target builds.
- [x] Compile Android system, file, thread, allocator, memory, hook and symbol adapters against pinned API headers.
- [x] Compile-check the Android PreLoader lifecycle registration contract against the exact cc08b40a submodule commit referenced by the unlocked LeviLauncher source.
- [x] Compile-check Android core console output forwarding to logcat.
- [x] Link-check the core console-output adapter against the Android logcat platform library.
- [x] Compile-check Android stdout/stderr redirection and global allocation operators.
- [ ] Link the full LeviLamina core and runtime.
- [ ] Add a minimal native runtime test harness.

### M2 — Loader contract

- [x] Confirm the PreLoader submodule commit used by the unlocked launcher source (cc08b40a); the specific installed v1.7.8 APK/source pairing still needs confirmation.
- [x] Confirm the public PL_REGISTER_MOD lifecycle symbol and phase signatures at compile time.
- [ ] Implement and load the actual LeviLamina PLGetModRegistration entrypoint.
- [ ] Build and load a minimal harmless test mod through the real launcher path.
- [ ] Record logcat output and clean unload behavior.

### M3 — LeviLamina core adaptation

- [x] Inventory the first Windows-specific platform implementations.
- [ ] Complete the full source inventory.
- [x] Implement the first Android platform, allocator, symbol, hook, output and basic I/O adapters.
- [ ] Replace remaining Windows-only platform services in the actual core build.
- [ ] Define the first supported ll API subset.
- [ ] Add API-level compile and runtime tests.

### M4 — Minecraft 1.26.70 Android runtime

- [ ] Obtain matching Android 1.26.70 client runtime data; inspected upstream client data currently targets Windows x64 only.
- [ ] Verify ARM64 signatures and symbol locations.
- [ ] Validate hooks in isolated tests.
- [ ] Test world entry, world exit and repeated load/unload cycles.

### M5 — First experimental package

- [ ] Produce a package for the exact supported launcher/preloader version.
- [ ] Document known unsupported APIs and crash risks.
- [ ] Publish only after real-device validation.

## Release rule

A passing CMake or CI build is not a LeviLamina port. Do not tag an installable release until the runtime loads inside Minecraft and the test matrix above has been completed for the advertised versions.
