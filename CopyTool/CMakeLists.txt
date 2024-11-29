project("CopySln")
file(GLOB_RECURSE COPYTOOl_SRC "src/*.cpp")
add_executable(CopyTool ${COPYTOOl_SRC})
