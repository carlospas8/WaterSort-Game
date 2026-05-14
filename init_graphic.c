#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "init_graphic.h"
#include "textbuf.h"

int screen_width, screen_height;

SDL_Window *window;
SDL_Renderer *renderer;
TTF_Font *Sans24, *Sans16;
text_buffer textinput;

void init_fonts(void) {
  if (TTF_Init() < 0)
    FATAL("TTF_Init: %s\n", TTF_GetError());

  if (!(Sans24 = TTF_OpenFont("Fonts/DejaVuSans.ttf", 24)))
    FATAL("TTF_OpenFont: %s\n", TTF_GetError());

  if (!(Sans16 = TTF_OpenFont("Fonts/DejaVuSans.ttf", 16)))
    FATAL("TTF_OpenFont: %s\n", TTF_GetError());
}

void set_window_dimensions(short columns, short raws, int *width, int *height) {
  *width  = LEFT_OFFSET + (2 * columns - 1) * SQUARE_SIZE + RIGHT_OFFSET;
  *height = TOP_OFFSET + raws * SQUARE_SIZE + BOTTOM_OFFSET;
}

bool init_SDL(short columns, short raws) {
  expand_text_buffer(&textinput, 80);

  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0)
    FATAL("SDL could not initialize! SDL Error: %s\n", SDL_GetError());

  set_window_dimensions(columns, raws, &screen_width, &screen_height);

  init_fonts();

  window = SDL_CreateWindow("Water sort",
                            SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                            screen_width, screen_height,
                            SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN |
                            SDL_WINDOW_RESIZABLE);

  if (window == NULL)
    FATAL("Could not create window: %s\n", SDL_GetError());

  renderer = SDL_CreateRenderer(window, -1,
                                SDL_RENDERER_ACCELERATED |
                                SDL_RENDERER_PRESENTVSYNC);
  if (renderer == NULL)
    FATAL("Could not create renderer: %s\n", SDL_GetError());

  SDL_SetRenderDrawColor(renderer, COLOR_TUPLE(BLACK));
  SDL_RenderClear(renderer);

  return true;
}

void shutdown_SDL(void) {
  if (renderer)
    SDL_DestroyRenderer(renderer);

  if (window)
    SDL_DestroyWindow(window);

  SDL_Quit();
}
