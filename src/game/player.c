#include "odell.h"

i32 g_0608 = 0;
i16 g_060c = 0;
i16 g_060e = 0;
i16 g_0610 = 0;
char g_1566[8];

/* 8:0000 */
void Player_Move(Fish *a_6, Sprite *a_a)
{
    Species *v_6;
    RECT v_e;
    i16 v_10;
    i16 v_12;
    RECT v_1a;
    RECT v_22 = { 0, 0, 0, 0 };
    i32 v_26;
    i16 v_28;
    i16 v_2a;
    char v_f2[200];
    float steer_x, steer_y;
    int steered;                /* g_155e is a place in the reef already */

    v_6 = Species_Get(g_fish->species);
    if (g_476e < 3 && g_4770 < 3)
        v_22 = g_4726[g_476e][g_4770];
    GetWindowRect(g_hwnd, &v_e);
    GetCursorPos(&g_155e);
    g_155e.x -= v_e.left;
    g_155e.y += -v_e.top - GetSystemMetrics(4) - GetSystemMetrics(6) - GetSystemMetrics(15);
    steered = port_steer(&steer_x, &steer_y);
    if (steered) {
        g_155e.x = a_6->pos.x + (i16)(steer_x * 300);
        g_155e.y = a_6->pos.y + (i16)(steer_y * 300);
    } else if (reef_wide) {
        Reef_Pointer(&g_155e);
        steered = 1;
    }
    if (a_6->state & 32)
        Sound_Play(310);
    if (a_a != NULL && a_6->state & 0x100000) {
        v_26 = a_6->energy;
        if (v_26 < 0x7d0)
            v_26 = 0x7d0;
        if (a_6->energy > 0x2710)
            v_26 = a_6->energy = 0x2710;
        if (!steered) {
            if (g_155e.x < 5)
                g_155e.x -= 100;
            else if (g_155e.x > 507)
                g_155e.x += 100;
            if (g_155e.y < 5)
                g_155e.y -= 100;
            else if (g_155e.y > 315)
                g_155e.y += 100;
            g_155e.x += v_22.left;
            g_155e.y += v_22.top;
        }
        v_1a = a_a->cur.f_14;
        OffsetRect(&v_1a, a_a->cur.pos.x, a_a->cur.pos.y);
        v_1a.right = v_1a.left + a_a->f_44;
        OffsetRect(&v_1a, v_22.left, v_22.top);
        InflateRect(&v_1a, 5, 5);
        if (PtInRect(&v_1a, g_155e) == 0) {
            if (g_155e.x > v_1a.left && g_155e.x < v_1a.right) {
                a_6->target.y = g_155e.y;
                g_155e.x = a_6->pos.x;
            } else {
                a_6->target.x = g_155e.x;
                a_6->target.y = g_155e.y;
            }
            Fish_UpdateScreen(0);
            g_060e = g_155e.x - a_6->pos.x;
            g_0610 = g_155e.y - a_6->pos.y;
            v_12 = g_060e < 0 ? -1 : 1;
            v_10 = g_0610 < 0 ? -1 : 1;
            if (g_0568 != 0) {
                v_28 = g_0cdc / 15 + 15;
                if (v_26 < 0xbb8)
                    v_28 = (v_28 << 1) / 3;
            } else {
                v_28 = (u16)v_6->speed >> 1;
                if (v_26 < 0xbb8)
                    v_28 = (u16)v_6->speed / 3;
            }
            g_060e = g_060e < 0 ? -g_060e : g_060e;
            g_060e = g_060e / 4;
            if (g_060e > v_28)
                g_060e = v_28;
            g_0610 = g_0610 < 0 ? -g_0610 : g_0610;
            g_0610 = g_0610 / 4;
            if (g_0610 > v_28)
                g_0610 = v_28;
            v_12 *= g_060e;
            v_10 *= g_0610;
            if (a_a->anim != 1) {
                a_6->pos.y += v_10;
                a_6->pos.x += v_12;
                Fish_UpdateScreen(0);
            }
        }
        if (Time_Ticks60() - g_0608 > 5) {
            v_26 = (g_060e / 2 + g_0610 / 3) * 3;
            if (g_0568 != 0) {
                v_28 = (u16)(500 - g_0cde) / 25;
                if (v_28 < 1)
                    v_28 = 1;
            } else
                v_28 = v_6->endurance << 1;
            if ((i32)v_28 > v_26)
                v_26 = v_28;
            a_6->energy -= v_26 + 5;
            if (a_6->health > 0x1edc)
                g_060c = 0;
            else if (a_6->health < 0xa6a && g_060c == 0) {
                g_060c = 1;
                lstrcpy(v_f2, "Your health is getting low! Better find a cleaner fish!");
                MessageBox(g_hwnd, v_f2, "Alert!", 0);
            }
            v_2a = LOWORD(a_6->energy);
            if (v_2a > 0x2328)
                a_6->health -= 10;
            else if (v_2a > 0x1770)
                v_2a -= 15;
            else if (v_2a > 0xbb8)
                a_6->health -= 20;
            else
                a_6->health -= 25;
            g_0608 = Time_Ticks60();
        }
    }
}

