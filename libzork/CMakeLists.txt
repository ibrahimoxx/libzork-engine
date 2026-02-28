cmake_minimum_required(VERSION 3.21.2)
project(libzork_lib)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_library(YAML_CPP_LIB yaml-cpp REQUIRED)

file(GLOB_RECURSE SRC_FILES "src/*.cc")

add_library(zork SHARED
    ${SRC_FILES}
)

target_include_directories(zork PUBLIC include)
target_include_directories(zork PRIVATE src)

target_compile_options(zork PRIVATE
    -Wall -Wextra -Werror -pedantic -Wold-style-cast
)

target_link_options(zork PRIVATE -Wl,--no-undefined)
target_link_libraries(zork PRIVATE ${YAML_CPP_LIB})
