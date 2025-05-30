# We need to generate these 3 lines for every `test_*.c` we make. 
# That way, we can all test them together with `ctest`. See:
# https://honeytreelabs.com/posts/cmake-unity-integration/

add_executable(test_helpers test_helpers.c)
target_link_libraries(test_helpers emulate unity)
add_test(NAME test_helpers COMMAND test_helpers)
