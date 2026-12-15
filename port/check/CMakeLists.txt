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

FetchContent_Declare(
    gsl_headers
    GIT_REPOSITORY https://github.com/microsoft/GSL.git
    GIT_TAG v4.2.0
)
FetchContent_GetProperties(gsl_headers)
if(NOT gsl_headers_POPULATED)
    FetchContent_Populate(gsl_headers)
endif()

add_library(levilamina_android_overlay_compile OBJECT
    PreLoaderLifecycleCompileCheck.cpp
    ../src/common/android/ll/api/utils/SystemUtils_android.cpp
    ../src/common/android/ll/api/thread/ThreadName_android.cpp
    ../src/common/android/ll/api/memory/Memory_android.cpp
    ../src/common/android/ll/api/memory/Signature_android.cpp
    ../src/common/android/ll/api/memory/MemoryAllocator_android.cpp
    ../src/common/android/ll/api/memory/Hook_android.cpp
    ../src/common/android/ll/api/memory/Symbol_android.cpp
    ../src/common/android/ll/api/thread/GlobalThreadPauser_android.cpp
    ../src/common/android/ll/api/io/FileUtils_android.cpp
    ../src/common/android/ll/api/io/StdoutRedirector_android.cpp
    ../src/common/android/ll/core/io/Output_android.cpp
    ../src/common/android/ll/core/tweak/MemoryOperators_android.cpp
)

target_compile_features(levilamina_android_overlay_compile PRIVATE cxx_std_23)
target_compile_definitions(levilamina_android_overlay_compile PRIVATE _LIBCPP_STD_VER=23)

target_include_directories(levilamina_android_overlay_compile PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../android/platform/include"
    "${LEVI_SOURCE_DIR}/src/common/common"
    "${LEVI_SOURCE_DIR}/src/client/common"
    "${LEVI_SOURCE_DIR}/src/server/common"
    "${LEVI_SOURCE_DIR}/src/common/android"
    "${LEVI_SOURCE_DIR}/src/client/android"
    "${fmt_headers_SOURCE_DIR}/include"
    "${gsl_headers_SOURCE_DIR}/include"
    "${PRELOADER_ANDROID_SOURCE_DIR}/include"
)

target_compile_options(levilamina_android_overlay_compile PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# Avoid building the optional fmt OS utility library in this declaration-only
# check; the upstream headers only need fmt's include files.


# Link-only native probe for the core output adapter and Android logcat
# library. This is built for arm64-v8a in CI but is not run on the CI host.
add_executable(levilamina_android_output_link_check
    AndroidOutputLinkCheck.cpp
    ../src/common/android/ll/core/io/Output_android.cpp
)

target_compile_features(levilamina_android_output_link_check PRIVATE cxx_std_20)
target_include_directories(levilamina_android_output_link_check PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../../android/platform/include"
    "${LEVI_SOURCE_DIR}/src/common/common"
)
target_link_libraries(levilamina_android_output_link_check PRIVATE
    LeviLaminaAndroid::Platform
)
target_compile_options(levilamina_android_output_link_check PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
