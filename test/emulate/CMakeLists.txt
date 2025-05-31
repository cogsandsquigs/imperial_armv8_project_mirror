file(
    GLOB_RECURSE EMULATE_TEST_SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/test/emulate/*.c"
)

# We need to generate these lines for every `test_*.c` we make.
# That way, we can all test them together with `ctest`. See:
# https://honeytreelabs.com/posts/cmake-unity-integration/

foreach(test_file ${EMULATE_TEST_SOURCES})
    get_filename_component(test_name ${test_file} NAME_WE)

    add_executable(${test_name} ${test_file})
    target_link_libraries(${test_name} emulate common unity)
    target_link_directories(${test_name} PUBLIC ${EMULATE_INCLUDE_DIRS})
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
