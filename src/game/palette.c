#include "odell.h"

u16 g_palette = 0;

/* 2:0acc */
i16 Pal_Load(i16 id, i16 unused, i16 dc)
{
    void *riff;
    u16 i;
    i16 found;
    i16 res;
    i16 mem;
    void *log;
    i16 palette;

    found = FindResource(g_instance, MAKEINTRESOURCE(133), "PALETTE");
    if (found == 0) {
        L_0af5:
        return 0;
    }
    res = LoadResource(g_instance, found);
    if (res == 0)
        goto L_0af5;
    riff = LockResource(res);
    mem = GlobalAlloc(2, (i32)(u16)((*(i16 *)((char *)riff + 22) + 1 << 2) + 8));
    if (mem == 0) {
        FreeResource(res);
        return 0;
    }
    log = GlobalLock(mem);
    *(i16 *)log = 768;
    *(i16 *)((char *)log + 2) = *(i16 *)((char *)riff + 22);
    for (i = 0; *(i16 *)((char *)riff + 22) > i; i++) {
        *(char *)((char *)log + 4 + i * 4) = *(char *)((char *)riff + 24 + i * 4);
        *(char *)((char *)log + 5 + i * 4) = *(char *)((char *)riff + 25 + i * 4);
        *(char *)((char *)log + 6 + i * 4) = *(char *)((char *)riff + 26 + i * 4);
        *(char *)((char *)log + 7 + i * 4) = 0;
    }
    FreeResource(res);
    palette = CreatePalette(log);
    UnrealizeObject(palette);
    if (g_palette != 0) {
        SelectPalette(dc, palette, 0);
        DeleteObject(g_palette);
    } else
        g_oldPalette = SelectPalette(dc, palette, 0);
    RealizePalette(dc);
    g_palette = palette;
    GlobalUnlock(mem);
    GlobalFree(mem);
    return 1;
}

/* 2:0c5a */
i16 Pal_Free(i16 dc)
{
    if (g_palette != 0) {
        SelectPalette(dc, g_oldPalette, 0);
        DeleteObject(g_palette);
        g_palette = 0;
        return 1;
    }
    return 0;
}
