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
