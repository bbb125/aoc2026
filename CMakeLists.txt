cmake_minimum_required(VERSION 4.5)  # `import std` support
project(aoc26 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# The std module is compiled with add_compile_options() flags but NOT with
# add_compile_definitions(). Anything that has to match between the std module
# and the code importing it (libc++ hardening, sanitizers) goes through
# add_compile_options().
add_compile_options(-Wall -Wextra -pedantic -Werror -Wno-unused-parameter -Wno-missing-field-initializers)
add_compile_options(-Wno-c23-extensions)  # allow #embed in C++
add_compile_options(-fno-omit-frame-pointer -fdiagnostics-color=always)
add_compile_options(-fconstexpr-steps=1000000000)

set(AOC_SANITIZERS "address,undefined" CACHE STRING "Sanitizers for Debug builds, empty to disable")

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG)
    add_compile_options(-ftrivial-auto-var-init=pattern)
    if(AOC_SANITIZERS)
        add_compile_options(-fsanitize=${AOC_SANITIZERS} -fno-optimize-sibling-calls)
        add_link_options(-fsanitize=${AOC_SANITIZERS})
    endif()
else()
    add_compile_options(-ftrivial-auto-var-init=zero)
endif()

if(CMAKE_BUILD_TYPE MATCHES "^(Release|RelWithDebInfo)$")
    add_compile_options(-O3 -mcpu=native)
endif()

# fmt and ctre come from conan: `pixi run conan-install` generates
# build/conan/<preset>/conan_toolchain.cmake, which the presets load.
find_package(fmt REQUIRED)
find_package(ctre REQUIRED)

# `import fmt;`: conan's fmt package has only the headers, so fmt's own module
# unit is vendored in third_party/fmt and built against them. Its includes
# stay private, so nothing can mix `#include <fmt/...>` with the module.
set(AOC_FMT_MODULE_VERSION 12.2.1)
if(NOT fmt_VERSION VERSION_EQUAL AOC_FMT_MODULE_VERSION)
    message(FATAL_ERROR "conan has fmt ${fmt_VERSION}, third_party/fmt/fmt.cppm is from "
                        "${AOC_FMT_MODULE_VERSION}: replace it with src/fmt.cc of ${fmt_VERSION}")
endif()
add_library(fmt_module)
add_library(aoc::fmt ALIAS fmt_module)
target_sources(fmt_module PUBLIC FILE_SET CXX_MODULES FILES third_party/fmt/fmt.cppm)
target_compile_definitions(fmt_module PRIVATE FMT_IMPORT_STD)
target_link_libraries(fmt_module PRIVATE fmt::fmt-header-only)

# aoc_day(<target> <sources>...)
# AOC_INPUT is the absolute path to src/input.txt of the day, so the binary
# finds its input regardless of the working directory.
function(aoc_day target)
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE aoc::util aoc::fmt ctre::ctre)
    target_compile_definitions(${target} PRIVATE AOC_INPUT="${CMAKE_CURRENT_SOURCE_DIR}/src/input.txt")
endfunction()

add_subdirectory(util)

# scripts/new-day.sh appends days below
add_subdirectory(day01)
add_subdirectory(day02)
add_subdirectory(day03)
add_subdirectory(day04)
add_subdirectory(day05)
add_subdirectory(day06)
add_subdirectory(day06)
add_subdirectory(day08)
