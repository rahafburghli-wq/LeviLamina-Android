find_library(ANDROID_LOG_LIBRARY log REQUIRED)

add_library(levilamina_android_platform STATIC
    src/Log.cpp
)

add_library(LeviLaminaAndroid::Platform ALIAS levilamina_android_platform)

target_include_directories(levilamina_android_platform
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(levilamina_android_platform PUBLIC cxx_std_20)

target_compile_options(levilamina_android_platform
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

target_link_libraries(levilamina_android_platform
    PUBLIC
        ${ANDROID_LOG_LIBRARY}
)

set_target_properties(levilamina_android_platform PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)
