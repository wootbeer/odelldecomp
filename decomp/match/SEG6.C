#include "ODELL.H"

int g_0344 = 60;
int g_0346 = 0;
long g_0348[60] = {
    18874579, 13500879, 19268386, 15663686, 17433258, 15336303, 10879749, 12452473, 8716986, 11076456,
    9306710, 2556558, 19203281, 14353464, 10683586, 9569365, 7996740, 8389709, 7472370, 5244060, 37945627,
    37355713, 35913875, 33358043, 27984301, 24248780, 24182953, 38667034, 37880461, 37159612, 30802632,
    30409518, 25035724, 24642403, 24445585, 23724564, 34145565, 36635663, 25298230, 24315026, 59376015,
    58654859, 58851813, 55181701, 52953435, 51642423, 50200903, 47120577, 44564890, 53740474, 48628694,
    42927026, 61998463, 60425489, 59639252, 59966841, 52692209, 61670472, 61146572, 53019909
};
RECT g_0438[20] = {
    { 0, 0, 1536, 960 }, { 0, 0, 1536, 480 }, { 0, 160, 1536, 800 }, { 0, 480, 1536, 1120 },
    { 384, 80, 1280, 240 }, { 256, 160, 1408, 800 }, { 0, 852, 1536, 960 }, { 0, 53, 512, 640 },
    { 1706, 240, 1152, 746 }, { 0, 0, 1536, 746 }, { 0, 240, 1536, 960 }, { 0, 0, 768, 320 },
    { 256, 0, 1280, 426 }, { 768, 0, 1536, 426 }, { 0, 0, 512, 400 }, { 0, 0, 1536, 400 },
    { 256, 0, 1366, 480 }, { 682, 320, 1280, 426 }, { 0, 0, 1536, 960 }, { 341, 53, 1366, 960 }
};
POINT g_04d8[12] = {
    { 55, 618 }, { 374, 770 }, { 471, 788 }, { 443, 915 }, { 552, 528 }, { 662, 504 }, { 743, 554 },
    { 942, 492 }, { 691, 835 }, { 840, 806 }, { 901, 799 }, { 1095, 630 }
};
POINT g_0508[5] = {
    { 462, 220 }, { 614, 240 }, { 768, 160 }, { 960, 160 }, { 1152, 120 }
};
POINT g_051c[6] = {
    { 563, 672 }, { 408, 704 }, { 682, 600 }, { 852, 426 }, { 1152, 400 }, { 1280, 600 }
};
POINT g_0534[11] = {
    { 186, 243 }, { 146, 446 }, { 175, 877 }, { 597, 818 }, { 715, 728 }, { 889, 479 }, { 919, 912 },
    { 1169, 700 }, { 1247, 222 }, { 970, 269 }, { 1159, 465 }
};
unsigned g_0560 = 0;
int g_0562 = 0;
int g_0564 = 0;
int g_0566 = 0;
int g_0568 = 0;
int g_056a = 0;
unsigned g_0eba;
int g_0ebc;
POINT g_0ebe;
unsigned g_0ec2;
unsigned g_0ec4;
unsigned g_0ec6;
int g_0ec8;
unsigned g_0eca;
unsigned g_0ecc;
unsigned g_0ece;
unsigned g_0ed0;
unsigned g_0ed2;
int g_0ed4;
unsigned g_0ed6;
int g_firstOnScreen[10];
unsigned g_0eec;
Fish far *g_fish;
Species far *g_0ef2;

/* 6:0000 */
void far sub_6_0000(void)
{
}

/* 6:000e */
void far Reef_Init(int a_6, int a_8)
{
    unsigned v_4;

    g_0ebc = a_8;
    for (v_4 = 0; v_4 < 10; v_4++)
        g_firstOnScreen[v_4] = 255;
    g_0ed6 = 10;
    g_0ed4 = 1;
    g_0346 = 1;
    g_0eec = 0;
    Reef_Populate(a_6, a_8);
}

/* 6:0067 */
void far sub_6_0067(void)
{
    if (g_0346 != 0)
        g_0346 = 0;
}

/* 6:0082 */
Fish far * far sub_6_0082(void)
{
    if (g_0568 != 0)
        g_fish->custom = g_056a;
    else
        g_fish->custom = 0;
    return g_fish;
}

/* 6:00b7 */
void far Reef_Attach(Fish far *a_6)
{
    unsigned v_4;
    Fish far *v_8;

    g_fish = a_6;
    if (g_fish[1].species == 22)
        g_0ebc = 2;
    else
        g_0ebc = 1;
    g_0eec = 0;
    for (v_4 = 0; v_4 < 119; v_4++) {
        if (g_fish[v_4].state != 0x400)
            g_0eec++;
    }
    g_0ed6 = 10;
    g_0346 = 1;
    for (v_4 = 0; v_4 < 10; v_4++)
        g_firstOnScreen[v_4] = 255;
    for (v_4 = 0; v_4 < 119; v_4++) {
        v_8 = Fish_Get(v_4);
        if (!(v_8->state & 0x400)) {
            v_8->next = g_firstOnScreen[v_8->screen];
            v_8->prev = 255;
            if (g_firstOnScreen[v_8->screen] != 255)
                g_fish[g_firstOnScreen[v_8->screen]].prev = v_4;
            g_firstOnScreen[v_8->screen] = v_4;
        }
    }
    if (g_fish->custom != 0) {
        g_0568 = 1;
        g_056a = g_fish->custom;
    }
}

/* 6:01d5 */
void far Reef_Tick(void)
{
    if (g_0eec < 108)
        Reef_Restock(g_0ebc);
    for (g_0eba = 0; g_0eba < 50; g_0eba++)
        Fish_Update(g_0eba);
    for (g_0eba = 50; g_0eba < 119; g_0eba++) {
        if (g_fish[g_0eba].species == 45)
            Fish_Update(g_0eba);
    }
}

