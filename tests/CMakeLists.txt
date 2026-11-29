# builds out unit tests following naming convention
function(add_unit_test name)
  add_executable(test_${name} unit/test_${name}.c)
  target_link_libraries(test_${name} PRIVATE chip8_core)
  target_compile_definitions(test_${name}
                             PRIVATE ROM_DIR="${PROJECT_SOURCE_DIR}/tests/roms")
  add_test(NAME ${name} COMMAND test_${name})
endfunction()

add_unit_test(stack)
add_unit_test(chip8)
add_unit_test(arithmetic)
