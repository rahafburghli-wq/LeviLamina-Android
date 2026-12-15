include(FetchContent)

set(FMT_DOC OFF CACHE BOOL "" FORCE)
set(FMT_TEST OFF CACHE BOOL "" FORCE)
set(FMT_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    fmt
    GIT_REPOSITORY https://github.com/fmtlib/fmt.git
    GIT_TAG 11.2.0
)
FetchContent_Declare(
    expected_lite
    GIT_REPOSITORY https://github.com/martinmoene/expected-lite.git
    GIT_TAG v0.8.0
)
FetchContent_Declare(
    boost_pfr
    GIT_REPOSITORY https://github.com/boostorg/pfr.git
    GIT_TAG boost-1.88.0
)
FetchContent_Declare(
    magic_enum
    GIT_REPOSITORY https://github.com/Neargye/magic_enum.git
    GIT_TAG v0.9.7
)

FetchContent_MakeAvailable(fmt)
FetchContent_GetProperties(expected_lite)
if(NOT expected_lite_POPULATED)
    FetchContent_Populate(expected_lite)
endif()
FetchContent_GetProperties(boost_pfr)
if(NOT boost_pfr_POPULATED)
    FetchContent_Populate(boost_pfr)
endif()
FetchContent_GetProperties(magic_enum)
if(NOT magic_enum_POPULATED)
    FetchContent_Populate(magic_enum)
endif()

add_library(levilamina_android_overlay_compile OBJECT
    ../src/common/android/ll/api/utils/SystemUtils_android.cpp
    ../src/common/android/ll/api/thread/ThreadName_android.cpp
    ../src/common/android/ll/api/memory/Memory_android.cpp
    ../src/common/android/ll/api/io/FileUtils_android.cpp
)

target_compile_features(levilamina_android_overlay_compile PRIVATE cxx_std_23)
target_compile_definitions(levilamina_android_overlay_compile PRIVATE _LIBCPP_STD_VER=23)

target_include_directories(levilamina_android_overlay_compile PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${LEVI_SOURCE_DIR}/src/common/common"
    "${LEVI_SOURCE_DIR}/src/client/common"
    "${LEVI_SOURCE_DIR}/src/server/common"
    "${LEVI_SOURCE_DIR}/src/common/android"
    "${LEVI_SOURCE_DIR}/src/client/android"
    "${expected_lite_SOURCE_DIR}/include"
    "${boost_pfr_SOURCE_DIR}/include"
    "${magic_enum_SOURCE_DIR}/include"
)

target_link_libraries(levilamina_android_overlay_compile PRIVATE fmt::fmt)

target_compile_options(levilamina_android_overlay_compile PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
