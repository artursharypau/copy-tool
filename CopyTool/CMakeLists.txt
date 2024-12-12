cmake_minimum_required(VERSION 3.5)
project(CopyToolSln LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

file(GLOB_RECURSE COPY_TOOl_SRC "src/*.cpp")
add_executable(CopyTool ${COPY_TOOl_SRC})

add_subdirectory(test)
