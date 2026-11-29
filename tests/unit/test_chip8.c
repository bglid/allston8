#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "chip8.h"
#include "status.h"

static void test_init(void) {
  chip8_t test_chip8;
  status_t init_res = init_chip8(&test_chip8);
  assert(init_res == STATUS_OK);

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

static void test_fetch(void) {
  uint16_t test_instr = 0;
  chip8_t test_chip8;
  status_t init_res = init_chip8(&test_chip8);
  assert(init_res == STATUS_OK);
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
  uint16_t clear_screen = 0x00E0;
  chip8_t test_chip8;
  // arbitrarily set screen values for test
  status_t init_res = init_chip8(&test_chip8);
  assert(init_res == STATUS_OK);
  memset(test_chip8.display, 3, sizeof(test_chip8.display));

  status_t decode_res = decode(&test_chip8, clear_screen);
  uint8_t expected[64 * 32] = {0};
  assert(decode_res == STATUS_OK);
  assert(memcmp(test_chip8.display, expected, sizeof(test_chip8.display)) == 0);
}

static void test_jump(void) {
  uint16_t jump1 = 0x1400;
  uint16_t jump2 = 0x1AAA;
  chip8_t test_chip8;
  status_t init_res = init_chip8(&test_chip8);
  assert(init_res == STATUS_OK);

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
  chip8_t test_chip8;
  status_t init_res = init_chip8(&test_chip8);
  assert(init_res == STATUS_OK);
  test_chip8.memory[0x200] = 0x14;
  test_chip8.memory[0x201] = 0x00;
  test_chip8.memory[0x400] = 0x2B;
  test_chip8.memory[0x401] = 0xBB;
  test_chip8.memory[0xBBB] = 0x00;
  test_chip8.memory[0xBBC] = 0xEE;

  status_t f1 = fetch(&test_chip8, &test_instruction);
  assert(f1 == STATUS_OK);
  status_t decode_res1 = decode(&test_chip8, test_instruction);
  assert(decode_res1 == STATUS_OK);
  assert(test_chip8.program_counter == 0x0400);

  status_t f2 = fetch(&test_chip8, &test_instruction);
  assert(f2 == STATUS_OK);
  status_t decode_res2 = decode(&test_chip8, test_instruction);
  assert(decode_res2 == STATUS_OK);
  assert(test_chip8.program_counter == 0x0BBB);
  uint16_t stack_return_addr;
  assert(peek(&test_chip8.stack, &stack_return_addr) == STATUS_OK);
  assert(stack_return_addr == 0x402);

  status_t f3 = fetch(&test_chip8, &test_instruction);
  assert(f3 == STATUS_OK);
  status_t decode_res3 = decode(&test_chip8, test_instruction);
  assert(decode_res3 == STATUS_OK);
  assert(test_chip8.program_counter == 0x0402);
  assert(test_chip8.stack.data[test_chip8.stack.stack_pointer] == 0x0);
}
static void test_set_add_v(void) {
  uint16_t test_instruction = 0x0;
  chip8_t test_chip8;
  status_t init_res = init_chip8(&test_chip8);
  assert(init_res == STATUS_OK);
  test_chip8.memory[0x200] = 0x61;
  test_chip8.memory[0x201] = 0x00;
  test_chip8.memory[0x202] = 0x71;
  test_chip8.memory[0x203] = 0x01;

  status_t f1 = fetch(&test_chip8, &test_instruction);
  assert(f1 == STATUS_OK);
  status_t decode_res1 = decode(&test_chip8, test_instruction);
  assert(decode_res1 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == 0x0);

  status_t f2 = fetch(&test_chip8, &test_instruction);
  assert(f2 == STATUS_OK);
  status_t decode_res2 = decode(&test_chip8, test_instruction);
  assert(decode_res2 == STATUS_OK);
  assert(test_chip8.variable_register[0x1] == 0x1);
}

// static void test_display(void) {
//   chip8_t test_chip8;
//   status_t init_res = init_chip8(&test_chip8);
//   assert(init_res == STATUS_OK);
//
//   // random drawning
//   test_chip8.i_reg = 0x300;
//   test_chip8.memory[0x300] = 0xF0;
//   test_chip8.memory[0x301] = 0x80;
//   test_chip8.memory[0x302] = 0xE0;
// }

static void test_read_rom(void) {
  chip8_t test_chip8;
  uint16_t test_instruction;
  status_t init_res = init_chip8(&test_chip8);
  assert(init_res == STATUS_OK);

  const char *filename = ROM_DIR "/1-chip8-logo.ch8";
  status_t load_res = load_rom(&test_chip8, filename);
  assert(load_res == STATUS_OK);
  status_t f1 = fetch(&test_chip8, &test_instruction);
  assert(f1 == STATUS_OK);
  assert(test_instruction == 0x00E0);
}

int main(void) {
  test_init();
  test_fetch();
  test_clear_screen();
  test_jump();
  test_subroutine();
  test_set_add_v();
  // test_display();
  test_read_rom();
  return 0;
}
