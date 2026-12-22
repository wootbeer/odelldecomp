#include "ODELL.H"

int g_067c = 0;
int g_067e = 0;
POINT g_0680 = { 0, 0 };
RECT g_3fc2[49];
RECT g_414a[1];
RECT g_4152[50];
unsigned g_42e2;
unsigned g_42e4;
long g_42e6;
char g_42ea[4];
long g_42ee;
long g_42f2;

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

/* 9:1032 */
void far Status_Draw(int a_6, int a_8)
{
    int v_4;
    int v_6;
    int v_8;
    RECT v_10;
    RECT v_18;
    int v_1a;
    int v_1c;
    int v_1e;
    POINT v_22;
    int v_24;
    int v_26;
    int v_28;
    int v_2a;
    int v_2c;
    long v_30;
    long v_34;
    long v_38;
    int v_3a;
    unsigned v_3c;
    int v_3e;
    int v_40;
    char v_86[70];
    char v_cc[70];
    char v_112[70];
    char v_158[70];

    v_3e = 0x53f;
    v_40 = 0x515;
    v_34 = SetTextColor(a_6, 0);
    v_38 = SetBkColor(a_6, 0x100000b);
    v_26 = CreateSolidBrush(0x100000b);
    v_1a = (int)((g_fish->energy + 333) / 333);
    v_1c = (g_fish->health + 266) / 266;
    v_22.y = (unsigned)g_fish->screen / 3;
    v_22.x = (unsigned)g_fish->screen % 3;
    if (v_1a < 0)
        v_1a = 0;
    if (v_1a > 30)
        v_1a = 30;
    if (v_1c < 0)
        v_1c = 0;
    if (v_1c > 30)
        v_1c = 30;
    if (!(g_fish->state & 256))
        g_0cbe += (long)(v_1a + v_1c >> 4);
    if (g_0560 > 100) {
        g_0560 -= 100;
        v_3a = g_0560 - 1;
        switch (g_0560) {
        case 1:
            v_40 = 0x52a;
            v_3e = 0x55c;
            v_3a = rand() % 5;
            Sound_Play(311);
            g_0cbe += 0x3e8;
            break;
        case 2:
        case 3:
            Sound_Play(301);
            break;
        case 4:
            Sound_Play(304);
            g_0cbe -= 250;
            break;
        case 5:
            Sound_Play(304);
            g_0cbe -= 500;
            g_fish->health -= 200;
            break;
        case 6:
            Sound_Play(304);
            g_0cbe -= 0x3e8;
            g_fish->health -= 400;
            break;
        case 7:
            Sound_Play(304);
            g_0cbe -= 0x7d0;
            g_fish->health -= 600;
            break;
        case 8:
            Sound_Play(304);
            g_0cbe -= 300;
            break;
        case 9:
        case 10:
            Sound_Play(301);
            break;
        case 11:
            v_40 = 0x52a;
            Sound_Play(311);
            g_0cbe += 500;
            g_fish->energy += 300;
            break;
        case 15:
            Sound_Play(304);
            g_0cbe -= 500;
            g_fish->energy += 300;
            break;
        case 16:
            Sound_Play(304);
            g_0cbe -= 0x3e8;
            break;
        case 17:
            Sound_Play(304);
            g_0cbe -= 0x7d0;
            g_fish->health -= 200;
            break;
        case 25:
            Sound_Play(304);
            g_0cbe -= 250;
            g_fish->health -= 200;
            break;
        case 26:
            Sound_Play(304);
            g_0cbe -= 500;
            g_fish->health -= 200;
            break;
        case 27:
            Sound_Play(304);
            g_0cbe -= 0x3e8;
            g_fish->health -= 200;
            break;
        }
        if (g_0cf4 != 0) {
            LoadString(g_0d06, v_40 + rand() % 20 + 1, v_112, 255);
            LoadString(g_0d06, v_3e + v_3a, v_cc, 255);
            LoadString(g_0d06, g_0562 + 0x44d, v_86, 255);
            sub_9_19c3(v_158, v_cc, v_112, v_86);
            MessageBox(g_hwnd, v_158, "", 0);
        }
        g_0560 = 0;
        if (g_0cbe < 0)
            g_0cbe = 0;
    }
    if (g_0cbe > g_0cc2)
        g_0cbe = g_0cc2;
    SetRect(&v_18, 0, 320, 512, 342);
    v_28 = SelectObject(a_6, GetStockObject(7));
    if (a_8 != 0) {
        FillRect(a_6, &v_18, v_26);
        MoveTo(a_6, v_18.left, v_18.top);
        LineTo(a_6, v_18.right, v_18.top);
        if (g_0cb2 == 1) {
            v_3c = 107;
            v_2c = LoadIcon(g_0d06, MAKEINTRESOURCE(v_3c));
            DrawIcon(a_6, 125, 315, v_2c);
        } else {
            v_3c = 109;
            v_2c = LoadIcon(g_0d06, MAKEINTRESOURCE(v_3c));
            DrawIcon(a_6, 125, 315, v_2c);
        }
        DestroyIcon(v_2c);
        g_42e6 = -1;
        if (g_0cb0 == 0) {
            lstrcpy(v_cc, "Practice Game");
            v_6 = 510 - (int)GetTextExtent(a_6, v_cc, lstrlen(v_cc));
            TextOut(a_6, v_6, 324, v_cc, lstrlen(v_cc));
        }
    }
    if (g_0cb0 != 0 && g_0cbe != g_42e6) {
        if (g_0cbe < g_42e6) {
            v_10.top = 321;
            v_10.bottom = 342;
            v_10.left = 400;
            v_10.right = 512;
            FillRect(a_6, &v_10, v_26);
        }
        g_42e6 = g_0cbe;
        sub_9_1a90(g_42e6, v_86);
        v_1e = strlen(v_86);
        if ((v_1e == 1 && v_86[0] == '3') || (v_86[v_1e - 2] == '0' && v_86[v_1e - 1] == '3'))
            v_86[v_1e - 1] = '0';
        lstrcpy(v_cc, "Score: ");
        v_4 = 510 - (int)GetTextExtent(a_6, v_86, lstrlen(v_86));
        v_6 = v_4 - (int)GetTextExtent(a_6, v_cc, lstrlen(v_cc));
        v_10.top = 323;
        v_10.bottom = 340;
        v_10.right = 510;
        v_10.left = v_6;
        TextOut(a_6, v_4, 324, v_86, lstrlen(v_86));
        TextOut(a_6, v_6, 324, v_cc, lstrlen(v_cc));
    }
    v_2a = SelectObject(a_6, g_0cfa);
    if (v_1a != g_067c || a_8 != 0) {
        if (a_8 != 0) {
            lstrcpy(v_86, "  Energy: ");
            v_4 = 200 - (int)GetTextExtent(a_6, v_86, lstrlen(v_86));
            TextOut(a_6, v_4, 321, v_86, lstrlen(v_86));
        }
        g_067c = v_1a;
        v_10.top = 323;
        v_10.bottom = 330;
        if (v_1a <= 5)
            v_30 = 0x10000e2;
        else if (v_1a <= 10)
            v_30 = 0x10000cc;
        else
            v_30 = 0x100009c;
        v_24 = CreateSolidBrush(v_30);
        for (v_4 = 0; v_4 < v_1a; v_4++) {
            v_10.left = v_4 * 6 + 200;
            v_10.right = v_10.left + 4;
            FillRect(a_6, &v_10, v_24);
        }
        DeleteObject(v_24);
        v_24 = CreateSolidBrush(0x100000e);
        for (v_4 = v_1a; v_4 < 30; v_4++) {
            v_10.left = v_4 * 6 + 200;
            v_10.right = v_10.left + 4;
            FillRect(a_6, &v_10, v_24);
        }
        DeleteObject(v_24);
    }
    if (v_1c != g_067e || a_8 != 0) {
        if (a_8 != 0) {
            lstrcpy(v_86, "  Health: ");
            v_4 = 200 - (int)GetTextExtent(a_6, v_86, lstrlen(v_86));
            TextOut(a_6, v_4, 332, v_86, lstrlen(v_86));
        }
        g_067e = v_1c;
        v_10.top = 333;
        v_10.bottom = 340;
        if (v_1c <= 5)
            v_30 = 0x10000e2;
        else if (v_1c <= 10)
            v_30 = 0x10000cc;
        else
            v_30 = 0x100009c;
        v_24 = CreateSolidBrush(v_30);
        for (v_4 = 0; v_4 < v_1c; v_4++) {
            v_10.left = v_4 * 6 + 200;
            v_10.right = v_10.left + 4;
            FillRect(a_6, &v_10, v_24);
        }
        DeleteObject(v_24);
        v_24 = CreateSolidBrush(0x100000e);
        for (v_4 = v_1c; v_4 < 30; v_4++) {
            v_10.left = v_4 * 6 + 200;
            v_10.right = v_10.left + 4;
            FillRect(a_6, &v_10, v_24);
        }
        DeleteObject(v_24);
    }
    v_10 = v_18;
    v_8 = (v_18.bottom - v_18.top - 4) / 3;
    v_10.left += 90;
    v_10.right = v_10.left + v_8 * 3;
    v_10.top += 2;
    v_10.bottom -= 2;
    if (a_8 != 0) {
        for (v_4 = 0; v_4 < 4; v_4++) {
            MoveTo(a_6, v_10.left, v_10.top + v_8 * v_4);
            LineTo(a_6, v_10.right, v_10.top + v_8 * v_4);
            MoveTo(a_6, v_10.left + v_8 * v_4, v_10.top);
            LineTo(a_6, v_10.left + v_8 * v_4, v_10.bottom);
        }
    }
    if (v_22.x != g_0680.x || v_22.y != g_0680.y || a_8 != 0) {
        v_18.left = v_10.left + g_0680.x * v_8 + 1;
        v_18.right = v_18.left + v_8 - 1;
        v_18.top = v_10.top + g_0680.y * v_8 + 1;
        v_18.bottom = v_18.top + v_8 - 1;
        FillRect(a_6, &v_18, v_26);
        v_18.left = v_10.left + v_22.x * v_8;
        v_18.right = v_18.left + v_8;
        v_18.top = v_10.top + v_22.y * v_8;
        v_18.bottom = v_18.top + v_8;
        v_24 = CreateSolidBrush(0);
        FillRect(a_6, &v_18, v_24);
        DeleteObject(v_24);
        g_0680 = v_22;
    }
    SetTextColor(a_6, v_34);
    SetBkColor(a_6, v_38);
    DeleteObject(v_26);
    SelectObject(a_6, v_2a);
    SelectObject(a_6, v_28);
}

