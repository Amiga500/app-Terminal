#include "hdfont.h"
#include "hdfont_data.h"

// Index of a code point in hdfont_data: 32-126, then 160-255. -1: none.
static int glyph_index(unsigned cp)
{
    if (cp >= 32 && cp <= 126)
        return (int)cp - 32;
    if (cp >= 160 && cp <= 255)
        return 95 + (int)cp - 160;
    return -1;
}

// Next code point of a UTF-8 string; a byte that does not start a valid
// sequence is taken as Latin-1 (as the old 8-bit font drew it).
static unsigned next_cp(const unsigned char **p)
{
    const unsigned char *s = *p;
    unsigned c = *s++;
    int n = 0;
    if (c >= 0xF0 && c < 0xF8)
        n = 3, c &= 0x07;
    else if (c >= 0xE0)
        n = 2, c &= 0x0F;
    else if (c >= 0xC0)
        n = 1, c &= 0x1F;
    unsigned cp = c;
    for (int i = 0; i < n; i++) {
        if ((s[i] & 0xC0) != 0x80) {
            unsigned first = **p;
            *p = *p + 1;
            return first;
        }
        cp = (cp << 6) | (s[i] & 0x3F);
    }
    *p = s + n;
    return cp;
}

static unsigned short blend565(unsigned short bg, unsigned short fg, unsigned a)
{
    if (a == 0)
        return bg;
    if (a >= 255)
        return fg;
    unsigned br = bg >> 11, bgg = (bg >> 5) & 63, bb = bg & 31;
    unsigned fr = fg >> 11, fgg = (fg >> 5) & 63, fb = fg & 31;
    unsigned r = br + (((int)fr - (int)br) * (int)a + 127) / 255;
    unsigned g = bgg + (((int)fgg - (int)bgg) * (int)a + 127) / 255;
    unsigned b = bb + (((int)fb - (int)bb) * (int)a + 127) / 255;
    return (unsigned short)((r << 11) | (g << 5) | b);
}

static void draw_glyph(SDL_Surface *surface, int gi, int x, int y,
                       unsigned short fg, unsigned short bg)
{
    const unsigned char *g = hdfont_data[gi];
    unsigned short *pix = (unsigned short *)surface->pixels;
    int pitch = surface->pitch >> 1;
    for (int row = 0; row < HDFONT_H; row++) {
        int py = y + row;
        if (py < 0 || py >= surface->h)
            continue;
        for (int col = 0; col < HDFONT_W; col++) {
            int px = x + col;
            unsigned a = g[row * HDFONT_W + col];
            if (a == 0 || px < 0 || px >= surface->w)
                continue;
            pix[py * pitch + px] = blend565(bg, fg, a);
        }
    }
}

void hd_draw_string(SDL_Surface *surface, const char *s, int x, int y,
                    unsigned short fg, unsigned short bg)
{
    const unsigned char *p = (const unsigned char *)s;
    while (*p) {
        unsigned cp = next_cp(&p);
        int gi = glyph_index(cp);
        if (gi < 0 && cp > 32)
            gi = glyph_index('?');
        if (gi >= 0)
            draw_glyph(surface, gi, x, y, fg, bg);
        x += HDFONT_CELL_W;
    }
}
