#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "chip8.h"
#include "status.h"

// NOTE: for viz, placing all arithmetic instrs in separate file

// removing some boilerplate
chip8_t setup_chip8(void) {
  chip8_t test_chip8;
  config_t test_config = {true};
  status_t init_res = init_chip8(&test_chip8, &test_config);
  assert(init_res == STATUS_OK);
  return test_chip8;
}

status_t fetch_exectute(chip8_t *chip8, uint16_t *instr) {
  if (fetch(chip8, instr) != STATUS_OK) {
    return STATUS_ERR_INVALID;
  }

  if (decode(chip8, *instr) != STATUS_OK) {
    return STATUS_ERR_INVALID;
  }
  return STATUS_OK;
}

static void test_set(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x20;

  test_chip8.variable_register[0x1] = 0x00;
  test_chip8.variable_register[0x2] = 0x0F;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == 0x0F);
  assert(test_chip8.variable_register[0x1] ==
         test_chip8.variable_register[0x2]);
}

static void test_or(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x21;

  test_chip8.variable_register[0x1] = 0x0F;
  test_chip8.variable_register[0x2] = 0x80;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == 0x8F);
  assert(test_chip8.variable_register[0x1] !=
         test_chip8.variable_register[0x2]);
}

static void test_and(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x22;

  test_chip8.variable_register[0x1] = 0x0F;
  test_chip8.variable_register[0x2] = 0x81;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == 0x01);
  assert(test_chip8.variable_register[0x1] !=
         test_chip8.variable_register[0x2]);
}

static void test_xor(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x23;

  test_chip8.variable_register[0x1] = 0x0F;
  test_chip8.variable_register[0x2] = 0x8F;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == 0x80);
  assert(test_chip8.variable_register[0x1] !=
         test_chip8.variable_register[0x2]);
}

static void test_add(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x24;
  test_chip8.memory[0x202] = 0x83;
  test_chip8.memory[0x203] = 0x44;

  test_chip8.variable_register[0x1] = 0x01;
  test_chip8.variable_register[0x2] = 0x02;
  test_chip8.variable_register[0x3] = 0xFF;
  test_chip8.variable_register[0x4] = 0x01;
  test_chip8.variable_register[0xF] = 0x1;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == 0x03);
  assert(test_chip8.variable_register[0x1] !=
         test_chip8.variable_register[0x2]);

  assert(test_chip8.variable_register[0xF] == 0);

  // carry flag test
  status_t ex2 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex2 == STATUS_OK);
  assert(test_chip8.variable_register[0x3] == 0x00);
  assert(test_chip8.variable_register[0x3] !=
         test_chip8.variable_register[0x4]);

  assert(test_chip8.variable_register[0xF] == 1);
}

static void test_subtract5(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x25;
  test_chip8.memory[0x202] = 0x83;
  test_chip8.memory[0x203] = 0x45;

  test_chip8.variable_register[0x1] = 0x01;
  test_chip8.variable_register[0x2] = 0x02;
  test_chip8.variable_register[0x3] = 0xFF;
  test_chip8.variable_register[0x4] = 0x01;
  test_chip8.variable_register[0xF] = 0x1;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  // will underflow
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == (0xFF));
  assert(test_chip8.variable_register[0x1] !=
         test_chip8.variable_register[0x2]);

  assert(test_chip8.variable_register[0xF] == 0);

  // won't underflow
  status_t ex2 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex2 == STATUS_OK);
  assert(test_chip8.variable_register[0x3] == 0xFE);
  assert(test_chip8.variable_register[0x3] !=
         test_chip8.variable_register[0x4]);

  assert(test_chip8.variable_register[0xF] == 1);
}

static void test_subtract7(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x27;
  test_chip8.memory[0x202] = 0x83;
  test_chip8.memory[0x203] = 0x47;

  test_chip8.variable_register[0x1] = 0x01;
  test_chip8.variable_register[0x2] = 0x02;
  test_chip8.variable_register[0x3] = 0xFF;
  test_chip8.variable_register[0x4] = 0x01;
  test_chip8.variable_register[0xF] = 0x0;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  // won't underflow
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == (0x01));
  assert(test_chip8.variable_register[0x1] !=
         test_chip8.variable_register[0x2]);

  assert(test_chip8.variable_register[0xF] == 1);

  // will underflow
  status_t ex2 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex2 == STATUS_OK);
  assert(test_chip8.variable_register[0x3] == 0x02);
  assert(test_chip8.variable_register[0x3] !=
         test_chip8.variable_register[0x4]);

  assert(test_chip8.variable_register[0xF] == 0);
}

static void test_shift_r(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  // modern first
  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x26;

  test_chip8.variable_register[0x1] = 0x01;
  test_chip8.variable_register[0x2] = 0x02;
  test_chip8.variable_register[0xF] = 0x0;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == (0x00));
  assert(test_chip8.variable_register[0x2] == (0x02));

  assert(test_chip8.variable_register[0xF] == 1);

  // older config
  test_instruction = 0x0;
  test_chip8 = setup_chip8();
  test_chip8.config.modern_shift = false;

  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x26;

  test_chip8.variable_register[0x1] = 0x03;
  test_chip8.variable_register[0x2] = 0x02;
  test_chip8.variable_register[0xF] = 0x1;

  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == (0x01));
  assert(test_chip8.variable_register[0x2] == (0x02));

  assert(test_chip8.variable_register[0xF] == 0);
}

static void test_shift_l(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  // modern first
  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x2E;

  test_chip8.variable_register[0x1] = 0x03;
  test_chip8.variable_register[0x2] = 0x02;
  test_chip8.variable_register[0xF] = 0x1;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == (0x06));
  assert(test_chip8.variable_register[0x2] == (0x02));

  assert(test_chip8.variable_register[0xF] == 0);

  // older config
  test_instruction = 0x0;
  test_chip8 = setup_chip8();
  test_chip8.config.modern_shift = false;

  test_chip8.memory[0x200] = 0x81;
  test_chip8.memory[0x201] = 0x2E;

  test_chip8.variable_register[0x1] = 0x03;
  test_chip8.variable_register[0x2] = 0x81;
  test_chip8.variable_register[0xF] = 0x0;

  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == (0x02));
  assert(test_chip8.variable_register[0x2] == (0x81));

  assert(test_chip8.variable_register[0xF] == 1);
}

static void test_add_to_i(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0xF1;
  test_chip8.memory[0x201] = 0x1E;

  test_chip8.i_reg = 0x1;
  test_chip8.variable_register[0x1] = 0x1;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);

  assert(test_chip8.i_reg == 0x2);
}

static void test_decimal_conversion(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  // modern first
  test_chip8.memory[0x200] = 0xF0;
  test_chip8.memory[0x201] = 0x33;

  test_chip8.variable_register[0x0] = 156;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.memory[test_chip8.i_reg] == 0x1);
  assert(test_chip8.memory[test_chip8.i_reg + 1] == 0x5);
  assert(test_chip8.memory[test_chip8.i_reg + 2] == 0x6);
}

int main(void) {
  test_set();
  test_or();
  test_and();
  test_xor();
  test_add();
  test_subtract5();
  test_subtract7();
  test_shift_r();
  test_shift_l();
  test_add_to_i();
  test_decimal_conversion();
  return 0;
}
