#include "odell.h"


/* 2:0c96 */
void *Res_Lock(u16 a_6, char *a_8, char *a_c)
{
    i16 v_4;
    i16 v_6;

    v_4 = FindResource(a_6, a_8, a_c);
    if (v_4 != 0) {
        v_6 = LoadResource(a_6, v_4);
        if (v_6 != 0)
            return LockResource(v_6);
    }
    return 0;
}

/* 2:0ce2 */
void Res_Free(void *a_6)
{
    GlobalUnlock(GlobalHandle(a_6));
    FreeResource(GlobalHandle(a_6));
}

/* 2:0d0e */
i16 Img_CellHeight(Image *a_6, i16 a_a)
{
    ImgFrame *v_6;

    v_6 = &a_6[0].frame[a_a & 0x7fff];
    return v_6->f_00;
}

/* The index may have its top bit set, for a mirrored frame: in 16 bits, a frame being 24 bytes, it fell away. */

/* 2:0d40 */
i16 Img_CellWidth(Image *a_6, i16 a_a)
{
    ImgFrame *v_6;

    v_6 = &a_6[0].frame[a_a & 0x7fff];
    return v_6->width;
}

/* 2:0d73 */
void Img_GetOrigin(Image *a_6, i16 a_a, i16 *a_c)
{
    ImgFrame *v_6;

    v_6 = &a_6[0].frame[a_a & 0x7fff];
    *a_c = v_6->x;
    a_c[1] = v_6->y;
}

/* 2:0db8 */
void Img_GetRect(Image *a_6, i16 a_a, i16 *a_c)
{
    ImgFrame *v_6;

    v_6 = &a_6[0].frame[a_a & 0x7fff];
    a_c[1] = v_6->f_0e;
    a_c[3] = v_6->h;
    *a_c = v_6->f_0c;
    a_c[2] = v_6->w;
}

/* 2:0e19 */
i16 sub_2_0e19(Dib *a_6, Image *a_a, i16 a_e, i16 a_10, i16 a_12, i16 a_14, i16 a_16, i16 a_18, i16 a_1a, i16 a_1c, i16 a_1e)
{
    ImgFrame *v_6;
    char *v_a;
    u8 *v_e;
    u16 v_10;

    if (a_10 < 0 || a_10 > 512 || a_12 < 0 || a_12 > 342)
        return 0;
    v_6 = &a_a[0].frame[a_e];
    v_a = (char *)a_a + v_6->bits;
    if (a_1e != 0)
        a_18 = a_18 + (v_6->width - (v_6->w + v_6->x));
    else
        a_18 += v_6->x;
    a_1a += v_6->y;
    if (a_14 == 0)
        a_14 = v_6->w;
    if (a_16 == 0)
        a_16 = v_6->h;
    if (v_6->h < a_16 + a_12)
        a_16 = v_6->h - a_12;
    if (v_6->w < a_14 + a_10)
        a_14 = v_6->w - a_10;
    if ((i32)a_1a >= a_6->bmi.biHeight || a_1a + a_16 < 0 || (i32)a_18 >= a_6->bmi.biWidth || a_18 + a_14 < 0)
        return -1;
    if (a_18 < 0) {
        a_14 += a_18;
        a_18 = 0;
    }
    if ((i32)(a_18 + a_14) > a_6->bmi.biWidth)
        a_14 = LOWORD(a_6->bmi.biWidth) - a_18;
    if (a_1a < 0) {
        a_16 += a_1a;
        a_1a = 0;
    }
    if ((i32)(a_1a + a_16) > a_6->bmi.biHeight)
        a_16 = LOWORD(a_6->bmi.biHeight) - a_1a;
    v_10 = (i16)a_6->bmi.biHeight - (a_1a + a_16);
    v_e = a_6->bits;
    if (a_14 > 0 && a_16 > 0) {
        if (a_1c >= 0) {
            if (a_1e != 0)
                sub_5_110b(v_a, a_10, a_12, v_e, a_18, (i32)v_10, v_6->f_04, a_6->bmi.biWidth, a_14, a_16, a_1c);
            else
                sub_5_105c(v_a, a_10, a_12, v_e, a_18, (i32)v_10, v_6->f_04, a_6->bmi.biWidth, a_14, a_16, a_1c);
        } else
            sub_5_0fde(v_a, a_10, a_12, v_e, a_18, (i32)v_10, v_6->f_04, a_6->bmi.biWidth, a_14, a_16);
    }
    return 1;
}

