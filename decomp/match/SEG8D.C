#include "ODELL.H"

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
