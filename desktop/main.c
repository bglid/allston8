#include "chip8.h"
#include "display.h"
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
  uint64_t timer_ticks = SDL_GetTicks();
  bool chip8_running = true;
  while (chip8_running) {

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      // poll until handled then do next
      switch (event.type) {
      case SDL_EVENT_QUIT:
        chip8_running = false;
        printf("Turning off allston8...\n");
        break;
      case SDL_EVENT_KEY_DOWN:
      case SDL_EVENT_KEY_UP:
        break;
      }
    }
    // update game state, draw chip8?
    if (fetch(&chip8, &instruction) != STATUS_OK) {
      return EXIT_FAILURE;
    }
    if (decode(&chip8, instruction) != STATUS_OK) {
      return EXIT_FAILURE;
    }
    // drawing what's in the chip8 display?
    for (size_t i = 0; i < 2048; i++) {
      pixels[i] = chip8.display[i] ? 0x8841 : 0x0000;
    }
    SDL_UpdateTexture(display.texture, NULL, pixels, 64 * sizeof(uint16_t));
    SDL_RenderClear(display.renderer);
    SDL_RenderTexture(display.renderer, display.texture, NULL, NULL);
    SDL_RenderPresent(display.renderer);

    uint64_t curr_time = SDL_GetTicks();
  }

  // death to screen!
  display_end(&display);
  SDL_Quit();
  return EXIT_SUCCESS;
}
