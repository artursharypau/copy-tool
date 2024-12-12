include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        b514bdc898e2951020cbdca1304b75f5950d1f59
)

FetchContent_MakeAvailable(googletest)
add_library(GTest::GTest INTERFACE IMPORTED)
target_link_libraries(GTest::GTest INTERFACE gtest_main)

file(GLOB_RECURSE COPY_TOOl_TEST "*.cpp")
add_executable(CopyToolTest ${COPY_TOOl_TEST})

target_link_libraries(CopyToolTest PRIVATE GTest::GTest)

# add_test(multiply_gtest CopyToolTest)
