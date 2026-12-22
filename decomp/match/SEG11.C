#include "ODELL.H"

Stage far *g_stage = NULL;
int g_0786 = 0;
long g_45e2;
Sprite far *g_45e6[75];
int g_4712;
int g_4714[3][3];
RECT g_4726[3][3];
int g_476e;
int g_4770;
int g_4772;
int g_4774[10];
int g_4788[10];
RECT far *g_479c;
Image far *g_47a0;
char g_47a4[2];
unsigned g_47a6;
char g_47a8[14];

/* 11:0000 */
int far sub_11_0000(RECT far *a_6)
{
    return 0;
}

/* 11:0012 */
void far sub_11_0012(POINT far *a_6)
{
    Sprite far *v_6;
    int v_8;
    int v_a;
    RECT v_12;

    v_a = 0;
    if (PtInRect(&g_stage->rect, *a_6) != 0) {
        if (g_0cac == 3) {
            v_6 = g_stage->last;
            while (v_6 != NULL && v_a == 0) {
                v_12 = v_6->cur.rect;
                InflateRect(&v_12, 5, 5);
                if (PtInRect(&v_12, *a_6) != 0 && v_6->species != 78) {
                    sub_7_03aa(a_6, v_6->slot);
                    v_a = 1;
                }
                v_6 = v_6->prev;
            }
            if (v_a == 0 && sub_11_1466(a_6, &v_8) != 0) {
                sub_7_0458(a_6);
                v_a = 1;
            }
            if (v_a == 0)
                sub_7_03aa(a_6, -1);
        } else {
            v_6 = g_stage->last;
            while (v_6 != NULL && v_a == 0) {
                v_12 = v_6->cur.rect;
                InflateRect(&v_12, 10, 10);
                if (v_6->slot != 0 && PtInRect(&v_12, *a_6) != 0) {
                    sub_8_0438(v_6->slot);
                    v_a = 1;
                }
                v_6 = v_6->prev;
            }
            if (v_a == 0 && sub_11_1466(a_6, &v_8) != 0 && v_8 >= 0) {
                sub_8_0438(v_8);
                v_a = 1;
            }
            if (v_a == 0) {
                v_8 = sub_7_0d86(a_6);
                if (v_8 > -1) {
                    a_6->x += g_4726[g_476e][g_4770].left;
                    a_6->y += g_4726[g_476e][g_4770].top;
                    sub_8_04a4(a_6, sub_7_0e41(v_8));
                }
            }
        }
    }
}

/* 11:0228 */
void far Sponge_Load(int a_6)
{
    int v_4;
    void far *v_8;
    Fish far *v_c;
    Fish far *v_10;
    RECT v_18;
    RECT v_20;
    POINT v_24;
    int v_26;
    int v_28;
    int v_2a;
    int v_2c;
    int v_2e;

    v_10 = g_fish;
    v_2c = 0;
    if (a_6 < 0 || a_6 > 8)
        return;
    g_47a0 = Res_Lock(g_0cae, (LPCSTR)(a_6 + 0xa8c), "IMAGE");
    if (g_47a0 != NULL) {
        v_4 = LoadResource(g_0d04, FindResource(g_0d04, (LPCSTR)(a_6 + 0x4ba), MAKEINTRESOURCE(10)));
        v_8 = LockResource(v_4);
        g_4772 = *(int far *)v_8;
        GlobalUnlock(v_4);
        FreeResource(v_4);
        g_47a6 = LoadResource(g_0d04, FindResource(g_0d04, (LPCSTR)(a_6 + 0x4b0), MAKEINTRESOURCE(10)));
        if (g_47a6 != 0)
            g_479c = LockResource(g_47a6);
        else {
        }
    } else
        g_4772 = 0;
    for (v_26 = 0; v_26 < 10; v_26++) {
        g_4788[v_26] = -1;
        g_4774[v_26] = -1;
    }
    if (g_479c != NULL) {
        v_2a = g_firstOnScreen[v_10->screen];
        v_20 = g_4726[g_476e][g_4770];
        do {
            v_c = &g_fish[v_2a];
            v_28 = -1;
            if (v_c->species == 30) {
                v_2c++;
                v_24.x = v_c->pos.x - v_20.left;
                v_24.y = v_c->pos.y - v_20.top;
                for (v_26 = 0; v_26 < g_4772; v_26++) {
                    v_18.top = g_479c[v_26].top;
                    v_18.left = g_479c[v_26].left;
                    v_18.bottom = g_479c[v_26].bottom;
                    v_18.right = g_479c[v_26].right;
                    if (PtInRect(&v_18, v_24) != 0) {
                        v_28 = v_26;
                        break;
                    }
                }
                if (v_28 >= 0)
                    g_4788[v_28] = v_2a;
            }
            v_2a = v_c->next;
        } while (v_2a != 255);
        for (v_2e = 0; v_2e < v_2c; v_2e++)
            Sponge_Draw(v_2e, 0);
    }
}

