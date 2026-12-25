/* The routines that copy pictures; assembly in the original (decomp/match/BLIT.ASM).
   A row of a picture starts with the first and last columns that aren't the clear colour. */
#include "odell.h"

enum { MIRROR = 1, DOWN = 2 };

/* a whole rectangle, bottom row first in the destination */
/* 5:0fde */
void Blit_Copy(void *src, i32 srcx, i32 srcy, void *dst, i32 dstx, i32 dsty, i32 srcw, i32 dstw, i32 w, i32 h)
{
    u8 *s = (u8 *)src + srcy * srcw + srcx + 4;
    u8 *d = (u8 *)dst + (dsty + h - 1) * dstw + dstx;

    for (; h > 0; h--) {
        memmove(d, s, w);
        s += srcw;
        d -= dstw;
    }
}

static void Blit_Clear(u8 *s, i32 srcx, u8 *d, i32 srcw, i32 dstw, i32 w, i32 h, u8 clear, i16 how)
{
    for (; h > 0; h--) {
        i16 first = ((i16 *)s)[0], last = ((i16 *)s)[1];
        i32 x = srcx, end = srcx + w, i;
        u8 *p = how & MIRROR ? d + w : d;

        if (end > last)
            end = last;
        if (x < first) {
            p += how & MIRROR ? -(first - x) : first - x;
            x = first;
        }
        for (i = x; i < end; i++) {
            if (s[4 + i] != clear)
                *p = s[4 + i];
            p += how & MIRROR ? -1 : 1;
        }
        s += srcw;
        d += how & DOWN ? dstw : -dstw;
    }
}

/* the same without the pixels of the clear colour */
/* 5:105c */
void Blit_Draw(void *src, i32 srcx, i32 srcy, void *dst, i32 dstx, i32 dsty, i32 srcw, i32 dstw, i32 w, i32 h,
    i16 clear)
{
    Blit_Clear((u8 *)src + srcy * srcw, srcx, (u8 *)dst + (dsty + h - 1) * dstw + dstx, srcw, dstw, w, h, (u8)clear,
        0);
}

/* mirrored */
/* 5:110b */
void Blit_DrawFlipped(void *src, i32 srcx, i32 srcy, void *dst, i32 dstx, i32 dsty, i32 srcw, i32 dstw, i32 w, i32 h,
    i16 clear)
{
    Blit_Clear((u8 *)src + srcy * srcw, srcx, (u8 *)dst + (dsty + h - 1) * dstw + dstx, srcw, dstw, w, h, (u8)clear,
        MIRROR);
}

/* top row first */
/* 5:11bd */
void Blit_DrawDown(void *src, i32 srcx, i32 srcy, void *dst, i32 dstx, i32 dsty, i32 srcw, i32 dstw, i32 w, i32 h,
    i16 clear)
{
    Blit_Clear((u8 *)src + srcy * srcw, srcx, (u8 *)dst + (dsty - 1) * dstw + dstx, srcw, dstw, w, h, (u8)clear,
        DOWN);
}
