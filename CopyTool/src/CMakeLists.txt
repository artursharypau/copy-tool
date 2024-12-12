file(GLOB_RECURSE COPY_TOOl_SRC "*.cpp")
add_executable(CopyTool ${COPY_TOOl_SRC})

add_library(CopyToolLib ${COPY_TOOl_SRC})
target_include_directories(CopyToolLib PUBLIC include)
