#include "ODELL.H"

Sprite far *g_3c3c[75];
RECT g_3d68[75];
int g_3fc0;

/* 9:0000 */
int far sub_9_0000(Stage far *a_6, RECT far *a_a)
{
    a_6->f_00 = 1;
    a_6->f_04 = *a_a;
    a_6->rect = *a_a;
    a_6->rect.top += -a_a->top;
    a_6->rect.left += -a_a->left;
    a_6->rect.bottom += -a_a->top;
    a_6->rect.right += -a_a->left;
    a_6->first = NULL;
    a_6->last = NULL;
    a_6->f_1c = 0;
    return 0;
}

/* 9:00a1 */
int far sub_9_00a1(void)
{
    return 1;
}

/* 9:00b4 */
void far sub_9_00b4(void)
{
}

/* 9:00c2 */
void far Stage_Draw(Stage far *a_6, Dib far *a_a, Dib far *a_e, unsigned a_12, int a_14, RECT far *a_16)
{
    Sprite far *v_6;
    Sprite far *v_a;
    int v_c;
    int v_e;
    int v_10 = 0;
    RECT v_18;
    RECT v_20;
    RECT v_28 = { 0, 0, 511, 319 };
    int v_2a = 0;

    if (g_4712 != 0)
        g_4712 = 0;
    else if (a_6->f_00 != 0) {
        if (a_16 != NULL)
            sub_2_0e19(a_a, a_e, 0, a_16->left, a_16->top, a_16->right - a_16->left, a_16->bottom - a_16->top, a_16->left, a_16->top, -1, 0);
        v_6 = a_6->first;
        while (v_6 != NULL) {
            if (a_14 != 0)
                v_6->f_4e = 1;
            if (v_6->f_4e != 0) {
                if (v_6->old.f_02 != 0) {
                    RECT unused;

                    if (v_6->cur.f_02 != 0) {
                        v_18.top = v_6->old.rect.top < v_6->cur.rect.top ? v_6->old.rect.top : v_6->cur.rect.top;
                        v_18.bottom = v_6->old.rect.bottom > v_6->cur.rect.bottom ? v_6->old.rect.bottom : v_6->cur.rect.bottom;
                        v_18.left = v_6->old.rect.left < v_6->cur.rect.left ? v_6->old.rect.left : v_6->cur.rect.left;
                        v_18.right = v_6->old.rect.right > v_6->cur.rect.right ? v_6->old.rect.right : v_6->cur.rect.right;
                        InflateRect(&v_18, 1, 1);
                        IntersectRect(&v_20, &v_18, &v_28);
                        sub_2_0e19(a_a, a_e, 0, v_20.left, v_20.top, v_20.right - v_20.left, v_20.bottom - v_20.top, v_20.left, v_20.top, -1, 0);
                        v_6->f_46 = v_20;
                    } else {
                        v_20 = v_6->old.rect;
                        InflateRect(&v_20, 1, 1);
                        IntersectRect(&v_20, &v_20, &v_28);
                        v_6->f_46 = v_20;
                        sub_2_0e19(a_a, a_e, 0, v_20.left, v_20.top, v_20.right - v_20.left, v_20.bottom - v_20.top, v_20.left, v_20.top, -1, 0);
                    }
                    g_3d68[v_10++] = v_20;
                } else if (v_6->cur.f_02 != 0) {
                    IntersectRect(&v_6->f_46, &v_6->cur.rect, &v_28);
                    g_3d68[v_10++] = v_6->f_46;
                }
            } else
                v_6->f_46 = v_6->old.rect;
            v_6 = v_6->next;
        }
        v_6 = a_6->first;
        while (v_6 != NULL) {
            if (v_6->f_4e == 0) {
                v_a = a_6->first;
                while (v_a != NULL) {
                    if (v_a->f_46.left <= v_6->f_46.right && v_6->f_46.left <= v_a->f_46.right && v_a->f_46.top <= v_6->f_46.bottom && v_6->f_46.top <= v_a->f_46.bottom) {
                        v_6->f_4e = 1;
                        v_a = NULL;
                    } else {
                        v_a = v_a->next;
                        if (v_a == v_6)
                            v_a = v_a->next;
                    }
                }
            }
            v_6 = v_6->next;
        }
        v_6 = a_6->first;
        while (v_6 != NULL) {
            if (v_6->f_74 != 0) {
                g_3c3c[v_2a] = v_6;
                v_2a++;
            }
            if (v_6->cur.f_02 != 0 && v_6->f_4e != 0) {
                sub_11_1500(a_a, v_6);
                v_6->f_4e = 0;
            }
            v_6->old = v_6->cur;
            v_6 = v_6->next;
        }
        if (a_6->last != NULL)
            a_6->last->next = NULL;
        for (v_c = 0; v_c < v_2a; v_c++)
            sub_9_0b13(a_6, g_3c3c[v_c]);
        for (v_c = 0; v_c < a_6->f_1c; v_c++) {
            for (v_e = 0; v_e < v_10; v_e++) {
                v_18 = g_3d68[v_e];
                InflateRect(&v_18, 1, 1);
                if (IntersectRect(&v_18, &v_18, &a_6->f_5a[v_c]) != 0)
                    sub_2_0e19(a_a, a_6->f_1e[v_c], 0, v_18.left - *(int far *)(&a_6->f_5a[v_c]), v_18.top - a_6->f_5a[v_c].top, v_18.right - v_18.left, v_18.bottom - v_18.top, v_18.left, v_18.top, 0, 0);
            }
        }
        if (a_16 != NULL)
            Dib_Show(a_12, a_a, a_16->left, a_16->top, a_16->left, a_16->top, a_16->right - a_16->left, a_16->bottom - a_16->top);
        for (v_c = 0; v_c < v_10; v_c++) {
            if (g_3d68[v_c].bottom != 0)
                Dib_Show(a_12, a_a, g_3d68[v_c].left, g_3d68[v_c].top, g_3d68[v_c].left, g_3d68[v_c].top, g_3d68[v_c].right - g_3d68[v_c].left, g_3d68[v_c].bottom - g_3d68[v_c].top);
        }
    }
}

