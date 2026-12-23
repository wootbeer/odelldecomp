/* smooth.c: text at the display's own resolution.
 *
 * The game's screen is 512 pixels wide, and its small letters are one pixel thick. Enlarged on a big or a fine display
 * they are thin and jagged. So each text is kept a second time, from the letters' outlines, SMOOTH times finer than the
 * screen: every pixel that text is on has a cell with the finer picture, the colour, and what is below. port_main.c
 * draws the cells over the enlarged screen. Whatever is drawn on a pixel later drops its cell (at() in w32_draw.c).
 */
#include <stdlib.h>
#include <string.h>

#include "smooth.h"
#include "font_outline.h"

#if defined __GNUC__
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "vendor/stb_truetype.h"

SmoothCell *smooth_cells;
uint8_t *smooth_rows;

void smooth_resize(int w, int h)
{
    free(smooth_cells);
    free(smooth_rows);
    smooth_cells = (SmoothCell *)calloc((size_t)w * h, sizeof *smooth_cells);
    smooth_rows = (uint8_t *)malloc((size_t)h);
    if (!smooth_cells || !smooth_rows) {
        free(smooth_cells);
        free(smooth_rows);
        smooth_cells = NULL;
        smooth_rows = NULL;
        return;
    }
    memset(smooth_rows, 1, (size_t)h);
}

static stbtt_fontinfo *font(int outline)
{
    static stbtt_fontinfo fonts[3];
    static int state[3];

    if (!state[outline])
        state[outline] = stbtt_InitFont(&fonts[outline], outlines[outline], 0) ? 1 : -1;
    return state[outline] > 0 ? &fonts[outline] : NULL;
}

/* Windows' code page 1252 */
static int unicode(int c)
{
    static const unsigned short high[32] = {
        0x20ac, '?', 0x201a, 0x0192, 0x201e, 0x2026, 0x2020, 0x2021, 0x02c6, 0x2030, 0x0160, 0x2039, 0x0152, '?', 0x017d, '?',
        '?', 0x2018, 0x2019, 0x201c, 0x201d, 0x2022, 0x2013, 0x2014, 0x02dc, 0x2122, 0x0161, 0x203a, 0x0153, '?', 0x017e, 0x0178};

    c &= 255;
    return c < 32 ? ' ' : c >= 128 && c < 160 ? high[c - 128] : c;
}

float smooth_advance(int c, int em, int outline)
{
    stbtt_fontinfo *f = font(outline);
    int advance, left;

    if (!f)
        return 0;
    stbtt_GetCodepointHMetrics(f, unicode(c), &advance, &left);
    return advance * stbtt_ScaleForMappingEmToPixels(f, (float)(em * SMOOTH));
}

typedef struct { short x, y, w, h; uint8_t *pix; char made; } Drawn;

void smooth_letter(uint8_t *out, int w, int h, float x, int base, int c, int em, int outline, int heavier)
{
    static struct { int em, outline, heavier; Drawn d[256]; } kept[8];
    stbtt_fontinfo *f = font(outline);
    Drawn *d;
    int i, px, py, left;

    if (!f)
        return;
    c &= 255;
    for (i = 0; i < 8 && kept[i].em; i++)
        if (kept[i].em == em && kept[i].outline == outline && kept[i].heavier == heavier)
            break;
    if (i == 8)
        return;
    kept[i].em = em;
    kept[i].outline = outline;
    kept[i].heavier = heavier;
    d = &kept[i].d[c];
    if (!d->made) {
        float s = stbtt_ScaleForMappingEmToPixels(f, (float)(em * SMOOTH));
        int x0, y0, x1, y1;
        d->made = 1;
        stbtt_GetCodepointBitmapBox(f, unicode(c), s, s, &x0, &y0, &x1, &y1);
        if (x1 > x0 && y1 > y0) {
            d->x = (short)x0;
            d->y = (short)y0;
            d->w = (short)(x1 - x0 + heavier);
            d->h = (short)(y1 - y0);
            d->pix = (uint8_t *)calloc((size_t)d->w * d->h, 1);
            if (d->pix)
                stbtt_MakeCodepointBitmap(f, d->pix, x1 - x0, y1 - y0, d->w, s, s, unicode(c));
            for (py = 0; d->pix && heavier && py < d->h; py++)       /* one fine pixel more to the right */
                for (px = d->w - 1; px > 0; px--)
                    if (d->pix[py * d->w + px] < d->pix[py * d->w + px - 1])
                        d->pix[py * d->w + px] = d->pix[py * d->w + px - 1];
        }
    }
    if (!d->pix)
        return;
    left = (int)(x + 1000.5f) - 1000 + d->x;
    for (py = 0; py < d->h; py++) {
        int oy = base + d->y + py;
        if (oy < 0 || oy >= h)
            continue;
        for (px = 0; px < d->w; px++) {
            int ox = left + px;
            uint8_t v = d->pix[py * d->w + px];
            if (ox >= 0 && ox < w && out[oy * w + ox] < v)
                out[oy * w + ox] = v;
        }
    }
}

float smooth_word(uint8_t *out, int w, int h, const char *s, float size)
{
    stbtt_fontinfo *f = font(1);
    float scale, wide = 0, x;
    int i, advance, left, x0, y0, x1, y1, top, bottom, px, py;

    if (!f)
        return 0;
    scale = stbtt_ScaleForMappingEmToPixels(f, size);
    for (i = 0; s[i]; i++) {
        stbtt_GetCodepointHMetrics(f, unicode(s[i]), &advance, &left);
        wide += advance * scale;
    }
    if (!out)
        return wide;
    stbtt_GetCodepointBitmapBox(f, 'H', scale, scale, &x0, &top, &x1, &bottom);
    x = (w - wide) / 2;
    for (i = 0; s[i]; i++) {
        uint8_t *pix;
        float at = x - (float)(int)x;
        stbtt_GetCodepointHMetrics(f, unicode(s[i]), &advance, &left);
        stbtt_GetCodepointBitmapBoxSubpixel(f, unicode(s[i]), scale, scale, at, 0, &x0, &y0, &x1, &y1);
        pix = x1 > x0 && y1 > y0 ? (uint8_t *)calloc((size_t)(x1 - x0) * (y1 - y0), 1) : NULL;
        if (pix) {
            stbtt_MakeCodepointBitmapSubpixel(f, pix, x1 - x0, y1 - y0, x1 - x0, scale, scale, at, 0, unicode(s[i]));
            for (py = y0; py < y1; py++)
                for (px = x0; px < x1; px++) {
                    int ox = (int)x + px, oy = (h - top) / 2 + py;
                    uint8_t v = pix[(py - y0) * (x1 - x0) + px - x0];
                    if (ox >= 0 && ox < w && oy >= 0 && oy < h && out[oy * w + ox] < v)
                        out[oy * w + ox] = v;
                }
            free(pix);
        }
        x += advance * scale;
    }
    return wide;
}
