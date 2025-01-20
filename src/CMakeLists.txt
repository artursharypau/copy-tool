add_executable(
    CopyTool
    CopyTool.cpp
    services/CopyService.cpp
    utils/BufferPool.cpp
    utils/CmdArgsParser.cpp
)

add_library(
    CopyToolLib
    CopyTool.cpp
    services/CopyService.cpp
    utils/BufferPool.cpp
    utils/CmdArgsParser.cpp
)
target_include_directories(CopyToolLib PUBLIC include)
