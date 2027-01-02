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

status_t display_cleanup(display_t *display) {
  display_end(display);
  SDL_Quit();
  return EXIT_FAILURE;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "must pass in path to rom.ch8\n");
    return EXIT_FAILURE;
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
    return display_cleanup(&display);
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
    return display_cleanup(&display);
  }

  if (load_rom(&chip8, argv[1]) != STATUS_OK) {
    return display_cleanup(&display);
  }

  // TODO: REFACTOR some of this.
  // chip8 :0
  const uint64_t timer_interval = 1000000000ULL / 60;
  uint64_t timer_accumulator = 0;

  // TODO: Make this configurable
  const uint64_t cpu_interval = 1000000000ULL / 1000;
  uint64_t cpu_accumulator = 0;

  uint64_t last_ticks = SDL_GetTicksNS();
  bool chip8_running = true;
  bool redraw = timer_accumulator >= timer_interval;
  while (chip8_running) {
    uint64_t start_ticks = SDL_GetTicksNS();
    timer_accumulator += (start_ticks - last_ticks);
    cpu_accumulator += (start_ticks - last_ticks);
    last_ticks = start_ticks;

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      // poll until handled then do next
      switch (event.type) {
      case SDL_EVENT_QUIT:
        printf("Turning off allston8...\n");
        display_end(&display);
        SDL_Quit();
        return EXIT_SUCCESS;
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
    }
    while (cpu_accumulator >= cpu_interval) {
      // update game state at a rate of 700 Hz
      if (fetch(&chip8, &instruction) != STATUS_OK) {
        return display_cleanup(&display);
      }
      if (decode(&chip8, instruction) != STATUS_OK) {
        return display_cleanup(&display);
      }
      cpu_accumulator -= cpu_interval;
    }

    redraw = timer_accumulator >= timer_interval;
    // decrement when the timing threshold of 60hz is passed
    while (timer_accumulator >= timer_interval) {
      update_timers(&chip8);
      timer_accumulator -= timer_interval;
    }

    // drawing what's in the chip8 display if redraw
    if (redraw) {
      draw_display(&chip8, pixels);
      SDL_UpdateTexture(display.texture, NULL, pixels, 64 * sizeof(uint16_t));
      SDL_RenderClear(display.renderer);
      SDL_RenderTexture(display.renderer, display.texture, NULL, NULL);
      SDL_RenderPresent(display.renderer);
    }
  }

  display_cleanup(&display);
  return EXIT_SUCCESS;
}
