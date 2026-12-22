#include "ODELL.H"

unsigned g_157e;
unsigned g_1580;
POINT far *g_1582;
unsigned g_1586;
Sprite g_1588[75];
SpriteRes far *g_3c34;
int far *g_3c38;

/* 8:1418 */
void far sub_8_1418(Stage far *a_6, Sprite far *a_a, int a_e)
{
    if (*a_a->image <= a_e)
        a_e = 0;
    a_a->anim = a_e;
    a_a->f_56 = a_a->image[a_e];
    a_a->f_58 = a_a->image[a_e + 1];
    sub_8_175a(a_6, a_a, a_a->image[a_a->f_56]);
    sub_8_153d(a_a);
}

/* 8:149e */
int far sub_8_149e(Stage far *a_6, Sprite far *a_a)
{
    Sprite far *v_6;

    v_6 = a_a;
    if (Time_Ticks60() < v_6->f_6c)
        return 1;
    v_6->f_56++;
    if (v_6->f_56 < v_6->f_58) {
        sub_8_175a(a_6, v_6, v_6->image[v_6->f_56]);
        sub_8_153d(v_6);
        return 1;
    }
    if (v_6->f_70 != 0) {
        sub_8_1837(a_6, v_6, 0);
        v_6->f_74 = 1;
        return 1;
    }
    return 0;
}

/* 8:153d */
void far sub_8_153d(Sprite far *a_6)
{
    int v_4;
    int v_6;
    int far *v_a;
    long v_e;
    long v_12;
    int v_14;
    int v_16;

    v_14 = a_6->anim << 1;
    v_16 = a_6->species;
    v_a = g_3c38 + v_16 * 18 + v_14;
    v_4 = *v_a;
    v_a++;
    v_6 = *v_a;
    if (v_14 == 2)
        v_12 = v_16 == 20 ? (long)((unsigned)(500 - g_0ce0) / 50) : (long)((v_4 >> 1) * (-1));
    else {
        v_e = v_6 - v_4 + 1;
        v_12 = (long)rand() % v_e;
    }
    a_6->f_6c = Time_Ticks60() + v_12 + (long)v_4;
}

/* 8:1605 */
Sprite far * far sub_8_1605(Stage far *a_6, int a_a, POINT a_c, int a_10, int a_12, int a_14)
{
    Sprite far *v_6;

    if (a_a < 0 || a_a > 95) {
        L_161e:
        return 0;
    }
    sub_8_1a32(a_a);
    if (g_3c34[a_a].image == NULL)
        goto L_161e;
    (g_3c34[a_a].used)++;
    v_6 = sub_9_08b2(a_6, NULL, a_14);
    if (v_6 != NULL) {
        v_6->f_3c = g_3c34[a_a].image;
        v_6->image = g_3c34[a_a].frames;
        v_6->cur.f_02 = 1;
        v_6->cur.pos = a_c;
        SetRect(&v_6->cur.f_14, 0, 0, 0, 0);
        v_6->flip = a_10;
        v_6->species = a_a;
        sub_8_175a(a_6, v_6, 0);
        v_6->f_40 = g_1582[a_a].x;
        v_6->f_42 = g_1582[a_a].y;
        v_6->f_44 = Img_CellWidth(v_6->f_3c, 0);
        sub_9_0cab(v_6);
    }
    return v_6;
}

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

/* 8:1a32 */
int far sub_8_1a32(int a_6)
{
    int v_4;

    v_4 = 0;
    if (a_6 == 20)
        g_3c34[a_6].f_10 = 1;
    else
        g_3c34[a_6].f_10 = 0;
    if (a_6 == 20) {
        sub_8_1cd8();
        if (g_3c34[a_6].image == NULL) {
            g_3c34[a_6].image = g_0dcd;
            g_3c34[a_6].frames = (int far *)g_0dd1;
        }
        return 1;
    }
    if (g_3c34[a_6].image != NULL)
        v_4 = 1;
    if (v_4 == 0) {
        g_3c34[a_6].image = NULL;
        g_3c34[a_6].res = LoadResource(g_0d04, FindResource(g_0d04, (LPSTR)(unsigned)(a_6 + 0xbb8), MAKEINTRESOURCE(10)));
        if (g_3c34[a_6].res != 0) {
            g_3c34[a_6].frames = LockResource(g_3c34[a_6].res);
            g_3c34[a_6].image = Res_Lock(g_0d02, (LPSTR)(unsigned)(a_6 + 0x7d0), "IMAGE");
            if (g_3c34[a_6].image == NULL) {
                GlobalUnlock(g_3c34[a_6].res);
                FreeResource(g_3c34[a_6].res);
            } else {
                g_3c34[a_6].count = g_3c34[a_6].image->count;
                v_4 = 1;
            }
        }
    }
    return v_4;
}

/* 8:1c19 */
void far sub_8_1c19(unsigned a_6)
{
    void far *v_6;

    v_6 = MAKELONG(0, a_6);
    if (g_3c34[a_6].image != NULL) {
        if (a_6 != 20) {
            Res_Free(g_3c34[a_6].image);
            GlobalUnlock(g_3c34[a_6].res);
            FreeResource(g_3c34[a_6].res);
        }
        g_3c34[a_6].image = NULL;
        g_3c34[a_6].frames = NULL;
    }
}

/* 8:1cd8 */
void far sub_8_1cd8(void)
{
    g_1582[20].x = (Img_CellWidth(g_0dcd, 0) >> 2) * 3;
    g_1582[20].y = Img_CellHeight(g_0dcd, 0) >> 1;
}
