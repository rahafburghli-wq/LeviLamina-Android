# LeviLamina Android

**Status: experimental work in progress. This repository does not contain a working LeviLamina Android build yet.**

An independent porting workspace intended to bring LeviLamina's native mod-loader/API ecosystem to Minecraft Bedrock on Android ARM64 (`arm64-v8a`). The first target is **Minecraft Bedrock 1.26.70**.

This is not an official LeviMC project and is not affiliated with Mojang or Microsoft.

## What exists today

- An Android NDK/CMake platform target for ARM64.
- Android implementations for ELF module lookup, dynamic libraries, filesystem access, pthread naming, Bionic allocation, dual mappings and memory protection.
- A hook/symbol bridge to the exact Android PreLoader submodule commit used by the unlocked LeviLauncher source, with explicit limitations around register-save options, hidden ELF symbols and global thread suspension.
- A GitHub Actions check that compiles the adapters against pinned LeviLamina API headers and the launcher's Android PreLoader submodule API headers. Narrow test-only shims isolate unrelated generated Bedrock/reflection helpers; this does not verify the full core build.
- A compile-only check of the PreLoader C++ lifecycle registration contract; the actual LeviLamina entrypoint is still missing.
- Architecture and compatibility audit notes for the upstream Windows-specific code.

The platform target is only a build probe and a starting point for Android-specific code. **It is not the LeviLamina runtime, does not hook Minecraft, and must not be installed as a mod.**

## Why an Android port is needed

The upstream [LeviLamina](https://github.com/LiteLDev/LeviLamina) build currently declares Windows x64 as its supported target. Its build system, platform code, Bedrock runtime data and loader integration need substantial Android-specific work.

There is also a separate official-organization project, [preloader-android](https://github.com/LiteLDev/preloader-android), which provides an Android-native mod loading environment and CMake/NDK build. It is a useful integration target, but it is **not** the LeviLamina API. Its public interface is primarily in the `pl::` namespace; this project must provide or port the required `ll::` functionality rather than assuming the two APIs are interchangeable.

## Initial target

| Item | Target |
| --- | --- |
| Platform | Android |
| ABI | `arm64-v8a` |
| Native language | C++ |
| Build system | CMake + Android NDK |
| Initial Minecraft target | Bedrock 1.26.70 |
| Loader integration target | Android PreLoader / LeviLauncher |
| Current state | Experimental Android adapter layer; not yet a LeviLamina runtime |

## Repository map

- `android/platform/` — small Android-only platform utility and NDK compile probe.
- `port/src/common/android/` — Android implementations intended for the matching upstream source roots.
- `port/check/` — CMake source-compatibility check against pinned upstream headers.
- `docs/ARCHITECTURE.md` — port architecture and integration boundaries.
- `docs/PORTING_STATUS.md` — tracked milestones and blockers.
- `docs/ANDROID_PRELOADER_BRIDGE.md` — implemented bridge behavior and limitations.
- `docs/BUILDING.md` — local and CI build instructions.
- `.github/workflows/android-arm64.yml` — Android ARM64 compile check.

## Build status

The adapter CI has passed for Android `arm64-v8a` against pinned LeviLamina API headers and Android PreLoader 0.2.3 headers. Passing that job does **not** mean LeviLamina has been ported. The actual `PLGetModRegistration` entrypoint, full core link, Android 1.26.70 runtime data, Bedrock symbols/signatures and on-device lifecycle tests are still missing.

See [PORTING_STATUS.md](docs/PORTING_STATUS.md) for what is and is not complete.

## Upstream references

- [LeviLamina source](https://github.com/LiteLDev/LeviLamina)
- [LeviLamina build guide](https://github.com/LiteLDev/LeviLamina/blob/main/docs/contributing/building.md)
- [Android PreLoader source](https://github.com/LiteLDev/preloader-android)

The initial architecture review referenced LeviLamina commit `f77f0159e1b104022b2ccdc8b6143557149fe412` and Android PreLoader commit `cc08b40a31471d3e2dedb267f5f17b28da2b0604` (December 2026 snapshots). Always check upstream for newer changes before integrating.

## Safety and compatibility

Do not use this repository to bypass Minecraft account checks, server protections, anti-cheat systems or platform security. Do not distribute test libraries as usable releases. No compatibility claim should be made until the library has been tested against the exact Minecraft build and launcher/preloader version.
