# Android port architecture

## Upstream baseline

The upstream LeviLamina repository is the source of truth for the loader's API and behavior:

- Source: https://github.com/LiteLDev/LeviLamina
- Build guide: https://github.com/LiteLDev/LeviLamina/blob/main/docs/contributing/building.md
- Initial source snapshot reviewed: f77f0159e1b104022b2ccdc8b6143557149fe412

At the reviewed snapshot, the upstream xmake configuration permits Windows x64 targets and the build guide documents a Windows/clang-cl toolchain. The package manifest pins Minecraft 1.26.60 runtime packages. Android and Minecraft 1.26.70 therefore require real porting work; changing a version string is not sufficient.

## Android loader integration

The LeviMC organization also publishes:

- Android PreLoader: https://github.com/LiteLDev/preloader-android
- Reviewed snapshot: cc08b40a31471d3e2dedb267f5f17b28da2b0604

Its CMake project requires an Android toolchain, uses C++20 and contains an arm64-v8a build path. Its mod interface is primarily exposed through the pl namespace and a PLGetModRegistration entry point. Some mod lifecycle types are aliased into ll::mod, but that does not make the complete LeviLamina ll API available.

This project must integrate with the launcher/preloader contract deliberately. Do not copy or vendor PreLoader implementation files into this repository unless their licensing and redistribution terms explicitly permit it.

## Intended layers

1. **LeviLamina core** — preserve upstream public behavior and APIs wherever feasible.
2. **Android platform layer** — replace Windows-only process, filesystem, logging, threading, memory and dynamic-library assumptions with Android implementations.
3. **Loader bridge** — connect native library startup and lifecycle to the Android PreLoader contract.
4. **Bedrock runtime adapter** — supply version-specific symbols, layouts, signatures and hooks for the exact Android Minecraft build.
5. **Compatibility surface** — expose the LeviLamina-style APIs that Android mods need, with unsupported functions clearly marked instead of silently stubbed.

## Main technical risks

- Windows-specific code and ABI assumptions are widespread in a mature native loader.
- Android Minecraft is an ARM64 shared-library process, not the Windows executable/server target used by upstream.
- Hooking and symbol resolution must match the exact Minecraft Android build. A hook that is merely syntactically valid can still crash the game.
- The Android PreLoader and LeviLamina have different responsibilities and API surfaces.
- Runtime data for Minecraft 1.26.70 must match the Android client binary. Windows runtime data cannot be reused as though it were Android data.
- The Android launcher must provide the correct permissions, native library loading order and filesystem locations.

## Porting order

1. Keep the NDK ARM64 build reproducible.
2. Inventory upstream source files by platform dependency and separate portable code from Windows-only code.
3. Establish an explicit Android entry point and lifecycle bridge.
4. Port low-risk platform services first: logging, paths, files, clocks and threading.
5. Add version-pinned ARM64 runtime data and validate symbol/signature resolution.
6. Port the hook/trampoline layer and test each hook independently.
7. Bring up a minimal LeviLamina API subset, then expand it with automated tests.
8. Test on-device with the exact Minecraft, Android and LeviLauncher/PreLoader versions before publishing any installable package.
