#include "odell.h"


/* 9:0ce6 */
void Dirty_Reset(void)
{
    g_dirtyCount = 0;
    g_mergedCount = 0;
}

/* 9:0d00 */
void Dirty_Restore(Dib *dib, Image *backdrop)
{
    u16 i;
    i16 x;
    i16 y;
    i16 h;
    i16 w;

    for (i = 0; i < g_mergedCount; i++) {
        x = g_merged[i].left;
        y = g_merged[i].top;
        h = g_merged[i].bottom - y + 1;
        w = g_merged[i].right - x + 1;
        if (x + w >= SCREEN_W)
            w = SCREEN_W - x;
        if (g_mode == MODE_RULERS) {
            if (y + h >= WINDOW_H)
                h = WINDOW_H - y;
        } else if (y + h >= SCREEN_H)
            h = SCREEN_H - y;
        Img_Draw(dib, backdrop, 0, x, y, w, h, x, y, -1, 0);
    }
    g_dirtyCount = 0;
}

/* 9:0ddc */
void Dirty_RestoreNew(Dib *dib, Image *backdrop)
{
    u16 i;
    i16 x;
    i16 y;
    i16 h;
    i16 w;

    for (i = 0; i < g_dirtyCount; i++) {
        x = g_dirty[i].left;
        y = g_dirty[i].top;
        h = g_dirty[i].bottom - y + 1;
        w = g_dirty[i].right - x + 1;
        if (x + w >= SCREEN_W)
            w = SCREEN_W - x;
        if (g_mode == MODE_RULERS) {
            if (y + h >= WINDOW_H)
                h = WINDOW_H - y;
        } else if (y + h >= SCREEN_H)
            h = SCREEN_H - y;
        Img_Draw(dib, backdrop, 0, x, y, w, h, x, y, -1, 0);
    }
}

/* 9:0eb2 */
void Dirty_Add(RECT rect)
{
    g_dirty[g_dirtyCount] = rect;
    if (rect.bottom > rect.top && rect.right > rect.left)
        g_dirtyCount++;
}

/* 9:0eec */
void Dirty_Merge(void)
{
    RECT common;
    i16 i;
    i16 merged;

    g_mergedCount = 0;
    for (; g_dirtyCount != 0; g_dirtyCount--) {
        merged = 0;
        for (i = g_dirtyCount - 2; i > 0; i--) {
            if (IntersectRect(&common, &g_dirty[i], &g_dirty[g_dirtyCount - 1]) != 0) {
                UnionRect(&g_dirty[i], &g_dirty[i], &g_dirty[g_dirtyCount - 1]);
                merged = 1;
                break;
            }
        }
        if (merged == 0) {
            g_merged[g_mergedCount++] = g_dirty[g_dirtyCount - 1];
        }
    }
}

/* 9:0fb0 */
void Dirty_Show(i16 dc, Dib *dib)
{
    u16 i;
    i16 x;
    i16 y;
    i16 h;
    i16 w;

    for (i = 0; i < g_mergedCount; i++) {
        x = g_merged[i].left;
        y = g_merged[i].top;
        h = g_merged[i].bottom - y + 1;
        w = g_merged[i].right - x + 1;
        Dib_Show(dc, dib, x, y, x, y, w, h);
    }
}