/* 6:0241 */
void far Fish_Update(int a_6)
{
    int v_4;
    Species far *v_8;
    Fish far *v_c;
    Fish far *v_10;

    v_c = Fish_Get(a_6);
    if (v_c->other != 255)
        v_10 = Fish_Get(v_c->other);
    else
        v_10 = NULL;
    v_8 = Species_Get(v_c->species);
    sub_6_2c88(a_6);
    if (v_c->state & 8)
        g_0ec8 = Reef_Distance(v_c->pos, v_c->target);
    else if (v_c->state & 0x861864)
        g_0ec8 = Reef_Distance(v_c->pos, v_10->pos);
    else if (v_c->state & 0x2203)
        g_0ec8 = Reef_Distance(v_c->pos, v_c->target);
    else
        g_0ec8 = 0;
    g_0ebe = v_c->last;
    v_c->last = v_c->pos;
    if (v_c->state & 0x200400)
        return;
    if (v_c->state & 0x8000) {
        if (v_c->screen == g_157a)
            sub_6_27e5(a_6, v_c->other);
        else
            Fish_Remove(a_6);
        return;
    }
    if (!(v_c->state & 0x100000) && (v_c->energy < 1 || v_c->health < 1)) {
        sub_6_0e6f(a_6);
        return;
    }
    if (a_6 == 0 && v_8->f_2a0 == 0)
        v_c->health = 0x1f40;
    if (v_c->state & 0x100000) {
        if (v_c->energy < 0) {
            v_c->state = 0x400;
            g_0564 = 28;
        } else if (v_c->health < 0) {
            v_c->state = 0x400;
            g_0564 = 29;
        }
        if (v_c->state & 128)
            sub_6_1839(a_6, g_0ec6);
        Fish_UpdateScreen(a_6);
        return;
    }
    if (v_c->state & 128) {
        sub_6_1d6b(a_6);
        return;
    }
    if (v_c->state & 0x10000 || (v_c->timer-- > 0 && v_c->screen != g_157a)) {
        if (v_c->state & 16) {
            if (v_c->state & 8)
                sub_6_27a8(a_6, v_c->target, 3);
            else
                sub_6_25d3(a_6, v_c->other, 3);
        } else if (v_c->state & 2)
            sub_6_27a8(a_6, v_c->target, 3);
        else if (v_c->state & 0x9044)
            sub_6_25d3(a_6, v_c->other, 2);
        else if (v_c->state & 0x2200)
            sub_6_27a8(a_6, v_c->target, 2);
        else
            sub_6_27a8(a_6, v_c->target, 1);
        return;
    }
    if (v_c->state & 0x80000) {
        Fish_Bite(a_6, v_c->other);
        return;
    }
    if (v_c->state & 0x60000) {
        if (a_6 == 0) {
            if (v_c->state & 8)
                sub_6_27a8(a_6, v_c->target, 3);
            else
                sub_6_25d3(a_6, v_c->other, 3);
        }
        return;
    }
    if (v_c->state & 2) {
        if (g_0ec8 > 75)
            sub_6_27a8(a_6, v_c->target, 3);
        else
            Fish_SetIdle(a_6);
        return;
    }
    if (v_c->state & 32) {
        if (v_c->health >= 0x1f40)
            Fish_SetIdle(a_6);
        else
            sub_6_2911(a_6, 1, 1);
        return;
    }
    if (v_c->state & 0x800) {
        if (v_10->state & 32 && g_0ec8 < 15)
            v_c->energy += 50;
        else
            Fish_SetIdle(a_6);
        return;
    }
    if (g_0ecc != 255 && !(v_c->state & 0x196)) {
        sub_6_0d08(a_6, g_0ecc);
        return;
    }
    if (v_c->energy <= 0x1388 && v_8->f_2aa != 2 && !(v_c->state & 0x2014)) {
        if (g_0ece != 255)
            sub_6_1e8d(a_6, g_0ece);
        else
            sub_6_27e5(a_6, rand() % 9);
        return;
    }
    if (g_0eca != 255 && !(v_c->state & 0x196)) {
        sub_6_0c53(a_6, g_0eca);
        return;
    }
    if (v_c->state & 0x2000) {
        if (g_0ec8 < 25)
            Fish_SetIdle(a_6);
        else
            sub_6_27a8(a_6, v_c->target, 2);
        return;
    }
    if (v_c->state & 4) {
        if (v_c->state & 8) {
            sub_6_27a8(a_6, v_c->target, 3);
            if (g_0ec8 <= 100)
                v_c->state = v_c->state & 8 | 16;
        } else if (v_10->state & 0x400 || v_10->state & 0x100 || g_0ec8 > 512)
            Fish_SetIdle(a_6);
        else if (g_0ec8 <= 100)
            sub_6_0e1c(a_6, v_c->other);
        else if (a_6 == 0)
            sub_6_25d3(a_6, v_c->other, 3);
        else
            sub_6_25d3(a_6, v_c->other, 2);
        return;
    }
    if (v_c->state & 16) {
        if (v_10->state & 0x400 || v_10->state & 0x100)
            Fish_SetIdle(a_6);
        else if (sub_11_12be(a_6, v_c->other) != 0) {
            v_4 = v_8->eats[v_10->species];
            if (a_6 != 0) {
                if (v_4 == 1) {
                    v_c->state = 0x20000;
                    if (sub_6_2b80(a_6, v_c->other) != 0)
                        v_10->state = 0x200000;
                } else if (v_4 == 11) {
                    v_c->state = 0x40000;
                    if (sub_6_2b80(a_6, v_c->other) != 0)
                        v_10->state = 0x200000;
                } else
                    Fish_SetIdle(a_6);
            } else {
                g_0560 = v_4;
                g_0562 = v_10->species;
                if (v_4 == 11 || v_4 == 15 || v_4 == 16 || v_4 == 17) {
                    v_c->state = v_c->state & 8 | 0x40000;
                    if (sub_6_2b80(a_6, v_c->other) != 0)
                        v_10->state = 0x200000;
                } else {
                    v_c->state = v_c->state & 8 | 0x20000;
                    if (sub_6_2b80(a_6, v_c->other) != 0)
                        v_10->state = 0x200000;
                }
            }
        } else if (v_c->state & 8)
            sub_6_27a8(a_6, v_c->target, 3);
        else
            sub_6_0e1c(a_6, v_c->other);
        if (v_c->screen != g_157a && v_c->state & 0x60000)
            Fish_Bite(a_6, v_c->other);
        return;
    }
    if (v_c->state & 0x200) {
        if (g_0ec8 <= 75) {
            v_c->state = 0x100;
            v_c->target = v_c->pos;
            sub_6_2911(a_6, 1, 0);
            v_c->timer = 0;
        } else if (sub_6_2bf9(a_6, v_c->other) != 0 && !(v_10->state & 0x400))
            sub_6_27a8(a_6, v_c->target, 3);
        else
            Fish_SetIdle(a_6);
        return;
    }
    if (v_c->state & 0x100 && g_0ecc != 255) {
        v_c->target = v_c->pos;
        sub_6_2911(a_6, 1, 0);
        return;
    }
    if (v_c->state & 0x800000 && v_c->screen == v_10->screen) {
        if (g_0ec8 <= 25)
            Fish_SetIdle(a_6);
        else
            sub_6_1f6b(a_6, v_c->other);
        return;
    }
    if (v_c->state & 0x40) {
        if (g_0ec8 <= 15 && v_10->other == a_6)
            sub_6_16a9(v_c->other, a_6);
        else
            sub_6_25d3(a_6, v_c->other, 2);
        return;
    }
    if (v_c->species == 39) {
        if (g_0ed0 != 255) {
            if (Reef_Distance(v_c->pos, g_fish[g_0ed0].pos) > 5) {
                sub_6_25d3(a_6, g_0ed0, 2);
                v_c->state = 0x1000;
                v_c->timer = 10;
                return;
            } else
                v_c->state = 0;
        } else
            sub_6_27e5(a_6, rand() % 9);
        return;
    }
    if (v_c->state & 0x1000 && g_0ec8 < 75) {
        Fish_SetIdle(a_6);
        return;
    }
    if (v_c->state & 0x4000) {
        if (v_10->state == 0x400)
            Fish_SetIdle(a_6);
        else if (Reef_Distance(v_c->pos, v_10->pos) > 15)
            sub_6_25d3(a_6, v_c->other, 2);
        else
            sub_6_16a9(a_6, v_c->other);
        return;
    }
    if (g_0ec2 != 255) {
        sub_6_1f21(a_6, g_0ec2);
        return;
    }
    if (v_c->energy <= 0x1f40 && g_0ece != 255 && v_8->f_2aa != 2) {
        sub_6_1e8d(a_6, g_0ece);
        return;
    }
    if (v_c->health <= 0x9c4 && v_8->f_2a0 != 0 && v_8->f_2aa != 2) {
        if (g_0ed2 != 255)
            sub_6_1ed7(a_6, g_0ed2);
        else
            sub_6_27e5(a_6, rand() % 9);
        return;
    }
    if (v_8->f_29c != 0) {
        if (g_0ed0 != 255 && g_0ed0 != a_6) {
            sub_6_25d3(a_6, g_0ed0, 0x66);
            v_c->state = 0x1000;
            v_c->timer = 10;
            return;
        } else
            sub_6_27e5(a_6, rand() % 9);
        return;
    }
    sub_6_2059(a_6);
    return;
}

/* 6:0c53 */
void far sub_6_0c53(int a_6, int a_8)
{
    Species far *v_6;
    Fish far *v_a;
    Fish far *v_e;

    v_a = Fish_Get(a_8);
    v_e = Fish_Get(a_6);
    v_6 = Species_Get(v_e->species);
    switch (v_6[0].f_148[v_a->species]) {
    case 0:
        Fish_SetIdle(a_6);
        return;
    case 1:
        sub_6_1e8d(a_6, a_8);
        break;
    case 2:
        sub_6_1771(a_6, a_8, 3);
        return;
    case 3:
        sub_6_1fb5(a_6, a_8);
        break;
    case 4:
        sub_6_1839(a_6, a_8);
        return;
    }
}

