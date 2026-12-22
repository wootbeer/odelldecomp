#include "ODELL.H"

unsigned g_0094 = 0;
unsigned g_0d08;

/* 2:0acc */
int far Pal_Load(int a_6, int a_8, int a_a)
{
    void far *v_6;
    unsigned v_8;
    int v_a;
    int v_c;
    int v_e;
    void far *v_12;
    int v_14;

    v_a = FindResource(g_0d06, MAKEINTRESOURCE(133), "PALETTE");
    if (v_a == 0) {
        L_0af5:
        return 0;
    }
    v_c = LoadResource(g_0d06, v_a);
    if (v_c == 0)
        goto L_0af5;
    v_6 = LockResource(v_c);
    v_e = GlobalAlloc(2, (long)(unsigned)((*(int far *)((char far *)v_6 + 22) + 1 << 2) + 8));
    if (v_e == 0) {
        FreeResource(v_c);
        return 0;
    }
    v_12 = GlobalLock(v_e);
    *(int far *)v_12 = 768;
    *(int far *)((char far *)v_12 + 2) = *(int far *)((char far *)v_6 + 22);
    for (v_8 = 0; *(int far *)((char far *)v_6 + 22) > v_8; v_8++) {
        *(char far *)((char far *)v_12 + 4 + v_8 * 4) = *(char far *)((char far *)v_6 + 24 + v_8 * 4);
        *(char far *)((char far *)v_12 + 5 + v_8 * 4) = *(char far *)((char far *)v_6 + 25 + v_8 * 4);
        *(char far *)((char far *)v_12 + 6 + v_8 * 4) = *(char far *)((char far *)v_6 + 26 + v_8 * 4);
        *(char far *)((char far *)v_12 + 7 + v_8 * 4) = 0;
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
int far Pal_Free(int a_6)
{
    if (g_0094 != 0) {
        SelectPalette(a_6, g_0d08, 0);
        DeleteObject(g_0094);
        g_0094 = 0;
        return 1;
    }
    return 0;
}
