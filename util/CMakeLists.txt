file(GLOB util_modules CONFIGURE_DEPENDS src/*.cppm)

add_library(util)
add_library(aoc::util ALIAS util)
target_sources(util PUBLIC FILE_SET CXX_MODULES FILES ${util_modules})
target_link_libraries(util PUBLIC aoc::fmt)
