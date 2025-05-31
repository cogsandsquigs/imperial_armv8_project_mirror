file(
    GLOB_RECURSE COMMON_TEST_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/test/common/*.c"
)

# We need to generate these lines for every `test_*.c` we make.
# That way, we can all test them together with `ctest`. See:
# https://honeytreelabs.com/posts/cmake-unity-integration/

foreach(test_file ${COMMON_TEST_SOURCES})
    get_filename_component(test_name ${test_file} NAME_WE)

    add_executable(${test_name} ${test_file})
    target_link_libraries(${test_name} common unity)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
