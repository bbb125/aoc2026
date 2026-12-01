# cmake -DREPLY_DIR=<build>/.cmake/api/v1/reply -P fix-file-api-reply.cmake
#
# CMake 4.5.1 writes the abstract `@cmake_cxx_std` target (the std module for
# `import std`) with sources that refer to sourceGroups[0], but without a
# sourceGroups array. CLion 2026.2 fails on that ("CMake File API: Index: 0")
# and loads no targets at all. Add the missing source group.
file(GLOB replies "${REPLY_DIR}/target-@cmake_cxx_std-*.json")
foreach(reply IN LISTS replies)
    file(READ "${reply}" json)
    string(JSON groups ERROR_VARIABLE missing GET "${json}" sourceGroups)
    string(JSON count ERROR_VARIABLE no_sources LENGTH "${json}" sources)
    if(NOT missing OR no_sources OR count EQUAL 0)
        continue()  # already fine
    endif()
    math(EXPR last "${count} - 1")
    set(indexes "")
    foreach(i RANGE ${last})
        list(APPEND indexes ${i})
    endforeach()
    list(JOIN indexes "," indexes)
    string(JSON json SET "${json}" sourceGroups
        "[{\"name\": \"Source Files\", \"sourceIndexes\": [${indexes}]}]")
    file(WRITE "${reply}" "${json}")
endforeach()
