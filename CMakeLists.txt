cmake_minimum_required(VERSION 3.21.2)
project(zorkxplorer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_subdirectory(libzork)

add_executable(zorkxplorer
    src/main.cc
    src/options.cc
)

target_include_directories(zorkxplorer PRIVATE libzork/include src)
target_compile_options(zorkxplorer PRIVATE
    -Wall -Wextra -Werror -pedantic -Wold-style-cast
)

target_link_libraries(zorkxplorer PRIVATE zork)