/* 9:19c3 */
void far sub_9_19c3(char far *a_6, char far *a_a, char far *a_e, char far *a_12)
{
    int v_4;
    int v_6;
    int v_8;

    v_8 = 0;
    for (v_4 = 0; lstrlen(a_a) > v_4; v_4++) {
        if (a_a[v_4] == 94) {
            v_4++;
            if (a_a[v_4] == 49) {
                for (v_6 = 0; lstrlen(a_12) > v_6; v_6++) {
                    a_6[v_8] = a_12[v_6];
                    v_8++;
                }
            } else {
                for (v_6 = 0; lstrlen(a_e) > v_6; v_6++) {
                    a_6[v_8] = a_e[v_6];
                    v_8++;
                }
            }
        } else {
            a_6[v_8] = a_a[v_4];
            v_8++;
        }
    }
    a_6[v_8] = 0;
}

/* 9:1a90 */
void far sub_9_1a90(long a_6, char far *a_a)
{
    unsigned v_4;
    int v_6;
    int v_8;
    int v_a;
    char v_10a[256];

    v_8 = 0;
    v_a = 0;
    ltoa(a_6, v_10a, 10);
    v_4 = lstrlen(v_10a);
    if (v_4 > 3) {
        v_6 = v_4;
        while (v_10a[v_8] != 0) {
            a_a[v_a] = v_10a[v_8];
            v_8++;
            v_a++;
            if (v_4 != v_8 && (v_4 - v_8) % 3 == 0) {
                a_a[v_a] = ',';
                v_a++;
                v_6++;
            }
        }
        a_a[v_6] = 0;
    } else
        lstrcpy(a_a, v_10a);
}