/* 8:0438 */
void sub_8_0438(i16 a_6)
{
    if (!(g_fish->state & 0x100000))
        return;
    if (g_fish[a_6].state & 0x400)
        return;
    g_fish->state = 4;
    g_fish->other = a_6;
    if (sub_6_2b80(0, a_6) != 0)
        g_fish[a_6].state = 0x200000;
}

/* 8:04a4 */
void sub_8_04a4(POINT *a_6, i16 a_a)
{
    Fish *v_6;

    v_6 = g_fish;
    if (a_a == 22)
        return;
    {
        v_6->target.x = a_6->x;
        v_6->target.y = a_6->y;
        v_6->state = 12;
        if (a_a <= 18) {
        v_6->other = 108;
        return;
    }
    {
            switch (a_a) {
            case 19:
                v_6->other = 97;
                return;
            case 20:
                v_6->other = 103;
                return;
            case 21:
                v_6->other = 70;
                return;
            case 24:
            case 25:
            case 26:
                v_6->other = 108;
                return;
            }
        }
    }
}

/* 8:0544 */
void sub_8_0544(void)
{
    Fish *v_6;

    v_6 = g_fish;
    if (v_6->state & 0x60010)
        return;
    {
        if (v_6->state & 128)
            v_6->state = 0x100000;
        else {
            v_6->state = 0x100080;
            if (g_0568 != 0 && g_0ce8 == 11)
                Sound_Play(318);
        }
    }
}

/* 8:05a7 */
i16 sub_8_05a7(i16 a_6, i16 a_8)
{
    Sprite *v_6;
    Sprite *v_a;

    v_6 = g_fish[a_8].sprite;
    if (v_6 == (Sprite *)0xffff)
        return 0;
    if (v_6 != NULL) {
        v_a = g_stage->first;
        while (v_a != NULL) {
            if (v_a->species == 87 && v_a->cur.rect.left <= v_6->cur.rect.right && v_6->cur.rect.left <= v_a->cur.rect.right && v_a->cur.rect.top <= v_6->cur.rect.bottom && v_6->cur.rect.top <= v_a->cur.rect.bottom)
                return 1;
            v_a = v_a->next;
        }
    } else
        return Reef_Distance(g_fish[a_6].pos, g_fish[a_8].pos) <= 100;
    return 0;                           /* the original has none: AX is the end of the list, 0 */
}

/* 8:0688 */
void sub_8_0688(Stage *a_6, Sprite *a_a)
{
    i16 v_4;
    i16 v_6;
    RECT v_e;
    RECT v_16;
    RECT v_1e;
    i16 v_20;
    i16 v_22;

    v_1e = a_a->cur.rect;
    g_fish->state &= -257;
    v_4 = a_6->f_1c;
    for (v_6 = 0; v_6 < v_4; v_6++) {
        v_e.top = a_6[0].f_5a[v_6].top;
        v_e.left = a_6[0].f_5a[v_6].left;
        v_e.bottom = a_6[0].f_5a[v_6].bottom;
        v_e.right = a_6[0].f_5a[v_6].right;
        IntersectRect(&v_16, &a_a->cur.rect, &v_e);
        if ((v_20 = (v_16.right - v_16.left) * (v_16.bottom - v_16.top)) != 0) {
            if (a_a->cur.rect.bottom > v_e.bottom)
                break;
            v_22 = (v_1e.right - v_1e.left) * (v_1e.bottom - v_1e.top);
            if (v_22 / 2 < v_20 && g_fish->last.x == g_fish->pos.x && g_fish->last.y == g_fish->pos.y) {
                g_fish->state |= 256;
                return;
            }
        }
    }
}
