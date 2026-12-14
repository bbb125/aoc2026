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

# fmt, ctre, unordered_dense and svector come from conan: `pixi run conan-install` generates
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

# `import ankerl.unordered_dense;`: same story as fmt, the module unit is
# vendored and built against conan's headers, with `import std` inside.
find_package(unordered_dense REQUIRED)
set(AOC_UNORDERED_DENSE_MODULE_VERSION 5.4.0)
if(NOT unordered_dense_VERSION VERSION_EQUAL AOC_UNORDERED_DENSE_MODULE_VERSION)
    message(FATAL_ERROR "conan has unordered_dense ${unordered_dense_VERSION}, "
                        "third_party/unordered_dense/unordered_dense.cppm is from "
                        "${AOC_UNORDERED_DENSE_MODULE_VERSION}: replace it with "
                        "src/ankerl.unordered_dense.cpp of ${unordered_dense_VERSION}")
endif()
add_library(unordered_dense_module)
add_library(aoc::unordered_dense ALIAS unordered_dense_module)
target_sources(unordered_dense_module PUBLIC FILE_SET CXX_MODULES FILES
               third_party/unordered_dense/unordered_dense.cppm)
target_compile_definitions(unordered_dense_module PRIVATE ANKERL_UNORDERED_DENSE_STD_MODULE=1)
target_link_libraries(unordered_dense_module PRIVATE unordered_dense::unordered_dense)

# `import ankerl.svector;`: svector has no upstream module, so
# third_party/svector/svector.cppm is a small wrapper over conan's header.
find_package(svector REQUIRED)
add_library(svector_module)
add_library(aoc::svector ALIAS svector_module)
target_sources(svector_module PUBLIC FILE_SET CXX_MODULES FILES third_party/svector/svector.cppm)
target_link_libraries(svector_module PRIVATE svector::svector)

# aoc_day(<target> <sources>...)
# AOC_INPUT is the absolute path to src/input.txt of the day, so the binary
# finds its input regardless of the working directory.
function(aoc_day target)
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE aoc::util aoc::fmt aoc::unordered_dense aoc::svector ctre::ctre)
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
add_subdirectory(day07)
add_subdirectory(day08)
add_subdirectory(day10)
