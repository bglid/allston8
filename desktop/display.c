#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_video.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include "display.h"

bool display_init(display_t *display) {
  if (display == NULL) {
    return false;
  }

  if (!SDL_CreateWindowAndRenderer("allston8", 640, 320, 0, &display->window,
                                   &display->renderer)) {
    return false;
  }
  display->texture =
      SDL_CreateTexture(display->renderer, SDL_PIXELFORMAT_RGB565,
                        SDL_TEXTUREACCESS_STREAMING, 64, 32);
  if (!display->texture) {
    SDL_DestroyRenderer(display->renderer);
    SDL_DestroyWindow(display->window);
    SDL_Quit();
    return false;
  }

  SDL_SetTextureScaleMode(display->texture, SDL_SCALEMODE_NEAREST);
  return true;
}

void display_end(display_t *display) {
  if (display == NULL) {
    return;
  }

  if (display->texture) {
    SDL_DestroyTexture(display->texture);
  }

  if (display->renderer) {
    SDL_DestroyRenderer(display->renderer);
  }

  if (display->window) {
    SDL_DestroyWindow(display->window);
  }

  *display = (display_t){0};
}