/* 11:0441 */
void far sub_11_0441(void)
{
    int v_4;

    for (v_4 = 0; v_4 < 10; v_4++)
        g_4774[v_4] = 0;
    if (g_47a0 != NULL) {
        if (g_47a6 != 0) {
            GlobalUnlock(g_47a6);
            FreeResource(g_47a6);
        }
        Res_Free(g_47a0);
    }
    g_4772 = 0;
}

/* 11:04a2 */
void far Sponge_Draw(int a_6, int a_8)
{
    RECT v_a;
    POINT v_e;
    int v_10;
    int v_12;
    int v_14;

    v_12 = g_4774[a_6];
    if (g_47a0 == NULL || g_4788[a_6] == -1)
        return;
    v_a.top = g_479c[a_6].top;
    v_a.left = g_479c[a_6].left;
    v_a.bottom = g_479c[a_6].bottom;
    v_a.right = g_479c[a_6].right;
    v_e.y = v_a.top;
    v_e.x = v_a.left;
    v_10 = LOWORD(g_fish[g_4788[a_6]].energy);
    if (g_fish[g_4788[a_6]].state & 0x400)
        v_10 = 0;
    if (v_10 > 0x1a0a)
        g_4774[a_6] = 0;
    else if (v_10 > 0xd05)
        g_4774[a_6] = 1;
    else if (v_10 > 0)
        g_4774[a_6] = 2;
    else
        g_4774[a_6] = 3;
    if (g_4774[a_6] != v_12) {
        if (g_0ca6 != NULL)
            sub_2_10cd(g_0ca6, 0, g_47a0, (a_6 << 2) + g_4774[a_6], 0, 0, 0, 0, v_e.x, v_e.y, 0, 0);
        if (a_8 != 0) {
            v_14 = GetDC(g_hwnd);
            Stage_Draw(g_stage, g_0cf0, g_0ca6, v_14, 1, &v_a);
            ReleaseDC(g_hwnd, v_14);
        }
    }
}

/* 11:0612 */
void far sub_11_0612(void)
{
    Sprite far *v_6;

    while ((v_6 = g_stage->first) != NULL) {
        if (v_6->slot == 0) {
            g_1564 = v_6->anim;
            g_1562 = v_6->flip;
        }
        if (v_6->fish != NULL)
            v_6->fish->sprite = NULL;
        sub_8_1837(g_stage, v_6, 1);
    }
}

/* 11:0681 */
void far sub_11_0681(void)
{
    Sprite far *v_6;

    v_6 = g_stage->first;
    while (v_6 != NULL) {
        if (v_6->fish != NULL) {
            if (v_6->fish->sprite == g_fish)
                sub_8_1418(g_stage, v_6, g_1564);
            else
                sub_8_1418(g_stage, v_6, 0);
        }
        v_6 = v_6->next;
    }
}

/* 11:06ef */
void far sub_11_06ef(void)
{
    Sprite far *v_6;
    RECT v_e;
    POINT v_12;
    Fish far *v_16;
    Fish far *v_1a;
    Species far *v_1e;
    unsigned v_20;
    int v_22;
    int v_24;
    int v_26;
    int v_28;
    /* the compiler's temporary for a switch is at switch_temp_2a */

    v_1a = g_fish;
    v_28 = 0;
    v_20 = g_firstOnScreen[v_1a->screen];
    v_16 = &g_fish[v_20];
    while (v_20 <= 119) {
        switch (v_16->species) {
        case 30:
        case 77:
        case 78:
        case 80:
            v_26 = 0;
            break;
        default:
            v_26 = v_16->sprite == NULL && v_16->state != 0x400;
        }
        if (v_26 != 0) {
            v_28++;
            if (v_28 > 10) {
                int v_2c;
                
                v_2c = v_16->prev;
                sub_6_15f5(v_20);
                v_16 = &g_fish[v_2c];
                v_20 = v_2c;
                v_28 = -1000;
                v_26 = 0;
            }
        }
        if (v_26 != 0) {
            v_e = g_4726[g_476e][g_4770];
            v_12.x = v_16->pos.x - v_e.left;
            v_12.y = v_16->pos.y - v_e.top;
            v_1e = Species_Get(v_16->species);
            if (v_1e->f_2aa != 0)
                v_22 = 0;
            else
                v_22 = 1;
            if ((v_6 = sub_8_1605(g_stage, v_16->species, v_12, 0, 1, v_22)) != NULL) {
                v_24 = v_16->pos.x <= v_16->last.x;
                if (abs(v_16->pos.x - v_16->last.x) > 100)
                    v_24 = !v_24;
                if (v_16 == g_fish)
                    v_24 = g_1562;
                if (v_24 != 0) {
                    v_6->flip = 1;
                    v_6->cur.pos.x = v_12.x - (v_6->f_44 - v_6->f_40);
                } else {
                    v_6->flip = 0;
                    v_6->cur.pos.x = v_12.x - v_6->f_40;
                }
                v_6->cur.pos.y -= v_6->f_42;
                v_6->reef.x = v_16->pos.x;
                v_6->reef.y = v_16->pos.y;
                v_6->f_4e = 1;
                sub_9_0b44(v_6);
                v_6->fish = v_16;
                v_6->slot = v_20;
                v_16->sprite = v_6;
            } else
                Fish_Remove(v_20);
        } else if (v_16->sprite == NULL)
            v_16->sprite = (Sprite far *)0xffff;
        v_20 = v_16->next;
        v_16 = &g_fish[v_20];
    }
}

