#include "odell.h"

i16 g_06b2 = 100;
RECT g_06b4 = { 0, 0, 512, 342 };
i32 g_06bc = 0;
char g_45c4[4];
char g_45d4[14];

/* 10:0000 */
void sub_10_0000(i16 a_6, i16 a_8)
{
    LOGFONT v_34;

    v_34.lfHeight = 20;
    v_34.lfWidth = 0;
    v_34.lfEscapement = 0;
    v_34.lfOrientation = 0;
    v_34.lfWeight = 700;
    v_34.lfItalic = 0;
    v_34.lfUnderline = 0;
    v_34.lfStrikeOut = 0;
    v_34.lfCharSet = 0;
    v_34.lfOutPrecision = 4;
    v_34.lfClipPrecision = 0;
    v_34.lfQuality = 2;
    v_34.lfPitchAndFamily = 32;
    strncpy(v_34.lfFaceName, "Arial", 31);
    g_45cc = CreateFontIndirect(&v_34);
    sub_9_0ce6();
    g_45d2 = LoadLibrary("ATTRES.DLL");
    g_0cac = 0;
    if (a_6 == 1) {
        g_4546 = a_8;
        g_4544 = 1;
    } else {
        Screen_LoadBackdrop();
        if (g_0ca6 != NULL)
            sub_2_0e19(g_0cf0, g_0ca6, 0, 0, 0, 0, 0, 0, 0, -1, 0);
        InvalidateRect(g_hwnd, &g_06b4, 0);
        g_4546 = 0;
        g_4544 = 0;
    }
    sub_10_04a9(g_4546 * 100);
    sub_10_07e6();
    g_430a = 0;
    g_4308 = 0;
}

/* 10:0101 */
void sub_10_0101(void)
{
    if (g_430a != 0)
        Res_Free(g_430c);
    sub_10_06f0();
    if (g_45d2 > 32)
        FreeLibrary(g_45d2);
    DeleteObject(g_45cc);
}

/* 10:0141 */
void sub_10_0141(i16 a_6)
{
    if (a_6 != g_4546) {
        sub_10_06f0();
        g_4546 = a_6;
        sub_10_04a9(g_4546 * 100);
        sub_10_07e6();
        if (g_430a != 0) {
            Res_Free(g_430c);
            g_430a = 0;
            g_4308 = 0;
        }
    }
    g_0cac = 0;
    g_4544 = 1;
    Title_Tick();
}

/* 10:01a3 */
void Title_Tick(void)
{
    RECT v_a = { 0, 0, 1, 1 };
    i16 v_c;

    if (g_4544 != 0) {
        if (g_4544 > 1 && g_0cac == 1)
            g_0cac = 0;
        if (g_0cac == 0) {
            g_0cac = 1;
            Screen_LoadBackdrop();
            if (g_0ca6 != NULL)
                sub_2_0e19(g_0cf0, g_0ca6, 0, 0, 0, 0, 0, 0, 0, -1, 0);
            InvalidateRect(g_hwnd, &g_06b4, 0);
            g_06bc = GetTickCount();
            g_4544 = 0;
        } else {
            g_0cac = 0;
            g_4544 = 0;
            Screen_LoadBackdrop();
            if (g_0ca6 != NULL)
                sub_2_0e19(g_0cf0, g_0ca6, 0, 0, 0, 0, 0, 0, 0, -1, 0);
            InvalidateRect(g_hwnd, &g_06b4, 0);
        }
    }
    if (g_0cac == 0) {
        if (GetTickCount() < g_06bc)
            return;
        g_06bc = GetTickCount() + (i32)g_06b2;
        Title_ScrollRulers();
        g_4312++;
        if (g_4312 > g_4310) {
            sub_10_06f0();
            g_4546++;
            g_4546 = g_4546 % 3;
            sub_10_04a9(g_4546 * 100);
            sub_10_07e6();
            g_4544 = 1;
        }
    } else if (GetTickCount() >= g_06bc) {
        if (g_4308 != 0 && GetTickCount() > g_42f6) {
            Res_Free(g_430c);
            g_4544 = 1;
            g_430a = 0;
            g_06bc = GetTickCount() + (i32)g_06b2;
            g_4308 = 0;
        }
        g_06bc = GetTickCount() + (i32)g_06b2;
        if (g_430a == 0) {
            g_430c = Res_Lock(g_0d02, MAKEINTRESOURCE(0xbbb), "IMAGE");
            g_42fa = 0;
            g_42fc.x = 60;
            g_42fc.y = 330;
            GetClientRect(g_hwnd, &g_4300);
            g_430a = 1;
        } else {
            g_42fa++;
            g_42fa = g_42fa % 6;
            if (g_42fc.y > 5)
                g_42fc.y -= 3;
            else if (g_4308 == 0) {
                g_4308 = 1;
                g_42f6 = GetTickCount() + 0xfa0;
            }
            v_c = GetDC(g_hwnd);
            sub_9_0d00(g_0cf0, g_0ca6);
            sub_9_0eb2(v_a);
            sub_9_0eb2(g_4300);
            sub_10_0b91(g_430c, g_42fa, g_42fc.x, g_42fc.y, &g_4300, 0);
            sub_9_0eb2(g_4300);
            sub_10_0e5a(g_4546);
            sub_9_0eec();
            sub_9_0fb0(v_c, g_0cf0);
            ReleaseDC(g_hwnd, v_c);
        }
    }
}

