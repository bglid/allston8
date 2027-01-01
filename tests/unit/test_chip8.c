#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "chip8.h"
#include "status.h"

chip8_t setup_chip8(void) {
  chip8_t test_chip8;
  config_t test_config = {true};
  status_t init_res = init_chip8(&test_chip8, &test_config);
  assert(init_res == STATUS_OK);
  return test_chip8;
}

// removing some boilerplate
status_t fetch_exectute(chip8_t *chip8, uint16_t *instr) {
  if (fetch(chip8, instr) != STATUS_OK) {
    return STATUS_ERR_INVALID;
  }

  if (decode(chip8, *instr) != STATUS_OK) {
    return STATUS_ERR_INVALID;
  }
  return STATUS_OK;
}

static void test_init(void) {
  chip8_t test_chip8 = setup_chip8();

  static_assert(sizeof(test_chip8.memory) == 4096, "memory must be 4kb");
  static_assert(sizeof(test_chip8.display) == (64 * 32),
                "display must be 64 x 32");
  static_assert(sizeof(test_chip8.variable_register) == 16,
                "var register must be 16 bytes");
  assert(test_chip8.program_counter == 0x200);
  assert(test_chip8.i_reg == 0);
  assert(test_chip8.delay_timer == 0);
  assert(test_chip8.sound_timer == 0);
}

static void test_read_rom(void) {
  uint16_t test_instruction;
  chip8_t test_chip8 = setup_chip8();

  const char *filename = ROM_DIR "/1-chip8-logo.ch8";
  status_t load_res = load_rom(&test_chip8, filename);
  assert(load_res == STATUS_OK);
  status_t f1 = fetch(&test_chip8, &test_instruction);
  assert(f1 == STATUS_OK);
  assert(test_instruction == 0x00E0);
}

static void test_fetch(void) {
  uint16_t test_instr = 0;
  chip8_t test_chip8 = setup_chip8();
  test_chip8.memory[0x200] = 0x00;
  test_chip8.memory[0x201] = 0xE0;
  test_chip8.memory[0x202] = 0x1F;
  test_chip8.memory[0x203] = 0xFF;

  // good fetches
  status_t res1 = fetch(&test_chip8, &test_instr);
  assert(res1 == STATUS_OK);
  assert(test_instr == 0x00E0);

  status_t res2 = fetch(&test_chip8, &test_instr);
  assert(res2 == STATUS_OK);
  assert(test_instr == 0x1FFF);

  // bad fetch!
  status_t bad_res1 = fetch(&test_chip8, NULL);
  assert(bad_res1 == STATUS_ERR_NULL);

  // pc oob
  test_chip8.program_counter = 5000;
  status_t bad_res2 = fetch(&test_chip8, &test_instr);
  assert(bad_res2 == STATUS_ERR_INVALID);
}

// UNIT TESTS FOR INSTRUCTION DECODES & EXCECUTIONS
static void test_clear_screen(void) {
  chip8_t test_chip8 = setup_chip8();
  uint16_t clear_screen = 0x00E0;
  memset(test_chip8.display, 3, sizeof(test_chip8.display));
  uint8_t expected[64 * 32] = {0};

  status_t decode_res = decode(&test_chip8, clear_screen);
  assert(decode_res == STATUS_OK);
  assert(memcmp(test_chip8.display, expected, sizeof(test_chip8.display)) == 0);
}

static void test_jump(void) {
  uint16_t jump1 = 0x1400;
  uint16_t jump2 = 0x1AAA;

  chip8_t test_chip8 = setup_chip8();
  status_t decode_res1 = decode(&test_chip8, jump1);
  assert(decode_res1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x0400);

  status_t decode_res2 = decode(&test_chip8, jump2);
  assert(decode_res2 == STATUS_OK);
  assert(test_chip8.program_counter == 0x0AAA);
}

