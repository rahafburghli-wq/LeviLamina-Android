# Building the Android platform target

## Requirements

- Android SDK
- Android NDK 27.2.12479018 (the CI-pinned version)
- CMake 3.22 or newer
- Ninja (recommended)
- Git

## Configure

Set ANDROID_NDK_HOME to the installed NDK directory, then run:

    cmake -S . -B build/android-arm64 -G Ninja \
      -DCMAKE_TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake" \
      -DANDROID_ABI=arm64-v8a \
      -DANDROID_PLATFORM=android-26 \
      -DCMAKE_BUILD_TYPE=Release

## Build

    cmake --build build/android-arm64 --parallel

This builds the static Android platform utility library. It does not build LeviLamina, create an APK, create a LeviPack or produce a library that can be installed into Minecraft.

## GitHub Actions

The workflow at .github/workflows/android-arm64.yml installs the pinned NDK version, configures the project for arm64-v8a and compiles the same target on every push and pull request.

## Troubleshooting

- If CMake says ANDROID is false, make sure CMAKE_TOOLCHAIN_FILE points to the Android NDK's android.toolchain.cmake.
- If the ABI check fails, use arm64-v8a. Other Android ABIs are not enabled in this project.
- If Android log headers cannot be found, verify that the NDK installation is complete.
