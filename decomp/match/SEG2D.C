#include "ODELL.H"

int g_009e = 8;

/* 2:0c96 */
void far * far Res_Lock(unsigned a_6, char far *a_8, char far *a_c)
{
    int v_4;
    int v_6;

    v_4 = FindResource(a_6, a_8, a_c);
    if (v_4 != 0) {
        v_6 = LoadResource(a_6, v_4);
        if (v_6 != 0)
            return LockResource(v_6);
    }
    return 0;
}

/* 2:0ce2 */
void far Res_Free(void far *a_6)
{
    GlobalUnlock(HIWORD(a_6) - 1);
    FreeResource(HIWORD(a_6) - 1);
}

/* 2:0d0e */
int far Img_CellHeight(Image far *a_6, int a_a)
{
    ImgFrame far *v_6;

    v_6 = &a_6[0].frame[a_a];
    return v_6->f_00;
}

/* 2:0d40 */
int far Img_CellWidth(Image far *a_6, int a_a)
{
    ImgFrame far *v_6;

    v_6 = &a_6[0].frame[a_a];
    return v_6->width;
}

/* 2:0d73 */
void far Img_GetOrigin(Image far *a_6, int a_a, int far *a_c)
{
    ImgFrame far *v_6;

    v_6 = &a_6[0].frame[a_a];
    *a_c = v_6->x;
    a_c[1] = v_6->y;
}

/* 2:0db8 */
void far Img_GetRect(Image far *a_6, int a_a, int far *a_c)
{
    ImgFrame far *v_6;

    v_6 = &a_6[0].frame[a_a];
    a_c[1] = v_6->f_0e;
    a_c[3] = v_6->h;
    *a_c = v_6->f_0c;
    a_c[2] = v_6->w;
}

/* 2:0e19 */
int far sub_2_0e19(Dib far *a_6, Image far *a_a, int a_e, int a_10, int a_12, int a_14, int a_16, int a_18, int a_1a, int a_1c, int a_1e)
{
    ImgFrame far *v_6;
    char far *v_a;
    unsigned char far *v_e;
    unsigned v_10;

    if (a_10 < 0 || a_10 > 512 || a_12 < 0 || a_12 > 342)
        return;
    v_6 = &a_a[0].frame[a_e];
    v_a = (char huge *)a_a + v_6->bits;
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
    if ((long)a_1a >= a_6->bmi.biHeight || a_1a + a_16 < 0 || (long)a_18 >= a_6->bmi.biWidth || a_18 + a_14 < 0)
        return -1;
    if (a_18 < 0) {
        a_14 += a_18;
        a_18 = 0;
    }
    if ((long)(a_18 + a_14) > a_6->bmi.biWidth)
        a_14 = LOWORD(a_6->bmi.biWidth) - a_18;
    if (a_1a < 0) {
        a_16 += a_1a;
        a_1a = 0;
    }
    if ((long)(a_1a + a_16) > a_6->bmi.biHeight)
        a_16 = LOWORD(a_6->bmi.biHeight) - a_1a;
    v_10 = (int)a_6->bmi.biHeight - (a_1a + a_16);
    v_e = a_6->bits;
    if (a_14 > 0 && a_16 > 0) {
        if (a_1c >= 0) {
            if (a_1e != 0)
                sub_5_110b(v_a, a_10, a_12, v_e, a_18, (long)v_10, v_6->f_04, a_6->bmi.biWidth, a_14, a_16, a_1c);
            else
                sub_5_105c(v_a, a_10, a_12, v_e, a_18, (long)v_10, v_6->f_04, a_6->bmi.biWidth, a_14, a_16, a_1c);
        } else
            sub_5_0fde(v_a, a_10, a_12, v_e, a_18, (long)v_10, v_6->f_04, a_6->bmi.biWidth, a_14, a_16);
    }
    return 1;
}

/* 2:10cd */
int far sub_2_10cd(Image far *a_6, int a_a, Image far *a_c, int a_10, int a_12, int a_14, int a_16, int a_18, int a_1a, int a_1c, int a_1e, int a_20)
{
    ImgFrame far *v_6;
    ImgFrame far *v_a;
    char far *v_e;
    char far *v_12;

    v_6 = &a_c[0].frame[a_10];
    v_e = (char huge *)a_c + v_6->bits;
    v_a = &a_6[0].frame[a_a];
    v_12 = (char huge *)((char huge *)a_6 + v_a->bits) + 4;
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
        sub_5_11bd(v_e, a_12, a_14, v_12, a_1a, a_1c, (long)v_6->f_04, (long)v_a->f_04, a_16, a_18, a_1e);
    return 1;
}

/* 2:12a3 */
int far Dib_Show(unsigned a_6, Dib far *a_8, int a_c, int a_e, int a_10, int a_12, int a_14, int a_16)
{
    int v_4;
    int v_6;
    int v_8;
    int v_a;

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
            v_4 = StretchDIBits(a_6, a_10, a_12, a_14, v_8, a_c, a_e, a_14, v_8, MAKELONG(0, HIWORD(a_8->bits) + v_6 * g_009e), &a_8->bmi, 1, 0xcc0020);
            a_16 -= v_8;
            a_e = 0;
        }
        a_8->bmi.biHeight = a_e + a_16;
        if (a_16 != 0)
            v_4 = StretchDIBits(a_6, a_10, a_12 - a_16, a_14, a_16, a_c, a_e, a_14, a_16, MAKELONG(0, HIWORD(a_8->bits) + v_6 * g_009e), &a_8->bmi, 1, 0xcc0020);
        a_8->bmi.biHeight = v_a;
    }
    return 0;
}

/* 2:14b8 */
int far sub_2_14b8(Dib far *a_6)
{
    return CreateDC("DIB", NULL, NULL, &a_6->bmi);
}

/* 2:14e1 */
Dib far * far Dib_Create(int a_6, int a_8)
{
    int v_4;
    void far *v_8;
    int v_a;

    v_4 = GlobalAlloc(64, (long)a_8 * ((long)(unsigned)(a_6 + 3 & -4)) + 0x804);
    if (v_4 != 0) {
        v_8 = GlobalLock(v_4);
        *(int far *)((char far *)v_8 + 982) = v_4;
        *(long far *)((char far *)v_8 + 984) = 40;
        *(int far *)((char far *)v_8 + 996) = 1;
        *(int far *)((char far *)v_8 + 998) = 8;
        *(long far *)((char far *)v_8 + 1000) = 0;
        *(long far *)((char far *)v_8 + 1004) = 0;
        *(long far *)((char far *)v_8 + 1008) = 0xb13;
        *(long far *)((char far *)v_8 + 1012) = 0xb13;
        *(long far *)((char far *)v_8 + 1016) = 0;
        *(long far *)((char far *)v_8 + 1020) = 0;
        *(long far *)((char far *)v_8 + 988) = (long)(unsigned)(a_6 + 3 & -4);
        *(long far *)((char far *)v_8 + 992) = a_8;
        for (v_a = 0; v_a < 256; v_a++)
            *(int far *)((char far *)v_8 + 1024 + v_a * 2) = v_a;
    } else
        return 0;
    return v_8;
}

/* 2:15e2 */
void far Dib_Free(Dib far *a_6)
{
    int v_4;

    v_4 = a_6->handle;
    GlobalUnlock(v_4);
    GlobalFree(v_4);
}