static void test_subroutine(void) {
  // testing this out using fetch
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();
  test_chip8.memory[0x200] = 0x14;
  test_chip8.memory[0x201] = 0x00;
  test_chip8.memory[0x400] = 0x2B;
  test_chip8.memory[0x401] = 0xBB;
  test_chip8.memory[0xBBB] = 0x00;
  test_chip8.memory[0xBBC] = 0xEE;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x0400);

  status_t ex2 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex2 == STATUS_OK);
  assert(test_chip8.program_counter == 0x0BBB);
  uint16_t stack_return_addr;
  assert(peek(&test_chip8.stack, &stack_return_addr) == STATUS_OK);
  assert(stack_return_addr == 0x402);

  status_t ex3 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex3 == STATUS_OK);
  assert(test_chip8.program_counter == 0x0402);
  assert(test_chip8.stack.data[test_chip8.stack.stack_pointer] == 0x0);
}
static void test_set_add_v(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();
  test_chip8.memory[0x200] = 0x61;
  test_chip8.memory[0x201] = 0x00;
  test_chip8.memory[0x202] = 0x71;
  test_chip8.memory[0x203] = 0x01;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == 0x0);

  status_t ex2 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex2 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == 0x1);
}

static void test_skip_conditional(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  // setup for 0x3, 0x4, 0x5, & 0x9
  test_chip8.memory[0x200] = 0x31;
  test_chip8.memory[0x201] = 0x00;
  test_chip8.memory[0x204] = 0x41;
  test_chip8.memory[0x205] = 0x01;
  test_chip8.memory[0x208] = 0x52;
  test_chip8.memory[0x209] = 0x30;
  test_chip8.memory[0x20C] = 0x94;
  test_chip8.memory[0x20D] = 0x50;

  // 0x3 test skip
  test_chip8.variable_register[0x1] = 0x00;
  uint16_t start_pc = test_chip8.program_counter;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert((test_chip8.program_counter - start_pc) == 4);
  assert(test_chip8.program_counter == 0x204);

  // 0x4, not equal
  test_chip8.variable_register[0x1] = 0x00;
  start_pc = test_chip8.program_counter;
  status_t ex2 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex2 == STATUS_OK);
  assert((test_chip8.program_counter - start_pc) == 4);
  assert(test_chip8.program_counter == 0x208);

  // 0x5, x & y equal
  test_chip8.variable_register[0x2] = 0x01;
  test_chip8.variable_register[0x3] = 0x01;
  start_pc = test_chip8.program_counter;
  status_t ex3 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex3 == STATUS_OK);
  assert((test_chip8.program_counter - start_pc) == 4);
  assert(test_chip8.program_counter == 0x20C);

  // 0x9, x != y
  test_chip8.variable_register[0x4] = 0x02;
  test_chip8.variable_register[0x5] = 0x01;
  start_pc = test_chip8.program_counter;
  status_t ex4 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex4 == STATUS_OK);
  assert((test_chip8.program_counter - start_pc) == 4);
  assert(test_chip8.program_counter == 0x210);
}

static void test_jump_w_offset(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();
  test_chip8.config.modern_jump = true;

  // modern first
  test_chip8.memory[0x200] = 0xB1;
  test_chip8.memory[0x201] = 0x11;

  test_chip8.variable_register[0x1] = 0x01;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x112);

  // older config
  test_chip8 = setup_chip8();
  test_chip8.config.modern_jump = false;

  // modern first
  test_chip8.memory[0x200] = 0xB1;
  test_chip8.memory[0x201] = 0x11;

  test_chip8.variable_register[0x0] = 0x02;

  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x113);
}

static void test_key_skips(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  //
  test_chip8.memory[0x200] = 0xE0;
  test_chip8.memory[0x201] = 0x9E;
  test_chip8.memory[0x204] = 0xE1;
  test_chip8.memory[0x205] = 0xA1;

  // not skipping
  test_chip8.memory[0x208] = 0xE2;
  test_chip8.memory[0x20A] = 0x9E;
  test_chip8.memory[0x20B] = 0xE3;
  test_chip8.memory[0x20C] = 0xA1;

  test_chip8.variable_register[0x0] = 0x0A;
  test_chip8.variable_register[0x1] = 0x0B;
  test_chip8.variable_register[0x2] = 0x00;
  test_chip8.variable_register[0x3] = 0x01;

  // pressing key A
  test_chip8.keys[0x0A] = 1;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x204);

  // not pressing key B
  test_chip8.keys[0x0B] = 0;
  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x208);

  // not  pressing key 0
  test_chip8.keys[0x00] = 0;
  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x20A);

  // pressing key 1
  test_chip8.keys[0x01] = 1;
  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x20C);
}