int g_067a = 0;

/* 9:065b */
void far sub_9_065b(Stage far *a_6)
{
    Sprite far *v_6;

    while ((v_6 = a_6->first) != NULL)
        sub_8_1837(a_6, v_6, 1);
}

/* 9:0695 */
Sprite far * far sub_9_0695(void)
{
    Sprite far *v_6;
    int v_8;

    v_8 = 0;
    if (g_3fc0 >= 75) {
        L_06ae:
        return 0;
    }
    for (; ; ) {
        v_6 = &g_1588[g_067a];
        if (v_6->f_76 == 0) {
            v_6->f_76 = 1;
            g_3fc0++;
            v_6->cur.f_00 = 0;
            v_6->cur.f_02 = 0;
            SetRect(&v_6->old.rect, 0, 0, 0, 0);
            v_6->old.f_02 = 0;
            v_6->f_3c = NULL;
            v_6->f_4e = 0;
            v_6->species = 0;
            v_6->fish = NULL;
            v_6->slot = 0;
            v_6->anim = 0;
            v_6->f_56 = 0;
            v_6->f_58 = 0;
            v_6->f_70 = 0;
            v_6->flip = 0;
            v_6->f_72 = 0;
            v_6->f_74 = 0;
            v_6->next = NULL;
            v_6->prev = NULL;
            v_6->f_78 = 0;
            v_6->reef.x = 0;
            v_6->reef.y = 0;
            v_6->state = 0;
            v_6->fish = NULL;
            v_6->slot = 0;
            v_6->time = 0;
            return v_6;
        }
        g_067a++;
        if (g_067a == 75)
            g_067a = 0;
        v_8++;
        if (v_8 > 76)
            goto L_06ae;
    }
}

/* 9:07c6 */
void far sub_9_07c6(Stage far *a_6, Sprite far *a_a)
{
    Sprite far *v_6;

    if (a_6->first != a_a) {
        if (a_a->prev != NULL)
            a_a->prev->next = a_a->next;
        if (a_a->next != NULL)
            a_a->next->prev = a_a->prev;
        if (a_6->last == a_a)
            a_6->last = a_a->prev;
        a_a->prev = NULL;
        a_a->next = NULL;
        v_6 = a_6->first;
        a_6->first = a_a;
        if (v_6 != NULL) {
            a_a->next = v_6;
            v_6->prev = a_a;
        } else {
            a_6->last = a_6->first = a_a;
        }
    }
}

