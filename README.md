# LeviLamina Android

**Status: experimental work in progress. This repository does not contain a working LeviLamina Android build yet.**

An independent porting workspace intended to bring LeviLamina's native mod-loader/API ecosystem to Minecraft Bedrock on Android ARM64 (`arm64-v8a`). The first target is **Minecraft Bedrock 1.26.70**.

This is not an official LeviMC project and is not affiliated with Mojang or Microsoft.

## What exists today

- An Android NDK/CMake platform target for ARM64.
- Original Android implementations for ELF module lookup, dynamic libraries, filesystem access, thread naming and memory protection in the upstream overlay.
- A GitHub Actions check that compiles the overlay against pinned LeviLamina API headers. Narrow test-only shims isolate unrelated generated Bedrock/reflection helpers; this does not verify the full core build.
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
| Current state | Build scaffold only |

## Repository map

- `android/platform/` — small Android-only platform utility and NDK compile probe.
- `port/src/common/android/` — Android implementations intended for the matching upstream source roots.
- `port/check/` — CMake source-compatibility check against pinned upstream headers.
- `docs/ARCHITECTURE.md` — port architecture and integration boundaries.
- `docs/PORTING_STATUS.md` — tracked milestones and blockers.
- `docs/BUILDING.md` — local and CI build instructions.
- `.github/workflows/android-arm64.yml` — Android ARM64 compile check.

## Build status

The first CI job checks that our own Android platform target compiles with the NDK for `arm64-v8a`. Passing that job does **not** mean LeviLamina has been ported. Runtime integration, Minecraft symbols/signatures, Bedrock data, hooks, lifecycle and the `ll::` API still need to be implemented and tested on a real device.

See [PORTING_STATUS.md](docs/PORTING_STATUS.md) for what is and is not complete.

## Upstream references

- [LeviLamina source](https://github.com/LiteLDev/LeviLamina)
- [LeviLamina build guide](https://github.com/LiteLDev/LeviLamina/blob/main/docs/contributing/building.md)
- [Android PreLoader source](https://github.com/LiteLDev/preloader-android)

The initial architecture review referenced LeviLamina commit `f77f0159e1b104022b2ccdc8b6143557149fe412` and Android PreLoader commit `cc08b40a31471d3e2dedb267f5f17b28da2b0604` (December 2026 snapshots). Always check upstream for newer changes before integrating.

## Safety and compatibility

Do not use this repository to bypass Minecraft account checks, server protections, anti-cheat systems or platform security. Do not distribute test libraries as usable releases. No compatibility claim should be made until the library has been tested against the exact Minecraft build and launcher/preloader version.
