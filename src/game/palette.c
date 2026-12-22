#include "odell.h"

u16 g_0094 = 0;

/* 2:0acc */
i16 Pal_Load(i16 a_6, i16 a_8, i16 a_a)
{
    void *v_6;
    u16 v_8;
    i16 v_a;
    i16 v_c;
    i16 v_e;
    void *v_12;
    i16 v_14;

    v_a = FindResource(g_0d06, MAKEINTRESOURCE(133), "PALETTE");
    if (v_a == 0) {
        L_0af5:
        return 0;
    }
    v_c = LoadResource(g_0d06, v_a);
    if (v_c == 0)
        goto L_0af5;
    v_6 = LockResource(v_c);
    v_e = GlobalAlloc(2, (i32)(u16)((*(i16 *)((char *)v_6 + 22) + 1 << 2) + 8));
    if (v_e == 0) {
        FreeResource(v_c);
        return 0;
    }
    v_12 = GlobalLock(v_e);
    *(i16 *)v_12 = 768;
    *(i16 *)((char *)v_12 + 2) = *(i16 *)((char *)v_6 + 22);
    for (v_8 = 0; *(i16 *)((char *)v_6 + 22) > v_8; v_8++) {
        *(char *)((char *)v_12 + 4 + v_8 * 4) = *(char *)((char *)v_6 + 24 + v_8 * 4);
        *(char *)((char *)v_12 + 5 + v_8 * 4) = *(char *)((char *)v_6 + 25 + v_8 * 4);
        *(char *)((char *)v_12 + 6 + v_8 * 4) = *(char *)((char *)v_6 + 26 + v_8 * 4);
        *(char *)((char *)v_12 + 7 + v_8 * 4) = 0;
    }
    FreeResource(v_c);
    v_14 = CreatePalette(v_12);
    UnrealizeObject(v_14);
    if (g_0094 != 0) {
        SelectPalette(a_a, v_14, 0);
        DeleteObject(g_0094);
    } else
        g_0d08 = SelectPalette(a_a, v_14, 0);
    RealizePalette(a_a);
    g_0094 = v_14;
    GlobalUnlock(v_e);
    GlobalFree(v_e);
    return 1;
}

/* 2:0c5a */
i16 Pal_Free(i16 a_6)
{
    if (g_0094 != 0) {
        SelectPalette(a_6, g_0d08, 0);
        DeleteObject(g_0094);
        g_0094 = 0;
        return 1;
    }
    return 0;
}
