#include "chip8.h"
#include "display.h"
#include "input.h"
#include "status.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_timer.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "must pass in path to rom.ch8\n");
  }

  printf("Loading rom: %s \n", argv[1]);

  // init sdl
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
    SDL_Log("Initialization failed! -> %s\n", SDL_GetError());
    SDL_Quit();
    return EXIT_FAILURE;
  }

  // init display
  display_t display = {0};
  if (!display_init(&display)) {
    SDL_Log("display failed! -> %s\n", SDL_GetError());
    display_end(&display);
    SDL_Quit();
    return EXIT_FAILURE;
  }

  // init chip8
  chip8_t chip8;
  // hardcoding config for now
  config_t config;
  config.modern_shift = true;
  config.modern_jump = true;
  // seeding random number generator for 0xC instr.
  srand((unsigned int)time(NULL));
  uint16_t instruction;
  uint16_t pixels[2048];
  if (init_chip8(&chip8, &config) != STATUS_OK) {
    return EXIT_FAILURE;
  }

  if (load_rom(&chip8, argv[1]) != STATUS_OK) {
    return EXIT_FAILURE;
  }

  // TODO: REFACTOR some of this lol
  // chip8 :0
  const uint32_t timer_interval = 1000 / 60;
  uint32_t timer_accumulator = 0;
  uint64_t last_ticks = SDL_GetTicks();
  bool chip8_running = true;
  while (chip8_running) {

    uint64_t start_ticks = SDL_GetTicks();
    timer_accumulator += (start_ticks - last_ticks);
    last_ticks = start_ticks;

    // decrement when the timing threshold of 60hz is passed
    while (timer_accumulator >= timer_interval) {
      update_timers(&chip8);
      timer_accumulator -= timer_interval;
    }

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      // poll until handled then do next
      switch (event.type) {
      case SDL_EVENT_QUIT:
        chip8_running = false;
        printf("Turning off allston8...\n");
        break;
      case SDL_EVENT_KEY_DOWN: {
        uint8_t key = map_key(event.key.scancode);
        if (handle_keyboard_input(&chip8, key, true) != STATUS_OK) {
          break;
        }
      } break;
      case SDL_EVENT_KEY_UP: {
        uint8_t key = map_key(event.key.scancode);
        if (handle_keyboard_input(&chip8, key, false) != STATUS_OK) {
          break;
        }
      } break;
      }
      break;
    }
    // update game state, draw chip8?
    if (fetch(&chip8, &instruction) != STATUS_OK) {
      return EXIT_FAILURE;
    }
    if (decode(&chip8, instruction) != STATUS_OK) {
      return EXIT_FAILURE;
    }

    // drawing what's in the chip8 display?
    draw_display(&chip8, pixels);

    SDL_UpdateTexture(display.texture, NULL, pixels, 64 * sizeof(uint16_t));
    SDL_RenderClear(display.renderer);
    SDL_RenderTexture(display.renderer, display.texture, NULL, NULL);
    SDL_RenderPresent(display.renderer);

    uint64_t end_ticks = SDL_GetTicks();
  }

  // death to screen!
  display_end(&display);
  SDL_Quit();
  return EXIT_SUCCESS;
}
