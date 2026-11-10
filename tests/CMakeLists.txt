add_executable(meinhardt_core_tests
    test_core.cpp
)

target_link_libraries(meinhardt_core_tests
    PRIVATE
        meinhardt_core
)

add_test(
    NAME meinhardt_core_tests
    COMMAND meinhardt_core_tests
)
