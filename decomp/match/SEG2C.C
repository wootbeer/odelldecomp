#include "ODELL.H"

unsigned g_palette = 0;
unsigned g_oldPalette;

/* 2:0acc */
int far Pal_Load(int id, int unused, int dc)
{
    void far *riff;
    unsigned i;
    int found;
    int res;
    int mem;
    void far *log;
    int palette;

    found = FindResource(g_instance, MAKEINTRESOURCE(133), "PALETTE");
    if (found == 0) {
        L_0af5:
        return 0;
    }
    res = LoadResource(g_instance, found);
    if (res == 0)
        goto L_0af5;
    riff = LockResource(res);
    mem = GlobalAlloc(2, (long)(unsigned)((*(int far *)((char far *)riff + 22) + 1 << 2) + 8));
    if (mem == 0) {
        FreeResource(res);
        return 0;
    }
    log = GlobalLock(mem);
    *(int far *)log = 768;
    *(int far *)((char far *)log + 2) = *(int far *)((char far *)riff + 22);
    for (i = 0; *(int far *)((char far *)riff + 22) > i; i++) {
        *(char far *)((char far *)log + 4 + i * 4) = *(char far *)((char far *)riff + 24 + i * 4);
        *(char far *)((char far *)log + 5 + i * 4) = *(char far *)((char far *)riff + 25 + i * 4);
        *(char far *)((char far *)log + 6 + i * 4) = *(char far *)((char far *)riff + 26 + i * 4);
        *(char far *)((char far *)log + 7 + i * 4) = 0;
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
int far Pal_Free(int dc)
{
    if (g_palette != 0) {
        SelectPalette(dc, g_oldPalette, 0);
        DeleteObject(g_palette);
        g_palette = 0;
        return 1;
    }
    return 0;
}
