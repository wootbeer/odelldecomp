#include "odell.h"

/* 11:1500 */
i16 sub_11_1500(Dib *a_6, Sprite *a_a)
{
    ImgFrame *v_6;
    char *v_a;
    u8 *v_e;
    i16 v_10;
    i16 v_12;
    i16 v_14;
    i16 v_16;
    i16 v_18;
    i16 v_1a;
    i16 v_1c;

    v_6 = &a_a->f_3c->frame[a_a->cur.f_00];
    v_a = (char *)a_a->f_3c + v_6->bits;
    v_14 = v_6->w;
    v_12 = v_6->h;
    v_1a = a_a->cur.rect.left;
    v_1c = a_a->cur.rect.top;
    if (v_1c >= 320 || v_1c + v_12 < 0 || (i32)v_1a >= a_6->bmi.biWidth || v_1a + v_14 < 0) {
        return 0;
    }
    v_18 = 0;
    v_16 = 0;
    if (v_1a < 0) {
        v_14 += v_1a;
        if (v_14 < 0)
            return 0;
        if (a_a->flip == 0)
            v_16 -= v_1a;
        v_1a = 0;
    }
    if ((i32)v_1a > a_6->bmi.biWidth)
        return 0;
    if ((i32)(v_1a + v_14) > a_6->bmi.biWidth) {
        if (a_a->flip != 0)
            v_16 = v_16 + (v_14 - (LOWORD(a_6->bmi.biWidth) - v_1a));
        v_14 = LOWORD(a_6->bmi.biWidth) - v_1a;
    }
    if (v_1c < 0) {
        v_12 += v_1c;
        if (v_12 < 0)
            v_12 = 0;
        v_18 -= v_1c;
        v_1c = 0;
    }
    if (v_1c > 320) {
        v_1c = 319;
        v_12 = 0;
    }
    if (v_1c + v_12 > 320)
        v_12 = 320 - v_1c;
    v_10 = LOWORD(a_6->bmi.biHeight) - v_1c - v_12;
    v_e = a_6->bits;
    if (v_14 > 0 && v_12 > 0) {
        if (a_a->flip != 0)
            sub_5_110b(v_a, v_16, v_18, v_e, v_1a, v_10, v_6->f_04, a_6->bmi.biWidth, v_14, v_12, 0);
        else
            sub_5_105c(v_a, v_16, v_18, v_e, v_1a, v_10, v_6->f_04, a_6->bmi.biWidth, v_14, v_12, 0);
    } else
        return 0;
    return 1;
}
