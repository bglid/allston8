#ifndef DESKTOP_DISPLAY_H_
#define DESKTOP_DISPLAY_H_

#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <stdbool.h>

// struct for window context
typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *texture;
} display_t;

// init the screen
bool display_init(display_t *display);

// close the screen
void display_end(display_t *display);

#endif // DESKTOP_DISPLAY_H_