/* 6:0d08 */
void far sub_6_0d08(int a_6, int a_8)
{
    Species far *v_6;
    Species far *v_a;
    Fish far *v_e;
    Fish far *v_12;
    int v_14;

    v_e = Fish_Get(a_8);
    v_12 = Fish_Get(a_6);
    v_6 = Species_Get(v_12->species);
    v_a = Species_Get(v_e->species);
    if (v_a->f_2a0 != 0 && v_6->f_29e != 0 && !(v_e->state & 32) && (v_12->health < 0x9c4 || (a_8 == 0 && v_e->health < 0x1b58)))
        sub_6_1f21(a_6, a_8);
    else {
        v_14 = v_6[0].f_0a4[v_e->species];
        switch (v_14) {
        case 1:
            sub_6_0e1c(a_6, a_8);
            break;
        case 2:
            sub_6_1771(a_6, a_8, 3);
            return;
        case 3:
            sub_6_1fb5(a_6, a_8);
            break;
        case 4:
            sub_6_1839(a_6, a_8);
            break;
        case 6:
            sub_6_1f21(a_6, a_8);
            break;
        }
    }
}

/* 6:0e1c */
void far sub_6_0e1c(int a_6, int a_8)
{
    sub_6_25d3(a_6, a_8, 3);
    sub_6_2911(a_6, 3, 0);
    g_fish[a_6].state = 16;
    g_fish[a_6].timer = 2;
}

/* 6:0e6f */
void far sub_6_0e6f(int a_6)
{
    Fish far *v_6;

    v_6 = Fish_Get(a_6);
    if (v_6->screen == g_157a && a_6 != 0) {
        v_6->state = 0x8000;
        v_6->timer = 20;
        sub_6_27e5(a_6, (unsigned)(g_157a + 1) % 9);
    } else
        Fish_Remove(a_6);
}

