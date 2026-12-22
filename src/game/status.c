#include "odell.h"

i16 g_067c = 0;
i16 g_067e = 0;
POINT g_0680 = { 0, 0 };
char g_42ea[4];

/* 9:1032 */
void Status_Draw(i16 a_6, i16 a_8)
{
    i16 v_4;
    i16 v_6;
    i16 v_8;
    RECT v_10;
    RECT v_18;
    i16 v_1a;
    i16 v_1c;
    i16 v_1e;
    POINT v_22;
    i16 v_24;
    i16 v_26;
    i16 v_28;
    i16 v_2a;
    i16 v_2c;
    i32 v_30;
    i32 v_34;
    i32 v_38;
    i16 v_3a;
    u16 v_3c;
    i16 v_3e;
    i16 v_40;
    /* the sizes the strings can have; the original had 70 bytes for each and ran over */
    char v_86[256];
    char v_cc[256];
    char v_112[256];
    char v_158[1024];

    v_3e = 0x53f;
    v_40 = 0x515;
    v_34 = SetTextColor(a_6, 0);
    v_38 = SetBkColor(a_6, 0x100000b);
    v_26 = CreateSolidBrush(0x100000b);
    v_1a = (i16)((g_fish->energy + 333) / 333);
    v_1c = (g_fish->health + 266) / 266;
    v_22.y = (u16)g_fish->screen / 3;
    v_22.x = (u16)g_fish->screen % 3;
    if (v_1a < 0)
        v_1a = 0;
    if (v_1a > 30)
        v_1a = 30;
    if (v_1c < 0)
        v_1c = 0;
    if (v_1c > 30)
        v_1c = 30;
    if (!(g_fish->state & 256))
        g_0cbe += (i32)(v_1a + v_1c >> 4);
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
            v_6 = 510 - (i16)GetTextExtent(a_6, v_cc, lstrlen(v_cc));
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
        if ((v_1e == 1 && v_86[0] == '3') || (v_1e >= 2 && v_86[v_1e - 2] == '0' && v_86[v_1e - 1] == '3'))
            v_86[v_1e - 1] = '0';
        lstrcpy(v_cc, "Score: ");
        v_4 = 510 - (i16)GetTextExtent(a_6, v_86, lstrlen(v_86));
        v_6 = v_4 - (i16)GetTextExtent(a_6, v_cc, lstrlen(v_cc));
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
            v_4 = 200 - (i16)GetTextExtent(a_6, v_86, lstrlen(v_86));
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
            v_4 = 200 - (i16)GetTextExtent(a_6, v_86, lstrlen(v_86));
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
void sub_9_19c3(char *a_6, char *a_a, char *a_e, char *a_12)
{
    i16 v_4;
    i16 v_6;
    i16 v_8;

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
void sub_9_1a90(i32 a_6, char *a_a)
{
    u16 v_4;
    i16 v_6;
    i16 v_8;
    i16 v_a;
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