/* 9:08b2 */
Sprite far * far sub_9_08b2(Stage far *a_6, Sprite far *a_a, int a_e)
{
    Sprite far *v_6;

    if (a_a == NULL)
        a_a = sub_9_0695();
    if (a_a != NULL) {
        if (a_e != 0) {
            v_6 = a_6->last;
            a_6->last = a_a;
            if (v_6 != NULL) {
                a_a->prev = v_6;
                v_6->next = a_a;
            } else {
                a_6->last = a_6->first = a_a;
            }
        } else {
            v_6 = a_6->first;
            a_6->first = a_a;
            if (v_6 != NULL) {
                a_a->next = v_6;
                v_6->prev = a_a;
            } else {
                a_6->last = a_6->first = a_a;
            }
        }
    }
    return a_a;
}

/* 9:0988 */
Sprite far * far sub_9_0988(Stage far *a_6, Sprite far *a_a, int a_e)
{
    Sprite far *v_6;

    if (a_a != NULL) {
        v_6 = a_6->first;
        while (a_e-- != 0 && v_6 != NULL)
            v_6 = v_6->next;
        if (v_6 == NULL)
            return sub_9_08b2(a_6, a_a, 1);
        if (a_a == NULL)
            a_a = sub_9_0695();
        if (a_a != NULL) {
            a_a->prev = v_6->prev;
            a_a->next = v_6;
            v_6->prev = a_a;
            if (a_6->first == v_6)
                a_6->first = a_a;
            else
                a_a->prev->next = a_a;
        }
    }
    return a_a;
}

/* 9:0a60 */
void far sub_9_0a60(Stage far *a_6, Sprite far *a_a)
{
    if (a_a != NULL) {
        if (a_6->first == a_a)
            a_6->first = a_a->next;
        if (a_6->last == a_a)
            a_6->last = a_a->prev;
        if (a_a->prev != NULL)
            a_a->prev->next = a_a->next;
        if (a_a->next != NULL)
            a_a->next->prev = a_a->prev;
        a_a->prev = NULL;
        a_a->next = NULL;
    }
}

/* 9:0b13 */
void far sub_9_0b13(Stage far *a_6, Sprite far *a_a)
{
    if (a_a != NULL) {
        g_3fc0--;
        a_a->f_76 = 0;
        sub_9_0a60(a_6, a_a);
    }
}

/* 9:0b44 */
void far sub_9_0b44(Sprite far *a_6)
{
    int v_4;

    if (a_6 != NULL) {
        a_6->cur.rect = a_6->cur.f_14;
        a_6->cur.rect.top += a_6->cur.pos.y + a_6->cur.f_0a;
        a_6->cur.rect.bottom += a_6->cur.pos.y + a_6->cur.f_0a;
        if (a_6->flip != 0) {
            v_4 = a_6->f_44 - a_6->cur.f_08 - a_6->cur.f_14.right;
            a_6->cur.rect.left += a_6->cur.pos.x + v_4;
            a_6->cur.rect.right += a_6->cur.pos.x + v_4;
        } else {
            a_6->cur.rect.left += a_6->cur.pos.x + a_6->cur.f_08;
            a_6->cur.rect.right += a_6->cur.pos.x + a_6->cur.f_08;
        }
    }
}

/* 9:0bdf */
void far sub_9_0bdf(Stage far *a_6, Sprite far *a_a, int a_e, int a_10)
{
    if (a_e != 0 || a_10 != 0) {
        a_a->cur.pos.x += a_e;
        a_a->cur.pos.y += a_10;
        a_a->f_4e = 1;
        sub_9_0b44(a_a);
    }
}

/* 9:0c1b */
int far sub_9_0c1b(Sprite far *a_6, Sprite far *a_a, int far *a_e)
{
    RECT v_a;
    RECT v_12;

    v_12 = a_6->cur.rect;
    if (a_6->flip != 0)
        v_12.right -= (a_6->cur.f_14.right >> 2) * 3;
    else
        v_12.left += (a_6->cur.f_14.right >> 2) * 3;
    IntersectRect(&v_a, &v_12, &a_a->cur.rect);
    *a_e = (v_a.bottom - v_a.top) * (v_a.right - v_a.left);
    return *a_e != 0;
}

/* 9:0cab */
void far sub_9_0cab(void far *a_6)
{
    *(int far *)((char far *)a_6 + 2) = 1;
    *(int far *)((char far *)a_6 + 78) = 1;
}

/* 9:0cc8 */
void far sub_9_0cc8(void far *a_6)
{
    *(int far *)((char far *)a_6 + 2) = 0;
    *(int far *)((char far *)a_6 + 78) = 1;
}
