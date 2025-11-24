cmake_minimum_required(VERSION 3.30)
project(CopyToolSln LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(_ITERATOR_DEBUG_LEVEL=0)

    add_compile_options("-fsanitize=address" "-g")
    add_link_options("-fsanitize=address")

    add_compile_options(-fsanitize=undefined)
    add_link_options(-fsanitize=undefined)
endif()

enable_testing()

add_subdirectory(test)
add_subdirectory(src)
