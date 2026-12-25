#include "odell.h"

u16 g_palette = 0;

/* 2:0acc */
i16 Pal_Load(i16 id, i16 unused, i16 dc)
{
    PaletteFile *riff;
    u16 i;
    i16 found;
    i16 res;
    i16 mem;
    LOGPALETTE *log;
    i16 palette;

    found = FindResource(g_instance, MAKEINTRESOURCE(PAL_ODELL), "PALETTE");
    if (found == 0) {
        L_0af5:
        return 0;
    }
    res = LoadResource(g_instance, found);
    if (res == 0)
        goto L_0af5;
    riff = LockResource(res);
    mem = GlobalAlloc(GMEM_MOVEABLE, (i32)(u16)((riff->pal.palNumEntries + 1 << 2) + 8));
    if (mem == 0) {
        FreeResource(res);
        return 0;
    }
    log = GlobalLock(mem);
    log->palVersion = 0x300;
    log->palNumEntries = riff->pal.palNumEntries;
    for (i = 0; riff->pal.palNumEntries > i; i++) {
        log->palPalEntry[i].peRed = riff->pal.palPalEntry[i].peRed;
        log->palPalEntry[i].peGreen = riff->pal.palPalEntry[i].peGreen;
        log->palPalEntry[i].peBlue = riff->pal.palPalEntry[i].peBlue;
        log->palPalEntry[i].peFlags = 0;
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
