cmake_minimum_required(VERSION 3.15)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR
        "In-source build detected. Use a separate build folder:\n"
        "  cmake -S . -B build\n"
        "  cmake --build build\n"
        "(delete CMakeCache.txt and CMakeFiles/ from the repo root first)")
endif()

project(game1945 C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(RAYLIB_LOCAL_IMPLIB "${PROJECT_SOURCE_DIR}/lib/raylibdll.lib")
set(RAYLIB_LOCAL_DLL    "${PROJECT_SOURCE_DIR}/lib/raylib.dll")
set(USING_LOCAL_RAYLIB OFF)

if(MSVC AND EXISTS "${RAYLIB_LOCAL_IMPLIB}" AND EXISTS "${RAYLIB_LOCAL_DLL}")
    if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
        message(FATAL_ERROR "The raylib in lib/ is 64-bit: configure with a x64 toolchain.")
    endif()
    add_library(raylib SHARED IMPORTED)
    set_target_properties(raylib PROPERTIES
        IMPORTED_IMPLIB   "${RAYLIB_LOCAL_IMPLIB}"
        IMPORTED_LOCATION "${RAYLIB_LOCAL_DLL}"
        INTERFACE_COMPILE_DEFINITIONS "USE_LIBTYPE_SHARED"
    )
    set(USING_LOCAL_RAYLIB ON)
else()
    find_package(raylib REQUIRED)
endif()

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/*.c")

add_executable(${PROJECT_NAME} ${GAME_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

target_compile_definitions(${PROJECT_NAME} PRIVATE RAYMATH_STATIC_INLINE)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
    target_compile_definitions(${PROJECT_NAME} PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
    target_link_libraries(${PROJECT_NAME} PRIVATE m)
endif()

if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.26)
    set(COPY_DIR_CMD copy_directory_if_different)
else()
    set(COPY_DIR_CMD copy_directory)
endif()

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E ${COPY_DIR_CMD}
            "${PROJECT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    COMMENT "Copying assets"
)

if(USING_LOCAL_RAYLIB)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${RAYLIB_LOCAL_DLL}" "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMENT "Copying raylib.dll"
    )
endif()