/* 11:097b */
void far sub_11_097b(Sprite far *a_6)
{
    Sprite far *v_6;
    Fish far *v_a;
    RECT v_12;
    int v_14;
    int v_16;
    long v_1a;
    int v_1c;
    int v_1e;
    int v_20;

    v_6 = a_6;
    v_a = v_6->fish;
    v_12 = g_4726[g_476e][g_4770];
    if (v_a != NULL) {
        v_1a = v_a->state & -0x190001;
        v_1c = v_6->anim;
        v_16 = v_a->pos.x - v_6->reef.x;
        v_14 = v_a->pos.y - v_6->reef.y;
        if (!(v_6->state & 128) && v_1a & 128)
            v_1c = sub_11_0f80(v_a, v_6, v_1a);
        else if (v_6->state & 128 && !(v_1a & 128)) {
            v_1c = sub_11_10bd(v_a, v_6, v_1a);
        }
        if (v_1a & 0x60000)
            v_1c = 4;
        if (v_1c < 4 && v_1c != 1) {
            if ((((v_1e = v_a->pos.x - v_6->reef.x) < 0 && v_6->flip == 0 && abs(v_1e) < 100) || ((v_20 = v_a->pos.x - v_6->reef.x) > 0 && v_6->flip != 0 && abs(v_20) < 100)) && sub_11_0e30(v_a, v_6, v_1a) != 0) {
                v_1c = 1;
                if (v_6->slot == 0)
                    Sound_Play(308);
            } else {
                if (abs(v_14) >= abs(v_16) && (v_16 != 0 || v_14 != 0)) {
                    if (v_14 < 0)
                        v_1c = 2;
                    else
                        v_1c = 3;
                } else
                    v_1c = 0;
                switch (v_6->anim) {
                case 2:
                case 3:
                    if (v_1c == 0 && Time_Ticks60() < v_6->time)
                        v_1c = v_6->anim;
                    break;
                case 0:
                    if ((v_1c == 2 || v_1c == 3) && Time_Ticks60() < v_6->time)
                        v_1c = v_6->anim;
                    break;
                }
            }
        }
        if (v_1c == 1) {
            v_a->pos.x = v_6->reef.x;
            v_16 = 0;
            Fish_UpdateScreen(a_6->slot);
        }
    } else {
        v_1c = v_6->anim;
        v_16 = v_14 = 0;
    }
    if (v_6->anim == 1) {
        if (sub_8_149e(g_stage, v_6) == 0) {
            sub_11_117d(v_6, v_a);
            v_16 = v_14 = 0;
            v_6->reef.x = v_a->pos.x;
            v_6->reef.y = v_a->pos.y;
            Fish_UpdateScreen(v_6->slot);
            sub_8_1418(g_stage, v_6, 0);
        }
    } else if (v_6->anim == 4) {
        if (sub_8_149e(g_stage, v_6) == 0) {
            if (v_6->slot == 0)
                Sound_Play(306);
            v_a->state |= 0x80000;
            v_1c = 0;
            if (v_6->slot == 0 && g_0560 != 0)
                g_0560 += 100;
            else {
            }
            if (v_6->species == 6) {
                sub_11_117d(v_6, v_a);
                v_16 = v_14 = 0;
                v_6->reef.x = v_a->pos.x;
                v_6->reef.y = v_a->pos.y;
                Fish_UpdateScreen(v_6->slot);
            }
            sub_8_1418(g_stage, v_6, 0);
        }
    } else if (v_6->anim >= 5 && v_6->anim == v_1c) {
        if (sub_8_149e(g_stage, v_6) == 0) {
            v_1c = sub_11_1118(v_a, v_6, v_1a);
            sub_8_1418(g_stage, v_6, v_1c);
        }
    } else if (v_6->anim == v_1c) {
        if (sub_8_149e(g_stage, v_6) == 0)
            sub_8_1418(g_stage, v_6, v_1c);
    } else {
        v_6->time = Time_Ticks60() + 30;
        sub_8_1418(g_stage, v_6, v_1c);
    }
    sub_9_0bdf(g_stage, v_6, v_16, v_14);
    v_6->reef.x += v_16;
    v_6->reef.y += v_14;
    if (v_16 != 0 || v_14 != 0)
        Fish_UpdateScreen(v_6->slot);
    if (g_45e2 != 0 && v_1a & 256 && sub_11_0000(&v_6->cur.rect) != 0)
        ;
    v_6->state = v_1a;
}

