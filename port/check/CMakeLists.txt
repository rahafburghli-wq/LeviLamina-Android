include(FetchContent)

FetchContent_Declare(
    fmt_headers
    GIT_REPOSITORY https://github.com/fmtlib/fmt.git
    GIT_TAG 11.2.0
)
FetchContent_GetProperties(fmt_headers)
if(NOT fmt_headers_POPULATED)
    FetchContent_Populate(fmt_headers)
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
    "\${CMAKE_CURRENT_SOURCE_DIR}/include"
    "\${LEVI_SOURCE_DIR}/src/common/common"
    "\${LEVI_SOURCE_DIR}/src/client/common"
    "\${LEVI_SOURCE_DIR}/src/server/common"
    "\${LEVI_SOURCE_DIR}/src/common/android"
    "\${LEVI_SOURCE_DIR}/src/client/android"
    "\${fmt_headers_SOURCE_DIR}/include"
)

target_compile_options(levilamina_android_overlay_compile PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# Avoid building the optional fmt OS utility library in this declaration-only
# check; the upstream headers only need fmt's include files.
