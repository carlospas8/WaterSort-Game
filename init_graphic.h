#ifndef UIDEFS_H_
#define UIDEFS_H_

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "textbuf.h"

extern TTF_Font *Sans24, *Sans16;

static const short TOP_OFFSET    = 30;
static const short BOTTOM_OFFSET = 300;
static const short LEFT_OFFSET   = 20;
static const short RIGHT_OFFSET  = 30;
static const short SQUARE_SIZE   = 35;

static const SDL_Color BLACK     = {0, 0, 0, 255};
static const SDL_Color WHITE     = {255, 255, 255, 255};

#define COLOR_TUPLE(color) ((color).r), ((color).g), ((color).b), ((color).a)

extern text_buffer textinput;

void init_fonts(void);

void set_window_dimensions(short columns, short raws, int *width, int *height);

void shutdown_SDL(void);

bool init_SDL(short columns, short raws);


extern SDL_Window *window;
extern SDL_Renderer *renderer;

#endif // UIDEFS_H_
