# Porting status

Last reviewed: 2026-12-15

## Current state

**Scaffold only. There is no working LeviLamina Android runtime or installable release yet.**

| Area | State | Notes |
| --- | --- | --- |
| GitHub repository | Done | Public Android-only workspace |
| Android NDK / CMake scaffold | Added | ARM64-only compile target |
| Android logcat utility | Added | Small platform utility, not the full logger |
| CI workflow | Added | Must run once on GitHub Actions |
| Upstream source inventory | Started | Windows x64 is the upstream supported build target at the reviewed snapshot |
| Android PreLoader integration | Not started | Public Android loader exists; API/lifecycle bridge still required |
| LeviLamina core port | Not started | No upstream core implementation is built here yet |
| Android Bedrock runtime data | Blocked | Must obtain data matching the Android 1.26.70 client binary |
| ARM64 hook and symbol layer | Not started | Requires exact binary/version validation |
| LeviLamina API compatibility | Not started | pl lifecycle hooks alone are not the complete ll API |
| On-device test | Not started | No package is ready to install |

## Initial target

- Minecraft Bedrock: 1.26.70
- Android ABI: arm64-v8a
- Native language: C++20
- Build: Android NDK + CMake
- Loader integration target: Android PreLoader in the LeviLauncher environment

## Immediate next milestones

### M1 — Reproducible native build

- [x] Add an Android-only CMake target.
- [x] Add an ARM64 compile workflow.
- [ ] Confirm the first GitHub Actions run succeeds.
- [ ] Add a minimal native test harness.

### M2 — Loader contract

- [ ] Confirm the exact PreLoader version bundled by the target LeviLauncher release.
- [ ] Confirm supported lifecycle registration and exported symbols.
- [ ] Build and load a minimal harmless test mod through the real launcher path.
- [ ] Record logcat output and clean unload behavior.

### M3 — LeviLamina core adaptation

- [ ] Inventory portable and Windows-specific upstream code.
- [ ] Replace Windows-only platform services.
- [ ] Define the first supported ll API subset.
- [ ] Add API-level compile and runtime tests.

### M4 — Minecraft 1.26.70 Android runtime

- [ ] Obtain matching Android client runtime data.
- [ ] Verify ARM64 signatures and symbol locations.
- [ ] Validate hooks in isolated tests.
- [ ] Test world entry, world exit and repeated load/unload cycles.

### M5 — First experimental package

- [ ] Produce a package for the exact supported launcher/preloader version.
- [ ] Document known unsupported APIs and crash risks.
- [ ] Publish only after real-device validation.

## Release rule

A passing CMake or CI build is not a LeviLamina port. Do not tag an installable release until the runtime loads inside Minecraft and the test matrix above has been completed for the advertised versions.