/* 2:10cd */
i16 sub_2_10cd(Image *a_6, i16 a_a, Image *a_c, i16 a_10, i16 a_12, i16 a_14, i16 a_16, i16 a_18, i16 a_1a, i16 a_1c, i16 a_1e, i16 a_20)
{
    ImgFrame *v_6;
    ImgFrame *v_a;
    char *v_e;
    char *v_12;

    v_6 = &a_c[0].frame[a_10];
    v_e = (char *)a_c + v_6->bits;
    v_a = &a_6[0].frame[a_a & 0x7fff];
    v_12 = (char *)((char *)a_6 + v_a->bits) + 4;
    a_1a += v_6->x;
    a_1c += v_6->y;
    if (a_16 == 0)
        a_16 = v_6->w;
    if (a_18 == 0)
        a_18 = v_6->h;
    if (v_6->h < a_18 + a_14)
        a_18 = v_6->h - a_14;
    if (v_6->w < a_16 + a_12)
        a_16 = v_6->w - a_12;
    if (v_a->h <= a_1c || a_1c + a_18 < 0 || v_a->w <= a_1a || a_1a + a_16 < 0)
        return -1;
    if (a_1a < 0) {
        a_16 += a_1a;
        a_1a = 0;
    }
    if (v_a->w < a_1a + a_16)
        a_16 = v_a->w - a_1a;
    if (a_1c < 0) {
        a_18 += a_1c;
        a_1c = 0;
    }
    if (v_a->h < a_1c + a_18)
        a_18 = v_a->h - a_1c;
    if (a_16 > 0 && a_18 > 0)
        sub_5_11bd(v_e, a_12, a_14, v_12, a_1a, a_1c, (i32)v_6->f_04, (i32)v_a->f_04, a_16, a_18, a_1e);
    return 1;
}

/* The port's: the paintings of the title and the Reef Rulers are a pixel short at the right and at the bottom. In
 * Windows 3.1 the window's frame hid that; here it would show what was there before. */
static void Dib_FillEdge(Dib *a_6)
{
    i16 y;

    if (a_6 != g_0cf0 || (g_0cac != 0 && g_0cac != 1))
        return;
    for (y = 0; y < 342; y++)
        a_6->bits[y * 512 + 511] = a_6->bits[y * 512 + 510];
    memcpy(a_6->bits, a_6->bits + 512, 512);        /* the lowest row is the first */
}

/* 2:12a3 */
i16 Dib_Show(u16 a_6, Dib *a_8, i16 a_c, i16 a_e, i16 a_10, i16 a_12, i16 a_14, i16 a_16)
{
    i16 v_4;
    i16 v_6;
    i16 v_8;
    i16 v_a;

    Dib_FillEdge(a_8);
    v_a = LOWORD(a_8->bmi.biHeight);
    SelectPalette(a_6, g_0094, 0);
    RealizePalette(a_6);
    if (a_14 == 0)
        a_14 = LOWORD(a_8->bmi.biWidth);
    if (a_16 == 0)
        a_16 = LOWORD(a_8->bmi.biHeight);
    if (LOWORD(a_8->bmi.biWidth) != 512)
        v_4 = StretchDIBits(a_6, a_10, a_12, a_14, a_16, a_c, v_a - a_e - a_16, a_14, a_16, a_8->bits, &a_8->bmi, 1, 0xcc0020);
    else {
        a_12 += a_16;
        a_e = LOWORD(a_8->bmi.biHeight) - a_e - a_16 + 4;
        v_6 = a_e >> 7;
        a_e %= 128;
        for (; a_e + a_16 > 128; v_6++) {
            v_8 = 128 - a_e;
            a_12 -= v_8;
            a_8->bmi.biHeight = 128;
            v_4 = StretchDIBits(a_6, a_10, a_12, a_14, v_8, a_c, a_e, a_14, v_8, (u8 *)a_8 + v_6 * 0x10000, &a_8->bmi, 1, 0xcc0020);
            a_16 -= v_8;
            a_e = 0;
        }
        a_8->bmi.biHeight = a_e + a_16;
        if (a_16 != 0)
            v_4 = StretchDIBits(a_6, a_10, a_12 - a_16, a_14, a_16, a_c, a_e, a_14, a_16, (u8 *)a_8 + v_6 * 0x10000, &a_8->bmi, 1, 0xcc0020);
        a_8->bmi.biHeight = v_a;
    }
    return 0;
}

/* 2:14b8 */
i16 sub_2_14b8(Dib *a_6)
{
    return CreateDC("DIB", NULL, NULL, &a_6->bmi);
}

/* 2:14e1 */
Dib *Dib_Create(i16 a_6, i16 a_8)
{
    i16 v_4;
    void *v_8;
    i16 v_a;

    v_4 = GlobalAlloc(64, (i32)a_8 * ((i32)(u16)(a_6 + 3 & -4)) + 0x804);
    if (v_4 != 0) {
        v_8 = GlobalLock(v_4);
        *(i16 *)((char *)v_8 + 982) = v_4;
        *(i32 *)((char *)v_8 + 984) = 40;
        *(i16 *)((char *)v_8 + 996) = 1;
        *(i16 *)((char *)v_8 + 998) = 8;
        *(i32 *)((char *)v_8 + 1000) = 0;
        *(i32 *)((char *)v_8 + 1004) = 0;
        *(i32 *)((char *)v_8 + 1008) = 0xb13;
        *(i32 *)((char *)v_8 + 1012) = 0xb13;
        *(i32 *)((char *)v_8 + 1016) = 0;
        *(i32 *)((char *)v_8 + 1020) = 0;
        *(i32 *)((char *)v_8 + 988) = (i32)(u16)(a_6 + 3 & -4);
        *(i32 *)((char *)v_8 + 992) = a_8;
        for (v_a = 0; v_a < 256; v_a++)
            *(i16 *)((char *)v_8 + 1024 + v_a * 2) = v_a;
    } else
        return 0;
    return v_8;
}

/* 2:15e2 */
void Dib_Free(Dib *a_6)
{
    i16 v_4;

    v_4 = a_6->handle;
    GlobalUnlock(v_4);
    GlobalFree(v_4);
}
