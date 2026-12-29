include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(zeno_tests
core/pixelbuffer_tests.cpp
core/actions/undo_stack_tests.cpp
core/documents/document_tests.cpp
core/io/image_io_tests.cpp
core/logging/log_tests.cpp
core/math/color_tests.cpp
core/math/line_tests.cpp
core/math/point_tests.cpp
core/tools/eraser_tool_tests.cpp
core/tools/pencil_tool_tests.cpp
)

target_link_libraries(zeno_tests PRIVATE core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(zeno_tests)