/* 10:04a9 */
void sub_10_04a9(i16 a_6)
{
    void *v_6;
    void *v_a;
    i16 v_c;
    i16 v_e;
    i16 v_10;
    i16 v_12;
    i16 v_14;
    i16 v_16;
    i16 v_18;

    g_45d0 = GlobalAlloc(66, 0x640);
    g_4548 = GlobalLock(g_45d0);
    g_45ce = GlobalAlloc(66, 420);
    g_45c8 = GlobalLock(g_45ce);
    for (v_e = 1; v_e < 30; v_e++) {
        v_18 = FindResource(g_45d2, MAKEINTRESOURCE(a_6 + v_e + 0xfa1), MAKEINTRESOURCE(10));
        if (v_18 != 0)
            v_14 = LoadResource(g_45d2, v_18);
        if (v_14 != 0 && v_18 != 0) {
            SetRectEmpty(&g_45c8[v_e].rect);
            g_45c8[v_e].res = v_14;
            g_45c8[v_e].loaded = 1;
            v_a = LockResource(v_14);
            g_4310 = *(i16 *)v_a - 1;
            GlobalUnlock(v_14);
        } else
            g_45c8[v_e].loaded = 0;
    }
    if (g_0cac == 0) {
        for (v_c = 0; v_c < 5; v_c++)
            g_4314[v_c] = Res_Lock(g_0d02, MAKEINTRESOURCE(v_c + 0xc80), "IMAGE");
    }
    for (v_c = 0; v_c < 89; v_c++)
        g_4328[v_c].f_4 = 0;
    v_16 = LoadResource(g_45d2, FindResource(g_45d2, MAKEINTRESOURCE(a_6 + 0xbb8), MAKEINTRESOURCE(10)));
    v_6 = LockResource(v_16);
    for (v_c = 0; v_c < *(i16 *)v_6; v_c++) {
        v_12 = *(i16 *)((char *)v_6 + 2 + v_c * 8);
        g_4548[v_12] = *(Cell *)((char *)v_6 + 2 + v_c * 8);
        v_10 = *(i16 *)((char *)v_6 + 4 + v_c * 8);
        if (g_4328[v_10].f_4 == 0) {
            g_4328[v_10].f_4 = 1;
            g_4328[v_10].image = Res_Lock(g_0d02, MAKEINTRESOURCE(v_10 + 0x7d0), "IMAGE");
        }
    }
    GlobalUnlock(v_16);
    FreeResource(v_16);
}

/* 10:06f0 */
void sub_10_06f0(void)
{
    i16 v_4;

    GlobalUnlock(g_45d0);
    GlobalFree(g_45d0);
    for (v_4 = 1; v_4 < 30; v_4++) {
        if (g_45c8[v_4].res != 0) {
            GlobalUnlock(g_45c8[v_4].res);
            FreeResource(g_45c8[v_4].res);
        }
    }
    if (g_0cac == 0) {
        for (v_4 = 0; v_4 < 5; v_4++)
            Res_Free(g_4314[v_4]);
    }
    for (v_4 = 0; v_4 < 89; v_4++) {
        if (g_4328[v_4].f_4 != 0) {
            g_4328[v_4].f_4 = 0;
            if (g_4328[v_4].image != NULL)
                Res_Free(g_4328[v_4].image);
        }
    }
    GlobalUnlock(g_45ce);
    GlobalFree(g_45ce);
}

/* 10:07e6 */
void sub_10_07e6(void)
{
    g_4312 = 0;
}

