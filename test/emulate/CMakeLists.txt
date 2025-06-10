set(CMAKE_BUILD_TYPE Debug)

file(
    GLOB_RECURSE EMULATE_TEST_SOURCES
    CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/test/emulate/*.c"
)

# We need to generate these lines for every `test_*.c` we make.
# That way, we can all test them together with `ctest`. See:
# https://honeytreelabs.com/posts/cmake-unity-integration/

foreach(test_file ${EMULATE_TEST_SOURCES})
    get_filename_component(test_name ${test_file} NAME_WE)

    add_executable(${test_name} ${test_file})
    target_link_libraries(${test_name} emulate_lib common unity)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()

# Add spec suite tests
find_program(BASH_EXECUTABLE NAMES bash REQUIRED)

add_test(
    NAME emulator-spec
    COMMAND
        ${BASH_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../spec_suite.sh emulate
)
