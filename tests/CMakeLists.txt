add_executable(test_stack unit/test_stack.c)
target_link_libraries(test_stack PRIVATE chip8_core)

add_test(NAME stack COMMAND test_stack)
