cmake_minimum_required(VERSION 3.22)

project(LeviLaminaAndroid LANGUAGES CXX)

if(NOT ANDROID)
    message(FATAL_ERROR
        "This repository's native target must be configured with the Android NDK toolchain.")
endif()

if(NOT CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a")
    message(FATAL_ERROR
        "Only arm64-v8a is enabled for the initial Android port. "
        "Received: ${CMAKE_ANDROID_ARCH_ABI}")
endif()

if(CMAKE_SIZEOF_VOID_P AND NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "The Android target must use a 64-bit ABI.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(android/platform)


# Compile the original Android platform implementations against a pinned
# LeviLamina header snapshot. This is a source-compatibility check only; it does
# not build or link the complete loader/runtime.
set(LEVI_SOURCE_DIR "" CACHE PATH "Path to a LeviLamina source checkout")
set(PRELOADER_ANDROID_SOURCE_DIR "" CACHE PATH "Path to an Android PreLoader source checkout")
if(LEVI_SOURCE_DIR)
    if(NOT EXISTS "${LEVI_SOURCE_DIR}/src/common/common/ll/api/utils/SystemUtils.h")
        message(FATAL_ERROR "LEVI_SOURCE_DIR does not point to a LeviLamina source tree")
    endif()
    if(NOT EXISTS "${PRELOADER_ANDROID_SOURCE_DIR}/include/pl/memory/Hook.hpp")
        message(FATAL_ERROR "PRELOADER_ANDROID_SOURCE_DIR must point to PreLoader Android 0.2.3 or compatible")
    endif()
    add_subdirectory(port/check)
endif()