/* 10:07fa */
void Title_ScrollRulers(void)
{
    i16 v_4;
    i16 *v_8;
    Cell v_10;
    Six v_16;
    i16 v_18;
    Dib *v_1c;
    i16 v_26[5] = { 150, 407, 0, 182, 251 };
    i16 v_30[5] = { 63, 266, 280, 275, 296 };

    v_18 = GetDC(g_hwnd);
    v_1c = g_0cf0;
    sub_9_0d00(g_0cf0, g_0ca6);
    if (g_4312 > 131 && g_4312 < 137 && g_45c8[17].loaded != 0) {
        v_8 = LockResource(g_45c8[17].res);
        g_454c[17] = (Step *)(v_8 + 1);
        v_10 = g_4548[g_454c[17][g_4312].cell];
        v_16 = g_4328[v_10.image];
        if (v_16.f_4 != 0) {
            sub_9_0eb2(g_45c8[17].rect);
            sub_10_0b91(v_16.image, v_10.frame, g_454c[17][g_4312].x - 78, g_454c[17][g_4312].y - 77, &g_45c8[17].rect, v_10.flip);
            sub_9_0eb2(g_45c8[17].rect);
        }
    }
    sub_2_0e19(v_1c, g_4314[0], 0, 0, 0, 0, 0, v_26[0], v_30[0], 0, 0);
    for (v_4 = 1; v_4 < 30; v_4++) {
        if ((v_4 != 17 || g_4312 <= 131 || g_4312 >= 137) && g_45c8[v_4].loaded != 0) {
            v_8 = LockResource(g_45c8[v_4].res);
            g_454c[v_4] = (Step *)(v_8 + 1);
            v_10 = g_4548[g_454c[v_4][g_4312].cell];
            v_16 = g_4328[v_10.image];
            if (v_16.f_4 != 0) {
                sub_9_0eb2(g_45c8[v_4].rect);
                sub_10_0b91(v_16.image, v_10.frame, g_454c[v_4][g_4312].x - 78, g_454c[v_4][g_4312].y - 77, &g_45c8[v_4].rect, v_10.flip);
                sub_9_0eb2(g_45c8[v_4].rect);
            } else {
                sub_9_0eb2(g_45c8[v_4].rect);
                SetRectEmpty(&g_45c8[v_4].rect);
            }
        }
    }
    for (v_4 = 1; v_4 < 5; v_4++)
        sub_2_0e19(v_1c, g_4314[v_4], 0, 0, 0, 0, 0, v_26[v_4], v_30[v_4], 0, 0);
    sub_9_0eec();
    sub_9_0fb0(v_18, g_0cf0);
    ReleaseDC(g_hwnd, v_18);
}

/* 10:0b91 */
void sub_10_0b91(Image *a_6, i16 a_a, i16 a_c, i16 a_e, RECT *a_10, i16 a_14)
{
    ImgFrame *v_6;
    char *v_a;
    u8 *v_e;
    u16 v_10;
    Dib *v_14;
    i16 v_16;
    i16 v_18;
    i16 v_1a;
    i16 v_1c;

    v_16 = 0;
    v_18 = 0;
    v_14 = g_0cf0;
    v_6 = &a_6->frame[a_a];
    v_a = (char *)a_6 + v_6->bits;
    v_1a = v_6->w;
    v_1c = v_6->h;
    if (a_14 != 0)
        a_c = a_c + (v_6->width - (v_6->w + v_6->x));
    else
        a_c += v_6->x;
    a_e += v_6->y;
    if (g_0cac == 0) {
        a_c = a_c - ((u16)v_6->width >> 1);
        a_e = a_e - ((u16)v_6->f_00 >> 1);
    }
    if (a_e < 0) {
        v_1c += a_e;
        if (v_1c < 0)
            v_1c = 0;
        v_18 -= a_e;
        a_e = 0;
    }
    if ((i32)a_e > v_14->bmi.biHeight)
        a_e = LOWORD(v_14->bmi.biHeight) - 1;
    if ((i32)(a_e + v_1c) > v_14->bmi.biHeight)
        v_1c = LOWORD(v_14->bmi.biHeight) - a_e;
    if (a_c < 0) {
        v_1a += a_c;
        if (v_1a < 0)
            v_1a = 0;
        if (a_14 == 0)
            v_16 -= a_c;
        a_c = 0;
    }
    if ((i32)a_c > v_14->bmi.biWidth)
        a_c = LOWORD(v_14->bmi.biWidth) - 1;
    if ((i32)(a_c + v_1a) > v_14->bmi.biWidth) {
        if (a_14 != 0)
            v_16 = v_16 + (v_1a - (LOWORD(v_14->bmi.biWidth) - a_c));
        v_1a = LOWORD(v_14->bmi.biWidth) - a_c;
    }
    v_10 = LOWORD(v_14->bmi.biHeight) - a_e - v_1c;
    v_e = v_14->bits;
    if (v_1a > 0 && v_1c > 0) {
        if (a_14 != 0)
            sub_5_110b(v_a, v_16, v_18, v_e, a_c, (i32)v_10, v_6->f_04, v_14->bmi.biWidth, v_1a, v_1c, 0);
        else
            sub_5_105c(v_a, v_16, v_18, v_e, a_c, (i32)v_10, v_6->f_04, v_14->bmi.biWidth, v_1a, v_1c, 0);
    } else {
        a_10->left = 0;
        a_10->top = 0;
        a_10->right = 1;
        a_10->bottom = 1;
    }
    a_10->left = a_c;
    a_10->top = a_e;
    a_10->right = v_1a > 0 ? a_c + v_1a : 1;
    a_10->bottom = v_1c > 0 ? a_e + v_1c : 1;
}

/* 10:0e5a */
void sub_10_0e5a(i16 a_6)
{
    i16 v_4;
    RECT v_c;
    i16 v_e;

    GetClientRect(g_hwnd, &v_c);
    v_c.left += 30;
    v_c.right -= 30;
    v_c.top += 70;
    v_4 = sub_2_14b8(g_0cf0);
    if (v_4 != 0) {
        v_e = SelectObject(v_4, g_45cc);
        sub_3_09c7(v_4, a_6, &v_c);
        SelectObject(v_4, v_e);
        DeleteDC(v_4);
    }
}
