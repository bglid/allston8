#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <stdbool.h>

#include "display.h"

bool display_init(display_t *display) {
  if (display == NULL) {
    return false;
  }

  return SDL_CreateWindowAndRenderer("allston8", 640, 320, 0, &display->window,
                                     &display->renderer);
}

void display_end(display_t *display) {
  if (display == NULL) {
    return;
  }
  if (display->renderer) {
    SDL_DestroyRenderer(display->renderer);
  }

  if (display->window) {
    SDL_DestroyWindow(display->window);
  }

  *display = (display_t){0};
}