/* 11:0e30 */
int far sub_11_0e30(Fish far *a_6, Sprite far *a_a, long a_e)
{
    POINT v_6;
    POINT v_a;
    int v_c;
    int v_e;
    int v_10;

    v_c = a_a->f_44;
    v_e = a_a->cur.pos.x;
    if (a_e & 0x6001c) {
        v_6 = g_fish[a_6->other].pos;
        sub_11_1411(&v_6, &v_a);
        v_10 = v_a.x < v_e || v_e + v_c < v_a.x;
    } else {
        v_6 = a_6->target;
        sub_11_1411(&v_6, &v_a);
        v_10 = v_a.x < v_e || v_e + v_c < v_a.x;
    }
    return v_10;
}

/* 11:0ee3 */
void far sub_11_0ee3(Sprite far *a_6)
{
    POINT v_6;
    Sprite far *v_a;

    if (a_6->flip != 0) {
        v_6.x = a_6->cur.pos.x + a_6->cur.f_14.right - 44;
        v_6.y = a_6->cur.pos.y - 24;
    } else {
        v_6.x = a_6->cur.pos.x - 126;
        v_6.y = a_6->cur.pos.y - 24;
    }
    if ((v_a = sub_8_1605(g_stage, 87, v_6, a_6->flip, 1, 1)) != NULL) {
        sub_8_1418(g_stage, v_a, 0);
        v_a->f_70 = 1;
        v_a->fish = NULL;
        Sound_Play(313);
    }
}

/* 11:0f80 */
int far sub_11_0f80(Fish far *a_6, Sprite far *a_a, long a_e)
{
    int v_4;
    /* the compiler's temporary for a switch is at switch_temp_6 */

    switch (a_a->species) {
    case 20:
        if (g_0ce8 == 6)
            sub_11_0ee3(a_a);
        break;
    case 6:
        sub_11_0ee3(a_a);
        break;
    case 59:
        if (a_a->slot == 0)
            Sound_Play(314);
        a_a->f_78 = 8;
        a_a->f_7a = (int)Time_Ticks60() + 60;
        v_4 = 0;
        break;
    case 42:
        v_4 = 5;
        if (a_a->slot == 0)
            Sound_Play(312);
        break;
    case 45:
    case 49:
        v_4 = 7;
        Sound_Play(309);
        break;
    case 7:
        v_4 = 7;
        Sound_Play(317);
        break;
    case 60:
        if (a_a->slot == 0)
            Sound_Play(307);
        break;
    case 71:
        v_4 = 7;
        if (a_a->slot == 0)
            Sound_Play(307);
        break;
    case 3:
        Sound_Play(319);
        break;
    default:
        if (*a_a->image > 5)
            v_4 = 5;
        else
            v_4 = 0;
        break;
    }
    return v_4;
}

/* 11:10bd */
int far sub_11_10bd(Fish far *a_6, Sprite far *a_a, long a_e)
{
    int v_4;
    /* the compiler's temporary for a switch is at switch_temp_6 */

    switch (a_a->species) {
    case 42:
        break;
    case 7:
    case 45:
    case 71:
        v_4 = 5;
        break;
    default:
        v_4 = 0;
        break;
    }
    return v_4;
}

/* 11:1118 */
int far sub_11_1118(Fish far *a_6, Sprite far *a_a, long a_e)
{
    int v_4;

    switch (a_a->species) {
    case 7:
    case 45:
    case 71:
        if (a_a->anim == 7) {
            L_1147:
            v_4 = 6;
        } else {
            if (a_a->anim == 6 && a_a->state & 128)
                goto L_1147;
            v_4 = 0;
        }
        break;
    default:
        v_4 = 0;
        break;
    }
    return v_4;
}

