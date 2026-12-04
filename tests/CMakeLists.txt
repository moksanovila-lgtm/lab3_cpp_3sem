include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
    GIT_SHALLOW    TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(lab3_tests
    test_graph.cpp
    test_partial_order.cpp
    test_graph_model.cpp
)

target_link_libraries(lab3_tests PRIVATE
    lab3_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(lab3_tests)