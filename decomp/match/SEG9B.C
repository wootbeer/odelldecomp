#include "ODELL.H"

RECT g_3fc2[49];
RECT g_414a[1];
RECT g_4152[50];
unsigned g_42e2;
unsigned g_42e4;

/* 9:0ce6 */
void far sub_9_0ce6(void)
{
    g_42e4 = 0;
    g_42e2 = 0;
}

/* 9:0d00 */
void far sub_9_0d00(Dib far *a_6, Image far *a_a)
{
    unsigned v_4;
    int v_6;
    int v_8;
    int v_a;
    int v_c;

    for (v_4 = 0; v_4 < g_42e2; v_4++) {
        v_6 = g_3fc2[v_4].left;
        v_8 = g_3fc2[v_4].top;
        v_a = g_3fc2[v_4].bottom - v_8 + 1;
        v_c = g_3fc2[v_4].right - v_6 + 1;
        if (v_6 + v_c >= 512)
            v_c = 512 - v_6;
        if (g_0cac == 1) {
            if (v_8 + v_a >= 342)
                v_a = 342 - v_8;
        } else if (v_8 + v_a >= 320)
            v_a = 320 - v_8;
        sub_2_0e19(a_6, a_a, 0, v_6, v_8, v_c, v_a, v_6, v_8, -1, 0);
    }
    g_42e4 = 0;
}

/* 9:0ddc */
void far sub_9_0ddc(Dib far *a_6, Image far *a_a)
{
    unsigned v_4;
    int v_6;
    int v_8;
    int v_a;
    int v_c;

    for (v_4 = 0; v_4 < g_42e4; v_4++) {
        v_6 = g_4152[v_4].left;
        v_8 = g_4152[v_4].top;
        v_a = g_4152[v_4].bottom - v_8 + 1;
        v_c = g_4152[v_4].right - v_6 + 1;
        if (v_6 + v_c >= 512)
            v_c = 512 - v_6;
        if (g_0cac == 1) {
            if (v_8 + v_a >= 342)
                v_a = 342 - v_8;
        } else if (v_8 + v_a >= 320)
            v_a = 320 - v_8;
        sub_2_0e19(a_6, a_a, 0, v_6, v_8, v_c, v_a, v_6, v_8, -1, 0);
    }
}

/* 9:0eb2 */
void far sub_9_0eb2(RECT a_6)
{
    g_4152[g_42e4] = a_6;
    if (a_6.bottom > a_6.top && a_6.right > a_6.left)
        g_42e4++;
}

/* 9:0eec */
void far sub_9_0eec(void)
{
    RECT v_a;
    int v_c;
    int v_e;

    g_42e2 = 0;
    for (; g_42e4 != 0; g_42e4--) {
        v_e = 0;
        for (v_c = g_42e4 - 2; v_c > 0; v_c--) {
            if (IntersectRect(&v_a, &g_4152[v_c], &g_4152[g_42e4 - 1]) != 0) {
                UnionRect(&g_4152[v_c], &g_4152[v_c], &g_4152[g_42e4 - 1]);
                v_e = 1;
                break;
            }
        }
        if (v_e == 0) {
            g_3fc2[g_42e2++] = g_4152[g_42e4 - 1];
        }
    }
}

/* 9:0fb0 */
void far sub_9_0fb0(int a_6, Dib far *a_8)
{
    unsigned v_4;
    int v_6;
    int v_8;
    int v_a;
    int v_c;

    for (v_4 = 0; v_4 < g_42e2; v_4++) {
        v_6 = g_3fc2[v_4].left;
        v_8 = g_3fc2[v_4].top;
        v_a = g_3fc2[v_4].bottom - v_8 + 1;
        v_c = g_3fc2[v_4].right - v_6 + 1;
        Dib_Show(a_6, a_8, v_6, v_8, v_6, v_8, v_c, v_a);
    }
}