static void test_timers(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0xF0;
  test_chip8.memory[0x201] = 0x07;
  test_chip8.memory[0x202] = 0xF1;
  test_chip8.memory[0x203] = 0x15;
  test_chip8.memory[0x204] = 0xF2;
  test_chip8.memory[0x205] = 0x18;

  test_chip8.variable_register[0x0] = 0xFF;
  test_chip8.variable_register[0x1] = 0xAA;
  test_chip8.variable_register[0x2] = 0xBB;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x0] == 0x0);

  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.delay_timer == 0xAA);

  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.sound_timer == 0xBB);
}

static void test_get_key(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  //
  test_chip8.memory[0x200] = 0xF0;
  test_chip8.memory[0x201] = 0x0A;
  test_chip8.memory[0x202] = 0xF1;
  test_chip8.memory[0x203] = 0x0A;

  test_chip8.variable_register[0x0] = 0xFF;
  test_chip8.variable_register[0x1] = 0xFF;

  // No key pressed
  assert(fetch_exectute(&test_chip8, &test_instruction) == STATUS_OK);
  assert(test_chip8.program_counter == 0x200);

  // pressing key A (holding)
  test_chip8.keys[0xA] = 1;
  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x200);
  assert(test_chip8.variable_register[0x0] == 0xFF);

  // remaining held...
  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x200);
  assert(test_chip8.variable_register[0x0] == 0xFF);

  // releasing
  test_chip8.keys[0xA] = 0;
  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x0] == 0xA);
  assert(test_chip8.program_counter == 0x202);

  // no key pressed yet
  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x202);
  assert(test_chip8.variable_register[0x0] == 0xA);
  assert(test_chip8.variable_register[0x1] == 0xFF);

  // pressing key B (holding)
  test_chip8.keys[0xB] = 1;
  status_t ex2 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex2 == STATUS_OK);
  assert(test_chip8.program_counter == 0x202);
  assert(test_chip8.variable_register[0x1] == 0xFF);

  // release
  test_chip8.keys[0xB] = 0;
  ex2 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex2 == STATUS_OK);
  assert(test_chip8.program_counter == 0x204);
  assert(test_chip8.variable_register[0x1] == 0xB);
}

static void test_font_char(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0xF1;
  test_chip8.memory[0x201] = 0x29;
  test_chip8.memory[0x202] = 0xF2;
  test_chip8.memory[0x203] = 0x29;

  test_chip8.variable_register[0x1] = 0x0A;
  test_chip8.variable_register[0x2] = 0xFF;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.i_reg == 0x50 + 50);

  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.i_reg == 0x50 + 75);
}

static void test_load_unload_mem(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8 = setup_chip8();

  test_chip8.memory[0x200] = 0xF1;
  test_chip8.memory[0x201] = 0x55;
  test_chip8.memory[0x202] = 0xF2;
  test_chip8.memory[0x203] = 0x65;

  test_chip8.variable_register[0x1] = 0xAA;
  test_chip8.variable_register[0x2] = 0x00;

  // mem fixture for test
  test_chip8.memory[test_chip8.i_reg + 2] = 0xBB;

  status_t ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.memory[test_chip8.i_reg + 1] == 0xAA);

  ex1 = fetch_exectute(&test_chip8, &test_instruction);
  assert(ex1 == STATUS_OK);
  assert(test_chip8.variable_register[0x2] == 0xBB);
}

int main(void) {
  test_init();
  test_read_rom();
  test_fetch();
  test_clear_screen();
  test_jump();
  test_subroutine();
  test_set_add_v();
  test_skip_conditional();
  test_jump_w_offset();
  test_key_skips();
  test_timers();
  test_get_key();
  test_font_char();
  test_load_unload_mem();
  return 0;
}
