#ifndef __HDFONT_H__
#define __HDFONT_H__

#include <SDL/SDL.h>

// Full-resolution text (640x480), DejaVu Sans Mono Bold: cells of
// HDFONT_CELL_W x HDFONT_CELL_H pixels, ASCII and Latin-1, antialiased
// over the cell's background colour.
#define HDFONT_CELL_W 12
#define HDFONT_CELL_H 24

// s: UTF-8, nul-terminated. fg/bg: RGB565 (the console surface's format).
void hd_draw_string(SDL_Surface *surface, const char *s, int x, int y,
                    unsigned short fg, unsigned short bg);

#endif
