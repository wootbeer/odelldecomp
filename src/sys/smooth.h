/* smooth.h: text at the display's own resolution (smooth.c) */
#ifndef SMOOTH_H
#define SMOOTH_H
#include <stddef.h>
#include <stdint.h>

#define SMOOTH 4                /* times finer than the game's pixels */

/* a pixel of the screen that text is on */
typedef struct {
    uint8_t on, colour, under;  /* the text's colour, and the screen's without it */
    uint8_t cover[SMOOTH * SMOOTH];
} SmoothCell;

extern SmoothCell *smooth_cells;        /* one for each pixel of w32_screen */
extern uint8_t *smooth_rows;            /* the rows that have changed since they were shown */

void smooth_resize(int w, int h);

/* something is drawn at a pixel: the text there is gone */
static inline void smooth_clear(size_t i, int y)
{
    if (smooth_cells && smooth_cells[i].on) {
        smooth_cells[i].on = 0;
        smooth_rows[y] = 1;
    }
}

/* adds a letter to a picture of w x h fine pixels: x is where it starts, base its line */
void smooth_letter(uint8_t *out, int w, int h, float x, int base, int c, int em, int outline, int heavier);
float smooth_advance(int c, int em, int outline);

/* a word in bold letters of `size` pixels, in the middle of a picture (if any); its width */
float smooth_word(uint8_t *out, int w, int h, const char *s, float size);
#endif
