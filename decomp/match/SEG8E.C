#include "ODELL.H"

/* 8:175a */
void far sub_8_175a(Stage far *a_6, Sprite far *a_a, int a_e)
{
    Sprite far *v_6;
    int v_8;

    v_6 = a_a;
    v_8 = v_6->species;
    if (a_e < 0) {
        a_e &= 0x7fff;
        v_6->flip = !v_6->flip;
    }
    if (v_6->f_78 != 0) {
        a_e += v_6->f_78;
        if (Time_Ticks60() == (long)v_6->f_7a)
            v_6->f_78 = 0;
    }
    v_6->f_3c = g_3c34[v_8].image;
    Img_GetRect(v_6->f_3c, a_e, &v_6->cur.f_14);
    Img_GetOrigin(v_6->f_3c, a_e, &v_6->cur.f_08);
    sub_9_0b44(v_6);
    v_6->cur.f_00 = a_e;
    v_6->f_4e = 1;
}

/* 8:1837 */
void far sub_8_1837(Stage far *a_6, Sprite far *a_a, int a_e)
{
    int v_4;

    v_4 = a_a->species;
    if (v_4 < 0 || v_4 > 95)
        return;
    if (g_3c34[a_a->species].used > 0 && a_a->f_74 == 0)
        g_3c34[a_a->species].used--;
    if (g_3c34[a_a->species].used == 0)
        sub_8_1c19(a_a->species);
    if (a_e != 0)
        sub_9_0b13(a_6, a_a);
    else {
        a_a->cur.f_02 = 0;
        a_a->f_74 = 1;
        a_a->f_4e = 1;
    }
}

/* 8:18e5 */
void far Sprites_Init(void)
{
    int v_4;
    int v_6;

    for (v_4 = 0; v_4 < 75; v_4++)
        g_1588[v_4].f_76 = 0;
    g_157e = GlobalAlloc(0, 0x6ae);
    g_3c34 = GlobalLock(g_157e);
    v_6 = FindResource(g_0d04, MAKEINTRESOURCE(0x1b5a), MAKEINTRESOURCE(10));
    g_1586 = LoadResource(g_0d04, v_6);
    g_3c38 = LockResource(g_1586);
    v_6 = FindResource(g_0d04, MAKEINTRESOURCE(128), MAKEINTRESOURCE(10));
    g_1580 = LoadResource(g_0d04, v_6);
    g_1582 = LockResource(g_1580);
    for (v_4 = 0; v_4 < 95; v_4++) {
        g_3c34[v_4].used = 0;
        g_3c34[v_4].count = 0;
        g_3c34[v_4].image = NULL;
        g_3c34[v_4].f_0e = 0;
    }
}

/* 8:19ee */
void far sub_8_19ee(void)
{
    GlobalUnlock(g_157e);
    GlobalFree(g_157e);
    GlobalUnlock(g_1586);
    GlobalUnlock(g_1580);
    FreeResource(g_1586);
    FreeResource(g_1580);
}
