cmake_minimum_required(VERSION 3.5)

project(CopyToolSln)

file(GLOB_RECURSE COPY_TOOl_SRC "src/*.cpp")

add_executable(CopyTool ${COPY_TOOl_SRC})