/* 11:117d */
void far sub_11_117d(Sprite far *a_6, Fish far *a_a)
{
    int v_4;
    int v_6;

    v_4 = a_6->f_44;
    v_6 = a_6->f_40;
    if (a_6->flip != 0)
        a_a->pos.x -= v_4 - (v_4 - v_6 << 1);
    else
        a_a->pos.x += v_4 - (v_4 - v_6 << 1);
}

/* 11:11d2 */
void far Grid_Init(void)
{
    int v_4;
    int v_6;
    int v_8;
    RECT far *v_c;

    v_8 = 0;
    for (v_6 = 0; v_6 < 3; v_6++) {
        for (v_4 = 0; v_4 < 3; v_4++) {
            v_c = &g_4726[v_4][v_6];
            g_4714[v_4][v_6] = v_8;
            v_8++;
            v_c->left = v_4 << 9;
            v_c->right = v_4 + 1 << 9;
            v_c->top = v_6 * 320;
            v_c->bottom = (v_6 + 1) * 320;
        }
    }
}

/* 11:1267 */
int far sub_11_1267(POINT far *a_6, int a_a)
{
    if (a_6->x > 3 || a_6->y > 3)
        return 0;
    return g_4714[a_6->x][a_6->y] == g_fish[a_a].screen;
}

/* 11:12be */
int far sub_11_12be(int a_6, int a_8)
{
    Sprite far *v_6;
    Sprite far *v_a;
    POINT v_e;
    Fish far *v_12;
    RECT v_1a;
    RECT v_22;
    int v_24;

    v_1a = g_4726[g_476e][g_4770];
    v_24 = 0;
    if (g_fish[a_6].state & 8) {
        L_1307:
        v_24 = 1;
    } else {
        if (a_6 == 0)
            goto L_1307;
        if (a_6 == -1)
            a_6 = 0;
    }
    if (v_24 == 0) {
        v_12 = &g_fish[a_6];
        v_6 = v_12->sprite;
        v_a = g_fish[a_8].sprite;
        if (v_6 != NULL && v_a != NULL && v_a != 0xffff) {
            v_e.x = v_12->pos.x - v_1a.left;
            v_e.y = v_12->pos.y - v_1a.top;
            v_22 = v_a->cur.rect;
            InflateRect(&v_22, 2, 2);
            v_24 = PtInRect(&v_22, v_e);
        } else
            v_24 = Reef_Distance(g_fish[a_6].pos, g_fish[a_8].pos) < 25;
    }
    return v_24;
}

/* 11:1411 */
void far sub_11_1411(POINT far *a_6, POINT far *a_a)
{
    RECT v_a;

    v_a = g_4726[g_476e][g_4770];
    a_a->x = a_6->x - v_a.left;
    a_a->y = a_6->y - v_a.top;
}

/* 11:1466 */
int far sub_11_1466(POINT far *a_6, int far *a_a)
{
    int v_4;
    int v_6;
    RECT v_e;

    v_6 = -1;
    if (g_47a0 == NULL)
        return 0;
    for (v_4 = 0; v_4 < g_4772; v_4++) {
        v_e.top = g_479c[v_4].top;
        v_e.left = g_479c[v_4].left;
        v_e.bottom = g_479c[v_4].bottom;
        v_e.right = g_479c[v_4].right;
        if (PtInRect(&v_e, *a_6) != 0) {
            v_6 = v_4;
            break;
        }
    }
    if (v_6 >= 0) {
        *a_a = g_4788[v_6];
        return 1;
    } else
        return 0;
}

/* 11:1500 */
int far sub_11_1500(Dib far *a_6, Sprite far *a_a)
{
    ImgFrame far *v_6;
    char huge *v_a;
    unsigned char far *v_e;
    int v_10;
    int v_12;
    int v_14;
    int v_16;
    int v_18;
    int v_1a;
    int v_1c;

    v_6 = &a_a->f_3c->frame[a_a->cur.f_00];
    v_a = (char huge *)a_a->f_3c + v_6->bits;
    v_14 = v_6->w;
    v_12 = v_6->h;
    v_1a = a_a->cur.rect.left;
    v_1c = a_a->cur.rect.top;
    if (v_1c >= 320 || v_1c + v_12 < 0 || (long)v_1a >= a_6->bmi.biWidth || v_1a + v_14 < 0) {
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
    if ((long)v_1a > a_6->bmi.biWidth)
        return 0;
    if ((long)(v_1a + v_14) > a_6->bmi.biWidth) {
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