/* 6:0ed4 */
void far Fish_Bite(int a_6, int a_8)
{
    Fish far *v_6;
    Fish far *v_a;
    Species far *v_e;
    Species far *v_12;
    int v_14;
    int v_16;
    int v_18;

    v_14 = 1;
    v_6 = Fish_Get(a_6);
    v_a = Fish_Get(a_8);
    v_12 = Species_Get(v_6->species);
    v_e = Species_Get(v_a->species);
    v_16 = v_12[0].eats[v_a->species];
    switch (v_16) {
    case 1:
        v_18 = v_e->length * 450;
        if (a_6 == 0 && v_18 < 400)
            v_18 = 400;
        if (v_6->state & 8 && v_a->species == 30)
            v_18 = 10;
        v_6->energy += (long)v_18;
        if ((v_a->species < 77 || v_a->species == 82) && !(v_6->state & 8))
            Fish_Remove(a_8);
        else if (a_6 != 0)
            v_6->energy = 0x2710;
        if (a_8 == 0) {
            g_0564 = 1;
            g_0566 = v_6->species;
        }
        break;
    case 10:
        if ((v_a->species < 77 || v_a->species == 82) && !(v_6->state & 8))
            Fish_Remove(a_8);
        if (a_8 == 0) {
            g_0564 = 1;
            g_0566 = v_6->species;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 8:
    case 9:
    case 12:
        Fish_SetIdle(a_8);
        break;
    case 5:
        v_6->energy -= 0x5dc;
        if ((v_a->species < 77 || v_a->species == 82) && !(v_6->state & 8))
            Fish_Remove(a_8);
        if (a_6 == 0) {
            g_0564 = 5;
            g_0566 = v_a->species;
        }
        break;
    case 6:
        v_6->energy -= 0xfa0;
        if ((v_a->species < 77 || v_a->species == 82) && !(v_6->state & 8))
            Fish_Remove(a_8);
        if (a_6 == 0) {
            g_0564 = 6;
            g_0566 = v_a->species;
        }
        break;
    case 7:
        v_6->energy -= 0x1f40;
        if ((v_a->species < 77 || v_a->species == 82) && !(v_6->state & 8))
            Fish_Remove(a_8);
        if (a_6 == 0) {
            g_0564 = 7;
            g_0566 = v_a->species;
        }
        break;
    case 15:
        v_6->energy -= 0x5dc;
        if (!(v_6->state & 8))
            v_a->energy -= 50;
        if (v_a->species == 30) {
            if (!(v_6->state & 8)) {
                v_a->energy -= 0x7d0;
                if (v_a->energy < 1)
                    Fish_Remove(a_8);
            }
        } else if ((v_a->species < 77 || v_a->species == 82) && !(v_6->state & 8)) {
            if (v_a->energy < 1)
                Fish_Remove(a_8);
            else if (a_8 != 0)
                sub_6_1771(a_8, a_6, 3);
        }
        if (a_6 == 0) {
            g_0564 = 15;
            g_0566 = v_a->species;
        }
        break;
    case 16:
        v_6->energy -= 0xfa0;
        if (v_a->species == 30) {
            if (!(v_6->state & 8)) {
                v_a->energy -= 0x7d0;
                if (v_a->energy < 1)
                    Fish_Remove(a_8);
                else if (v_6->energy < 0x2710)
                    v_14 = 0;
            }
        } else if (v_a->species < 77 || v_a->species == 82) {
            v_a->energy -= 50;
            if (v_a->energy < 1)
                Fish_Remove(a_8);
            else if (a_8 != 0)
                sub_6_1771(a_8, a_6, 3);
        }
        if (a_6 == 0) {
            g_0564 = 16;
            g_0566 = v_a->species;
        }
        break;
    case 17:
        v_6->energy -= 0x1f40;
        if (v_a->species == 30) {
            if (!(v_6->state & 8)) {
                v_a->energy -= 0x7d0;
                if (v_a->energy < 1)
                    Fish_Remove(a_8);
                else if (v_6->energy < 0x2710)
                    v_14 = 0;
            }
        } else if (v_a->species < 77 || v_a->species == 82) {
            v_a->energy -= 50;
            if (v_a->energy < 1)
                Fish_Remove(a_8);
            else if (a_8 != 0)
                sub_6_1771(a_8, a_6, 3);
        }
        if (a_6 == 0) {
            g_0564 = 17;
            g_0566 = v_a->species;
        }
        break;
    case 11:
        v_18 = v_e->length * 50;
        if (a_6 == 0 && v_18 < 150)
            v_18 = 150;
        if (v_6->state & 8 && v_a->species == 30)
            v_18 = 10;
        v_6->energy += (long)v_18;
        if (v_a->species == 30) {
            if (!(v_6->state & 8)) {
                v_a->energy -= 0x7d0;
                if (v_a->energy < 1)
                    Fish_Remove(a_8);
                else if (a_6 != 0)
                    v_6->energy = 0x2710;
            }
        } else if (v_a->species < 77 || v_a->species == 82) {
            v_a->energy -= 50;
            if (v_a->energy < 1)
                Fish_Remove(a_8);
            else if (a_8 != 0)
                sub_6_1771(a_8, a_6, 3);
        } else if (a_6 != 0)
            v_6->energy = 0x2710;
        if (a_8 == 0) {
            g_0564 = 15;
            g_0566 = v_6->species;
        }
        break;
    }
    if (v_a->species == 79)
        Fish_SetIdle(a_8);
    Fish_SetIdle(a_6);
    return;
}

/* 6:1486 */
void far sub_6_1486(int a_6, int a_8)
{
    Fish far *v_6;
    Fish far *v_a;
    Species far *v_e;
    Species far *v_12;
    unsigned v_14;

    v_6 = Fish_Get(a_6);
    v_a = Fish_Get(a_8);
    v_e = Species_Get(v_6->species);
    v_12 = Species_Get(v_a->species);
    if (v_e[0].eats[v_a->species] == 1) {
        v_14 = v_12->length * 450;
        if (a_6 == 0 && v_14 < 400)
            v_14 = 400;
        v_6->energy += (long)v_14;
    }
    if (a_8 == 0) {
        g_0564 = 1;
        g_0566 = v_6->species;
    }
    Fish_Remove(a_8);
}

/* 6:153f */
void far Fish_Remove(int a_6)
{
    Fish far *v_6;

    v_6 = Fish_Get(a_6);
    v_6->state = 0x400;
    v_6->timer = 0;
    g_0eec--;
    if (v_6->prev == 255) {
        g_firstOnScreen[v_6->screen] = v_6->next;
        if (v_6->next != 255)
            g_fish[v_6->next].prev = 255;
    } else {
        g_fish[v_6->prev].next = v_6->next;
        if (v_6->next != 255)
            g_fish[v_6->next].prev = v_6->prev;
    }
    v_6->other = 255;
    v_6->prev = 255;
    v_6->next = 255;
}

/* 6:15f5 */
int far sub_6_15f5(int a_6)
{
    int v_4;
    int v_6;
    Species far *v_a;
    Fish far *v_e;
    int v_10;
    int v_12;

    v_12 = g_fish[a_6].prev;
    v_10 = 255;
    v_4 = a_6;
    while (v_4 != 255) {
        v_e = Fish_Get(v_4);
        v_a = Species_Get(v_e->species);
        if (v_a->f_2aa != 2 && v_a->f_29e == 0 && v_4 != 0) {
            v_6 = v_e->next;
            Fish_Remove(v_4);
            v_4 = v_6;
        } else {
            if (v_10 == 255)
                v_10 = v_4;
            v_4 = v_e->next;
        }
    }
    if (v_10 == 255)
        return v_12;
    else
        return v_10;
}

/* 6:16a9 */
void far sub_6_16a9(int a_6, int a_8)
{
    Fish far *v_6;
    Fish far *v_a;

    v_6 = Fish_Get(a_6);
    v_a = Fish_Get(a_8);
    v_6->state = 0x800;
    v_6->timer = 0;
    v_6->other = a_8;
    sub_6_2911(a_6, 1, 0);
    v_a->state = 32;
    v_a->timer = 0;
    v_a->other = a_6;
    sub_6_2911(a_8, 1, 1);
}

/* 6:1729 */
void far sub_6_1729(int a_6, int a_8)
{
    Fish far *v_6;

    v_6 = Fish_Get(a_6);
    if (!(v_6->state & 0x200000)) {
        sub_6_1771(a_6, a_8, 3);
        v_6->energy -= 50;
    }
}

/* 6:1771 */
void far sub_6_1771(int a_6, int a_8, int a_a)
{
    Fish far *v_6;
    Fish far *v_a;
    int v_c;
    int v_e;
    POINT v_12;

    v_6 = Fish_Get(a_6);
    v_a = Fish_Get(a_8);
    if (v_6->pos.x < v_a->pos.x)
        v_c = -150;
    else
        v_c = 150;
    if (v_6->pos.y < v_a->pos.y)
        v_e = -150;
    else
        v_e = 150;
    v_12.x = v_6->pos.x + v_c;
    v_12.y = v_6->pos.y + v_e;
    Reef_WrapPoint(&v_12);
    sub_6_27a8(a_6, v_12, 3);
    v_6->other = a_8;
    v_6->state = 2;
    v_6->timer = 25;
    sub_6_2911(a_6, *(char far *)&a_a, 0);
}

/* 6:1839 */
void far sub_6_1839(int a_6, int a_8)
{
    Species far *v_6;
    Species far *v_a;
    Fish far *v_e;
    Fish far *v_12;
    Fish far *v_16;
    int v_18;
    int v_1a;
    int v_1c;
    int v_1e;

    v_12 = Fish_Get(a_6);
    if (g_0568 != 0) {
        v_6 = sub_6_286f(g_0ce8);
        v_1a = g_0ce8;
    } else {
        v_6 = Species_Get(v_12->species);
        v_1a = v_6->special;
    }
    v_12->other = 255;
    switch (v_1a) {
    case 0:
        Fish_SetIdle(a_6);
        break;
    case 6:
        v_12->other = a_8;
        sub_6_268b(a_6, a_8, 3);
        v_1e = g_firstOnScreen[v_12->screen];
        while (v_1e != 255) {
            v_16 = Fish_Get(v_1e);
            if (sub_8_05a7(a_6, v_1e) != 0) {
                v_18 = v_6[0].f_1ec[v_16->species];
                if (v_18 == 1 || v_18 == 3)
                    sub_6_1729(v_1e, a_6);
            }
            v_1e = v_16->next;
        }
        break;
    case 1:
        v_e = Fish_Get(a_8);
        v_1c = Reef_Distance(v_12->pos, v_e->pos);
        v_18 = v_6[0].f_1ec[v_e->species];
        if (v_1c < 25) {
            if (v_18 == 7) {
                v_e->energy -= 100;
                if (a_8 != 0)
                    sub_6_1771(a_8, a_6, 3);
            } else if (v_18 == 4) {
                sub_6_1486(a_6, a_8);
                v_e->other = 255;
            } else if (v_18 == 3)
                sub_6_1729(v_1e, a_6);
        }
        break;
    case 8:
        v_1e = g_firstOnScreen[v_12->screen];
        while (v_1e != 255) {
            v_16 = Fish_Get(v_1e);
            v_18 = v_6[0].f_1ec[v_16->species];
            v_1c = Reef_Distance(v_12->pos, v_16->pos);
            if (v_18 == 6 && v_1e != 0 && v_1c < 100)
                sub_6_1f6b(v_1e, a_6);
            v_1e = v_16->next;
        }
        break;
    case 7:
        v_1e = g_firstOnScreen[v_12->screen];
        while (v_1e != 255) {
            v_16 = Fish_Get(v_1e);
            v_a = Species_Get(v_16->species);
            if (v_a->f_2a0 != 0 && v_1e != 0)
                sub_6_1f6b(v_1e, a_6);
            v_1e = v_16->next;
        }
        break;
    case 2:
    case 10:
    case 11:
        v_e = Fish_Get(a_8);
        v_1c = Reef_Distance(v_12->pos, v_e->pos);
        v_18 = v_6[0].f_1ec[v_e->species];
        if (v_1c < 25) {
            if (v_18 == 7) {
                v_e->energy -= 100;
                sub_6_1771(a_8, a_6, 3);
            } else if (v_18 == 4) {
                sub_6_1486(a_6, a_8);
                v_e->other = 255;
            } else if (v_18 == 1 || v_18 == 3)
                sub_6_1729(a_8, a_6);
        }
        break;
    case 5:
        v_1e = g_firstOnScreen[v_12->screen];
        while (v_1e != 255) {
            v_16 = Fish_Get(v_1e);
            v_18 = v_6[0].f_1ec[v_16->species];
            v_1c = Reef_Distance(v_12->pos, v_16->pos);
            if (v_16->state & 20 && v_16->other == a_6 && v_1c < 100 && (v_18 == 3 || v_18 == 1))
                sub_6_1771(v_1e, a_6, 3);
            v_1e = v_16->next;
        }
        v_12->state = 128;
        break;
    case 4:
        v_1e = g_firstOnScreen[v_12->screen];
        while (v_1e != 255) {
            v_16 = Fish_Get(v_1e);
            v_18 = v_6[0].f_1ec[v_16->species];
            if (v_16->state & 20 && v_16->other == a_6) {
                if (v_18 == 7) {
                    v_16->energy -= 100;
                    sub_6_1771(v_1e, a_6, 3);
                } else if (v_18 == 4) {
                    sub_6_1486(a_6, v_1e);
                    v_12->other = 255;
                } else if (v_18 == 1 || v_18 == 3)
                    sub_6_1729(v_1e, a_6);
            }
            v_1e = v_16->next;
        }
        v_12->state = 128;
        break;
    case 9:
        v_1e = g_firstOnScreen[v_12->screen];
        while (v_1e != 255) {
            v_16 = Fish_Get(v_1e);
            if (v_16->species == 79) {
                sub_6_27a8(v_1e, v_12->pos, 1);
                v_16->state = 1;
                v_16->timer = 5;
            } else if (v_16->species == 59)
                sub_6_1771(v_1e, a_6, 3);
            v_1e = v_16->next;
        }
        break;
    }
    v_12->state = 128;
}

/* 6:1d6b */
void far sub_6_1d6b(int a_6)
{
    Species far *v_6;
    Fish far *v_a;
    Fish far *v_e;
    int v_10;
    int v_12;
    int v_14;
    int v_16;

    v_a = Fish_Get(a_6);
    if (g_0568 != 0) {
        v_6 = sub_6_286f(g_0ce8);
        v_10 = g_0ce8;
    } else {
        v_6 = Species_Get(v_a->species);
        v_10 = v_6->special;
    }
    v_16 = 1;
    if (v_10 == 5 || v_10 == 4) {
        v_14 = g_firstOnScreen[v_a->screen];
        while (v_14 != 255) {
            v_e = Fish_Get(v_14);
            v_12 = v_6[0].f_1ec[v_e->species];
            if (a_6 != v_14 && Reef_Distance(v_a->pos, v_e->pos) <= 100 && v_e->state & 22 && v_e->other == a_6) {
                if (v_12 != 2 && v_12 != 0)
                    sub_6_1729(v_14, a_6);
                v_16 = 0;
            }
            v_14 = v_e->next;
        }
    }
    if (v_16 != 0)
        Fish_SetIdle(a_6);
}

/* 6:1e8d */
void far sub_6_1e8d(int a_6, int a_8)
{
    Fish far *v_6;

    v_6 = Fish_Get(a_6);
    sub_6_25d3(a_6, a_8, 2);
    v_6->state = 4;
    v_6->timer = 10;
    v_6->other = a_8;
}

/* 6:1ed7 */
void far sub_6_1ed7(int a_6, int a_8)
{
    Fish far *v_6;

    v_6 = Fish_Get(a_6);
    sub_6_25d3(a_6, a_8, 2);
    v_6->state = 64;
    v_6->timer = 15;
    v_6->other = a_8;
}

/* 6:1f21 */
void far sub_6_1f21(int a_6, int a_8)
{
    Fish far *v_6;

    v_6 = Fish_Get(a_6);
    sub_6_25d3(a_6, a_8, 2);
    v_6->state = 0x4000;
    v_6->timer = 10;
    v_6->other = a_8;
}

/* 6:1f6b */
void far sub_6_1f6b(int a_6, int a_8)
{
    Fish far *v_6;

    v_6 = Fish_Get(a_6);
    sub_6_25d3(a_6, a_8, 2);
    v_6->state = 0x800000;
    v_6->timer = 15;
    v_6->other = a_8;
}

/* 6:1fb5 */
void far sub_6_1fb5(int a_6, int a_8)
{
    int v_4;
    int v_6;
    int v_8;
    unsigned v_a;
    POINT v_e;
    Fish far *v_12;

    v_12 = Fish_Get(a_6);
    v_4 = 0;
    v_6 = 0x5ff;
    v_e = v_12->pos;
    for (v_a = 0; v_a < g_0344; v_a++) {
        v_8 = Reef_Distance(v_e, *(POINT far *)&g_0348[v_a]);
        if (v_8 < v_6) {
            v_6 = v_8;
            v_4 = v_a;
        }
    }
    sub_6_27a8(a_6, *(POINT far *)&g_0348[v_4], 3);
    v_12->state = 512;
    v_12->timer = 10;
    v_12->other = a_8;
}

/* 6:2059 */
void far sub_6_2059(int a_6)
{
    Fish far *v_6;
    Species far *v_a;
    POINT v_e;
    unsigned v_10;

    v_6 = Fish_Get(a_6);
    v_a = Species_Get(v_6->species);
    if (a_6 == 0)
        v_6->state = 0x100000;
    else if (v_6->species == 39)
        v_6->state = 0;
    else if (v_6->state & 1 && Reef_Distance(v_6->pos, v_6->target) > 25)
        sub_6_27a8(a_6, v_6->target, 1);
    else if (v_a->f_2aa == 2 || v_a->f_294 == 0)
        sub_6_2911(a_6, 0, 0);
    else {
        if (v_6->state & 1) {
            if (Reef_Distance(v_6->pos, v_6->target) <= 100) {
                v_10 = 0;
                do {
                    v_e = sub_6_2ad9(v_a->region);
                } while (Reef_Distance(v_6->pos, v_e) < 150 && v_10++ < 15);
                sub_6_27a8(a_6, v_e, 1);
            } else
                sub_6_27a8(a_6, v_6->target, 1);
        } else
            sub_6_27a8(a_6, sub_6_2ad9(v_a->region), 1);
        v_6->state = 1;
        v_6->timer = 5;
    }
}

/* 6:21c7 */
void far Fish_SetIdle(int a_6)
{
    Fish far *v_6;

    v_6 = Fish_Get(a_6);
    if (a_6 == 0)
        v_6->state = 0x100000;
    else
        v_6->state = 0;
}

/* 6:2207 */
void far Fish_UpdateScreen(int a_6)
{
    int v_4;
    Fish far *v_8;
    Species far *v_c;

    v_8 = Fish_Get(a_6);
    v_c = Species_Get(v_8->species);
    if (v_c->f_2aa == 1 && a_6 != 0) {
        if (v_8->pos.x < g_0438[v_c->region].left)
            v_8->pos.x = g_0438[v_c->region].left;
        if (v_8->pos.x > g_0438[v_c->region].right)
            v_8->pos.x = g_0438[v_c->region].right;
        if (v_8->pos.y < g_0438[v_c->region].top)
            v_8->pos.y = g_0438[v_c->region].top;
        if (v_8->pos.y > g_0438[v_c->region].bottom)
            v_8->pos.y = g_0438[v_c->region].bottom;
    }
    Reef_WrapPoint(&v_8->pos);
    Reef_WrapPoint(&v_8->target);
    v_4 = v_8->screen;
    v_8->screen = v_8->pos.x / 512 % 3 + v_8->pos.y / 320 * 3;
    if (v_8->screen != v_4) {
        if (v_8->prev == 255) {
            g_firstOnScreen[v_4] = v_8->next;
            if (v_8->next != 255)
                g_fish[v_8->next].prev = 255;
        } else {
            g_fish[v_8->prev].next = v_8->next;
            if (v_8->next != 255)
                g_fish[v_8->next].prev = v_8->prev;
        }
        if (g_firstOnScreen[v_8->screen] != 255) {
            g_fish[g_firstOnScreen[v_8->screen]].prev = a_6;
            v_8->next = g_firstOnScreen[v_8->screen];
        } else
            v_8->next = 255;
        g_firstOnScreen[v_8->screen] = a_6;
        v_8->prev = 255;
    }
}

/* 6:2440 */
void far Reef_WrapPoint(POINT far *a_6)
{
    if (a_6->x < 0)
        a_6->x = a_6->x + 0x5ff;
    else if (a_6->x > 0x5ff)
        a_6->x -= 0x5ff;
    if (a_6->y < 0)
        a_6->y = 0;
    else if (a_6->y > 944)
        a_6->y = 944;
}

/* 6:2494 */
void far sub_6_2494(int a_6, POINT a_8, int a_c)
{
    int v_4;
    int v_6;
    int v_8;
    int v_a;
    Fish far *v_e;
    int v_10;
    int v_12;

    v_e = Fish_Get(a_6);
    v_10 = a_8.x - v_e->pos.x > 0 ? a_8.x - v_e->pos.x : -(a_8.x - v_e->pos.x);
    v_12 = a_8.y - v_e->pos.y > 0 ? a_8.y - v_e->pos.y : -(a_8.y - v_e->pos.y);
    if (v_10 > v_12) {
        v_4 = v_10;
        if ((v_4 > 0 ? v_4 : -v_4) > 767)
            ;
    } else
        v_4 = v_12;
    if ((a_c > 0 ? a_c : -a_c) > v_4)
        a_c = a_c < 0 ? -v_4 : v_4;
    if (v_4 != 0) {
        v_6 = v_e->pos.x - a_8.x;
        v_8 = v_e->pos.y - a_8.y;
        if (a_c == 0)
            a_c = 1;
        v_a = a_c * 0x3e8 / v_4;
        v_6 = v_6 * v_a / 0x3e8;
        v_8 = v_8 * v_a / 0x3e8;
        v_e->pos.x += v_6;
        v_e->pos.y += v_8;
    } else
        v_e->pos.x += a_c;
    v_e->target.x = a_8.x;
    v_e->target.y = a_8.y;
    Fish_UpdateScreen(a_6);
}

/* 6:25d3 */
void far sub_6_25d3(int a_6, int a_8, unsigned a_a)
{
    int v_4;
    int v_6;
    POINT v_a;

    v_6 = 0;
    if (a_a > 100) {
        a_a -= 100;
        v_6 = 1;
    }
    v_4 = -sub_6_26f9(a_6, a_a);
    if (v_4 == 0)
        v_4 = -1;
    v_a = g_fish[a_8].last;
    if (v_6 != 0) {
        v_a.x += rand() % 41 - 20;
        v_a.y += rand() % 41 - 20;
    }
    sub_6_2494(a_6, v_a, v_4);
    g_fish[a_6].other = a_8;
    sub_6_2911(a_6, *(char far *)&a_a, 0);
}

/* 6:268b */
void far sub_6_268b(int a_6, int a_8, int a_a)
{
    Fish far *v_6;
    Fish far *v_a;

    v_6 = Fish_Get(a_6);
    v_a = Fish_Get(a_8);
    sub_6_2494(a_6, v_a->pos, sub_6_26f9(a_6, a_a));
    v_6->other = a_8;
    sub_6_2911(a_6, *(char far *)&a_a, 0);
}

/* 6:26f9 */
int far sub_6_26f9(int a_6, int a_8)
{
    Species far *v_6;
    Fish far *v_a;
    int v_c;

    v_a = Fish_Get(a_6);
    v_6 = Species_Get(v_a->species);
    v_c = a_8 == 3 ? v_a->f_12 : a_8 == 2 ? v_a->f_16 : v_a->f_14;
    if (v_c == 0)
        v_c = 1;
    if (v_c < g_0ed6)
        v_c = g_0ed6;
    if (a_6 == 0)
        return v_c / 3;
    else
        return v_c / g_0ed6 + v_a->energy / 3000;
}

/* 6:27a8 */
void far sub_6_27a8(int a_6, POINT a_8, int a_c)
{
    sub_6_2494(a_6, a_8, -sub_6_26f9(a_6, a_c));
    sub_6_2911(a_6, *(char far *)&a_c, 0);
}

/* 6:27e5 */
void far sub_6_27e5(int a_6, unsigned a_8)
{
    Fish far *v_6;
    POINT v_a;

    v_6 = Fish_Get(a_6);
    v_a.x = (a_8 % 3 << 9) + rand() % 256;
    v_a.y = a_8 / 3 * 320 + rand() % 160;
    sub_6_27a8(a_6, v_a, 2);
    v_6->other = a_8;
    v_6->state = 0x2000;
    v_6->timer = 20;
}

/* 6:286f */
Species far * far sub_6_286f(int a_6)
{
    switch (a_6) {
    case 6:
        return Species_Get(6);
    case 11:
        return Species_Get(45);
    case 2:
        return Species_Get(76);
    case 0:
        return Species_Get(0);
    }
}

/* 6:28ba */
Species far * far Species_Get(int a_6)
{
    if (g_0568 != 0 && a_6 == 20)
        return &g_0ef2[g_056a];
    else
        return &g_0ef2[a_6];
}

/* 6:28f0 */
Fish far * far Fish_Get(int a_6)
{
    return &g_fish[a_6];
}

/* 6:2911 */
void far sub_6_2911(int a_6, char a_8, char a_a)
{
    Species far *v_6;
    Fish far *v_a;

    v_6 = Species_Get(g_fish[a_6].species);
    v_a = Fish_Get(a_6);
    if (a_8 == 0 && v_6->endurance > 0)
        v_a->energy--;
    else
        v_a->energy -= (long)(unsigned)(v_6->endurance == 1 ? v_6->endurance * a_8 : (unsigned)v_6->endurance * a_8 >> 1);
    if (v_6->f_2a0 != 0) {
        if (a_a != 0) {
            v_a->health += 266;
            if (v_a->health > 0x1f40)
                v_a->health = 0x1f40;
        } else
            v_a->health--;
    }
}

/* 6:29d2 */
int far Reef_Distance(POINT a_6, POINT a_a)
{
    int v_4;
    int v_6;

    v_4 = a_a.x - a_6.x > 0 ? a_a.x - a_6.x : -(a_a.x - a_6.x);
    v_6 = a_a.y - a_6.y > 0 ? a_a.y - a_6.y : -(a_a.y - a_6.y);
    if (v_4 > 0x5ff)
        v_4 = 0x5ff - v_4;
    if (v_4 > v_6)
        return v_4;
    else
        return v_6;
}

/* 6:2a3c */
int far sub_6_2a3c(int a_6, int a_8, int a_a)
{
    if (a_a == 20)
        return (a_6 >= g_0438[4].left && a_6 <= g_0438[4].right && a_8 <= g_0438[4].bottom && a_8 >= g_0438[4].top) ||
            (a_6 >= g_0438[6].left && a_6 <= g_0438[6].right && a_8 <= g_0438[6].bottom && a_8 >= g_0438[6].top);
    else
        return g_0438[a_a].left <= a_6 && g_0438[a_a].right >= a_6 && g_0438[a_a].bottom >= a_8 && g_0438[a_a].top <= a_8;
}

/* 6:2ad9 */
POINT far sub_6_2ad9(int a_6)
{
    POINT v_6;
    int v_8;
    int v_a;
    int v_c;

    if (a_6 == 20) {
        if (rand() % 2 == 1)
            v_8 = 4;
        else
            v_8 = 6;
    } else
        v_8 = a_6;
    v_a = g_0438[v_8].right - g_0438[v_8].left;
    v_c = g_0438[v_8].bottom - g_0438[v_8].top;
    v_6.x = g_0438[v_8].left + rand() % v_a;
    v_6.y = g_0438[v_8].top + rand() % v_c;
    return v_6;
}

/* 6:2b80 */
int far sub_6_2b80(int a_6, int a_8)
{
    Species far *v_6;
    Fish far *v_a;
    Fish far *v_e;

    v_a = Fish_Get(a_6);
    v_e = Fish_Get(a_8);
    v_6 = Species_Get(v_e->species);
    if (v_6[0].f_0a4[v_a->species] == 4 || v_6[0].f_148[v_a->species] == 4)
        return 0;
    else
        return 1;
}

/* 6:2bf9 */
char far sub_6_2bf9(int a_6, int a_8)
{
    Species far *v_6;
    char v_7;
    char pad_7[1];           /* not used */
    Fish far *v_c;
    Fish far *v_10;

    v_c = Fish_Get(a_6);
    v_10 = Fish_Get(a_8);
    v_6 = Species_Get(v_10->species);
    v_7 = v_c->screen == v_10->screen && Reef_Distance(v_c->pos, v_10->pos) <= 200 && !(v_10->state & 256) && v_6->f_2a8 == 0;
    return v_7;
}

/* 6:2c88 */
void far sub_6_2c88(int a_6)
{
    unsigned v_4;
    Fish far *v_8;
    Fish far *v_c;
    int v_e;
    int v_10;
    int v_12;
    int v_14;
    int v_16;
    int v_18;
    int v_1a;
    int v_1c;
    Species far *v_20;
    Species far *v_24;

    g_0ed2 = 255;
    g_0ed0 = 255;
    g_0ece = 255;
    g_0ecc = 255;
    g_0eca = 255;
    g_0ec6 = 255;
    g_0ec2 = 255;
    g_0ec4 = 0x5ff;
    v_10 = 0x5ff;
    v_12 = 200;
    v_14 = 200;
    v_16 = 200;
    v_18 = 200;
    v_1a = 200;
    v_c = Fish_Get(a_6);
    v_24 = Species_Get(v_c->species);
    v_4 = g_firstOnScreen[v_c->screen];
    v_1c = 0;
    while (v_4 != 255 && v_1c < 119) {
        v_8 = Fish_Get(v_4);
        if (v_4 != a_6) {
            v_20 = Species_Get(v_8->species);
            v_e = Reef_Distance(v_c->pos, v_8->pos);
            if (v_e < g_0ec4) {
                g_0ec4 = v_e;
                g_0ec6 = v_4;
            }
            if (!(v_8->state & 256)) {
                if (v_24[0].f_148[v_8->species] != 0 && v_e < v_16 && rand() % 20 != 1) {
                    v_16 = v_e;
                    g_0eca = v_4;
                }
                if (v_e <= 100 && v_24[0].f_0a4[v_8->species] != 0 && v_8->other == a_6 && v_8->state & 20 && v_e < v_14) {
                    v_14 = v_e;
                    g_0ecc = v_4;
                }
                if (v_20->f_29e != 0 && v_e < v_10) {
                    v_10 = v_e;
                    if (v_8->state != 0x800)
                        g_0ed2 = v_4;
                }
                if (v_c->species == v_8->species && v_c->species != 39 && v_4 < g_0ed0 && v_e > 75)
                    g_0ed0 = v_4;
                if (v_24->f_29e != 0 && v_8->health < 0x1b58 && v_20->f_2a0 != 0 && v_e < v_1a && v_e < 25) {
                    g_0ec2 = v_4;
                    v_1a = v_e;
                }
            }
            if (v_c->species == 39 && v_8->species == 38 && v_e < v_18)
                g_0ed0 = v_4;
            if ((v_24[0].eats[v_8->species] == 1 || v_24[0].eats[v_8->species] == 11) && !(v_8->state & 256) && !(v_8->state & 0x1000000) && v_e < v_12) {
                v_12 = v_e;
                g_0ece = v_4;
            }
        }
        v_4 = v_8->next;
    }
}

/* 6:2f1c */
void far Reef_Populate(int a_6, int a_8)
{
    int v_4;
    unsigned v_6;
    Species far *v_a;
    int v_c;
    unsigned v_e;

    g_157a = 10;
    g_0eec = 0;
    v_a = Species_Get(a_6);
    if (g_0568 != 0)
        v_e = 1;
    else
        v_e = v_a->count;
    for (v_6 = 0; v_6 < v_e && g_0eec < 50; v_6++)
        Fish_Spawn(g_0eec, a_6);
    sub_6_3161(a_8);
    v_c = sub_6_348e(a_6, a_8);
    sub_6_33a4(a_6, a_8);
    if (v_c != 255 && g_0eec < 50)
        sub_6_33a4(v_c, a_8);
    if (g_0eec < 50)
        v_c = sub_6_348e(a_6, a_8);
    if (v_c != 255 && g_0eec < 50)
        sub_6_33a4(v_c, a_8);
    while (g_0eec < 50) {
        v_4 = sub_6_319b(a_8);
        sub_6_327a(v_4, a_8);
    }
    sub_6_3028();
}

/* 6:3028 */
void far sub_6_3028(void)
{
    unsigned v_4;
    unsigned v_6;
    Species far *v_a;

    for (v_4 = 0; v_4 < 82; v_4++) {
        v_a = Species_Get(v_4);
        if (v_4 == 30) {
            for (v_6 = 0; v_6 < 12; v_6++)
                sub_6_3cec(g_0eec, 30, g_04d8[v_6], v_6);
        } else if (v_4 == 78) {
            for (v_6 = 0; v_6 < 5; v_6++)
                sub_6_3cec(g_0eec, 78, g_0508[v_6], v_6);
        } else if (v_4 == 77) {
            for (v_6 = 0; v_6 < 6; v_6++)
                sub_6_3cec(g_0eec, 77, g_051c[v_6], v_6);
        } else if (v_4 == 80) {
            for (v_6 = 0; v_6 < 11; v_6++)
                sub_6_3cec(g_0eec, 80, g_0534[v_6], v_6);
        } else if (v_a->f_2aa == 2) {
            for (v_6 = 1; v_a->count >= v_6; v_6++)
                Fish_Spawn(g_0eec, v_4);
        }
    }
}

/* 6:3161 */
void far sub_6_3161(int a_6)
{
    unsigned v_4;

    for (v_4 = 1; v_4 <= 4; v_4++) {
        if (a_6 == 1)
            Fish_Spawn(g_0eec, 2);
        else
            Fish_Spawn(g_0eec, 22);
    }
}

/* 6:319b */
int far sub_6_319b(int a_6)
{
    int v_4;
    int v_6;
    Species far *v_a;

    v_4 = 0;
    while (v_4 == 0) {
        v_6 = rand() % 82;
        v_a = Species_Get(v_6);
        if (sub_6_3217(v_a->active, a_6) != 0 && sub_6_322d(v_6) == 0 && v_a->f_2aa != 2 && v_a->endurance != 0)
            v_4 = 1;
    }
    return v_6;
}

/* 6:3217 */
int far sub_6_3217(int a_6, int a_8)
{
    return a_6 & a_8;
}

/* 6:322d */
int far sub_6_322d(int a_6)
{
    unsigned v_4;

    for (v_4 = 0; v_4 < g_0eec; v_4++) {
        if (g_fish[v_4].species == a_6)
            return 1;
    }
    if (a_6 != 20)
        return 0;
    else
        return 1;
}

/* 6:327a */
void far sub_6_327a(int a_6, int a_8)
{
    unsigned v_4;
    Species far *v_8;
    Species far *v_c;
    unsigned v_e;
    unsigned v_10;

    v_8 = Species_Get(a_6);
    if (v_8->count > 1)
        v_10 = (unsigned)rand() % v_8->count;
    else
        v_10 = 1;
    for (v_4 = 0; v_4 < v_10 && g_0eec < 50; v_4++)
        Fish_Spawn(g_0eec, a_6);
    v_e = 0;
    for (v_4 = 0; v_4 < 82; v_4++) {
        if (v_8[0].eats[v_4] == 1 || v_8[0].eats[v_4] == 11)
            v_e++;
    }
    for (v_4 = 0; v_4 < 82 && g_0eec < 50; v_4++) {
        v_c = Species_Get(v_4);
        if ((v_8[0].eats[v_4] == 1 || v_8[0].eats[v_4] == 11) && v_e > 0 && rand() % 4 == 1 && sub_6_322d(v_4) == 0 && sub_6_3217(v_c->active, a_8) != 0 && v_c->f_2aa != 2)
            sub_6_327a(v_4, a_8);
    }
}

/* 6:33a4 */
void far sub_6_33a4(int a_6, int a_8)
{
    unsigned v_4;
    Species far *v_8;
    Species far *v_c;
    unsigned v_e;
    int v_10;

    v_8 = Species_Get(a_6);
    v_e = 0;
    v_10 = 0;
    for (v_4 = 0; v_4 < 82; v_4++) {
        if (v_8[0].eats[v_4] == 1 || v_8[0].eats[v_4] == 11)
            v_e++;
    }
    for (v_4 = 0; v_4 < 82 && g_0eec < 50; v_4++) {
        v_c = Species_Get(v_4);
        if ((v_8[0].eats[v_4] == 1 || v_8[0].eats[v_4] == 11) && v_e > 0 && (unsigned)rand() % (v_10 + 4) == 1 && sub_6_322d(v_4) == 0 && sub_6_3217(v_c->active, a_8) != 0 && v_c->f_2aa != 2) {
            sub_6_327a(v_4, a_8);
            v_10++;
        }
    }
}

/* 6:348e */
int far sub_6_348e(int a_6, int a_8)
{
    unsigned v_4;
    Species far *v_8;
    unsigned v_a;
    int v_c;
    int v_54[36];

    v_c = 255;
    v_a = 0;
    for (v_4 = 0; v_4 < 82; v_4++) {
        v_8 = Species_Get(v_4);
        if ((v_8[0].eats[a_6] == 1 || v_8[0].eats[a_6] == 11) && sub_6_3217(v_8->active, a_8) != 0 && v_4 != 20) {
            v_54[v_a] = v_4;
            v_a++;
        }
    }
    if (v_a > 0) {
        v_c = v_54[(unsigned)rand() % v_a];
        Fish_Spawn(g_0eec, v_c);
    }
    return v_c;
}

/* 6:3540 */
void far Reef_Restock(int a_6)
{
    int v_4;
    unsigned v_6;
    int v_8;
    Fish far *v_c;
    Species far *v_10;
    int v_12;
    int v_ea[108];

    v_12 = 0;
    for (v_6 = 0; v_6 < g_0ed4 && (v_8 = sub_6_3799()) != 255; v_6++) {
        v_ea[v_12] = sub_6_36e8(g_fish->species, a_6, v_8);
        v_12++;
    }
    for (v_6 = 0; v_6 < v_12 && sub_6_3799() != 255; v_6++)
        sub_6_3996(v_ea[v_6], a_6);
    while (sub_6_3799() != 255) {
        v_4 = sub_6_37e9(a_6);
        sub_6_3863(v_4, a_6);
    }
    for (v_6 = 50; v_6 < 119; v_6++) {
        v_c = Fish_Get(v_6);
        v_10 = Species_Get(v_c->species);
        if (v_c->screen != g_157a && v_c->state & 0x400) {
            if (v_c->species == 30)
                sub_6_3cec(v_6, 30, g_04d8[v_c->custom], v_c->custom);
            else {
                if (v_c->species == 78) {
                    sub_6_3cec(v_6, 78, g_0508[v_c->custom], v_c->custom);
                    continue;
                }
                if (v_c->species == 77) {
                    sub_6_3cec(v_6, 77, g_051c[v_c->custom], v_c->custom);
                    continue;
                }
                if (v_c->species == 80) {
                    sub_6_3cec(v_6, 80, g_0534[v_c->custom], v_c->custom);
                    continue;
                }
                if (v_10->f_2aa == 2)
                    Fish_Spawn(v_6, v_c->species);
            }
        }
    }
}

/* 6:36e8 */
int far sub_6_36e8(int a_6, int a_8, int a_a)
{
    unsigned v_4;
    Species far *v_8;
    unsigned v_a;
    int v_c;
    int v_54[36];

    v_c = 255;
    v_a = 0;
    for (v_4 = 0; v_4 < 82; v_4++) {
        v_8 = Species_Get(v_4);
        if ((v_8[0].eats[a_6] == 1 || v_8[0].eats[a_6] == 11) && sub_6_3217(v_8->active, a_8) != 0 && v_4 != 20) {
            v_54[v_a] = v_4;
            v_a++;
        }
    }
    if (v_a > 0) {
        v_c = v_54[(unsigned)rand() % v_a];
        Fish_Spawn(a_a, v_c);
    }
    return v_c;
}

/* 6:3799 */
int far sub_6_3799(void)
{
    unsigned v_4;
    int v_6;

    v_6 = 255;
    for (v_4 = 1; v_4 < 50 && v_6 == 255; v_4++) {
        if (g_fish[v_4].state & 0x400)
            v_6 = v_4;
    }
    return v_6;
}

/* 6:37e9 */
int far sub_6_37e9(int a_6)
{
    int v_4;
    int v_6;
    Species far *v_a;

    v_4 = 0;
    while (v_4 == 0) {
        v_6 = rand() % 82;
        v_a = Species_Get(v_6);
        if (sub_6_3217(v_a->active, a_6) != 0 && v_6 != 79 && v_a->f_2aa != 2 && v_a->endurance != 0 && v_6 != 20)
            v_4 = 1;
    }
    return v_6;
}

/* 6:3863 */
void far sub_6_3863(int a_6, int a_8)
{
    unsigned v_4;
    Species far *v_8;
    Species far *v_c;
    unsigned v_e;
    unsigned v_10;
    int v_12;

    v_8 = Species_Get(a_6);
    if (v_8->count > 1)
        v_10 = (unsigned)rand() % v_8->count;
    else
        v_10 = 1;
    for (v_4 = 0; v_4 < v_10 && (v_12 = sub_6_3799()) != 255; v_4++)
        Fish_Spawn(v_12, a_6);
    v_e = 0;
    for (v_4 = 0; v_4 < 82; v_4++) {
        if (v_8[0].eats[v_4] == 1 || v_8[0].eats[v_4] == 11)
            v_e++;
    }
    for (v_4 = 0; v_4 < 82 && (v_12 = sub_6_3799()) != 255; v_4++) {
        v_c = Species_Get(v_4);
        if ((v_8[0].eats[v_4] == 1 || v_8[0].eats[v_4] == 11) && v_e > 0 && rand() % 4 == 1 && v_4 != 79 && sub_6_3217(v_c->active, a_8) != 0 && v_c->f_2aa != 2 && v_4 != 20)
            sub_6_3863(v_4, a_8);
    }
}

/* 6:3996 */
void far sub_6_3996(int a_6, int a_8)
{
    unsigned v_4;
    Species far *v_8;
    Species far *v_c;
    unsigned v_e;

    v_8 = Species_Get(a_6);
    v_e = 0;
    for (v_4 = 0; v_4 < 82; v_4++) {
        if (v_8[0].eats[v_4] == 1 || v_8[0].eats[v_4] == 11)
            v_e++;
    }
    for (v_4 = 0; v_4 < 82 && sub_6_3799() != 255; v_4++) {
        v_c = Species_Get(v_4);
        if ((v_8[0].eats[v_4] == 1 || v_8[0].eats[v_4] == 11) && v_e > 0 && rand() % 4 == 1 && v_4 != 79 && sub_6_3217(v_c->active, a_8) != 0 && v_c->f_2aa != 2 && v_4 != 20)
            sub_6_3863(v_4, a_8);
    }
}

/* 6:3a76 */
void far Fish_Spawn(int a_6, int a_8)
{
    Species far *v_6;
    int v_8;
    Fish far *v_c;

    v_6 = Species_Get(a_8);
    v_c = Fish_Get(a_6);
    v_c->species = a_8;
    if (a_6 == 0)
        v_c->state = 0x1000000;
    else
        v_c->state = 0;
    v_c->timer = 5;
    v_c->other = 255;
    v_c->sprite = NULL;
    if (v_6->region == 20) {
        if (rand() % 2 == 1)
            v_8 = 4;
        else
            v_8 = 6;
    } else
        v_8 = v_6->region;
    v_c->pos.x = g_0438[v_8].left + rand() % (g_0438[v_8].right - g_0438[v_8].left);
    v_c->pos.y = g_0438[v_8].top + rand() % (g_0438[v_8].bottom - g_0438[v_8].top);
    v_c->screen = v_c->pos.x / 512 % 3 + v_c->pos.y / 320 * 3;
    if (v_c->screen == g_157a) {
        v_c->pos.x += 512;
        v_c->pos.x = v_c->pos.x % 0x5ff;
        v_c->screen = v_c->pos.x / 512 % 3 + v_c->pos.y / 320 * 3;
    }
    v_c->next = g_firstOnScreen[v_c->screen];
    v_c->prev = 255;
    if (g_firstOnScreen[v_c->screen] != 255)
        g_fish[g_firstOnScreen[v_c->screen]].prev = a_6;
    g_firstOnScreen[v_c->screen] = a_6;
    v_c->target.x = v_c->pos.x;
    v_c->target.y = v_c->pos.y;
    v_c->f_12 = v_6->f_298;
    v_c->f_14 = v_6->f_294;
    v_c->f_16 = v_6->speed;
    v_c->f_18 = v_6->special;
    v_c->last.x = v_c->pos.x;
    v_c->last.y = v_c->pos.y;
    if (a_6 == 0) {
        v_c->energy = 0x2710;
        v_c->health = 0x1f40;
    } else {
        v_c->energy = rand() % 0x7d0 + 0x1f40;
        v_c->health = rand() % 0x157c + 0x9c4;
    }
    g_0eec++;
}

/* 6:3cec */
void far sub_6_3cec(int a_6, int a_8, POINT a_a, int a_e)
{
    Species far *v_6;
    Fish far *v_a;

    v_6 = Species_Get(a_8);
    v_a = Fish_Get(a_6);
    v_a->species = a_8;
    v_a->state = 0;
    v_a->timer = 5;
    v_a->other = 255;
    v_a->sprite = NULL;
    v_a->pos.x = a_a.x;
    v_a->pos.y = a_a.y;
    v_a->screen = v_a->pos.x / 512 % 3 + v_a->pos.y / 320 * 3;
    v_a->next = g_firstOnScreen[v_a->screen];
    v_a->prev = 255;
    if (g_firstOnScreen[v_a->screen] != 255)
        g_fish[g_firstOnScreen[v_a->screen]].prev = a_6;
    g_firstOnScreen[v_a->screen] = a_6;
    v_a->target.x = v_a->pos.x;
    v_a->target.y = v_a->pos.y;
    v_a->last.x = v_a->pos.x;
    v_a->last.y = v_a->pos.y;
    v_a->custom = a_e;
    v_a->energy = rand() % 0x7d0 + 0x1f40;
    v_a->health = rand() % 0x1f40;
    g_0eec++;
}
