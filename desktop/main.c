#include "display.h"
#include <SDL3/SDL_init.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;

  // init sdl
  if (!SDL_Init(SDL_INIT_VIDEO)) {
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

  // chip8 :0

  // death to screen!
  SDL_Quit();
  return EXIT_SUCCESS;
}
