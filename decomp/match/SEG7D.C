#include "ODELL.H"

int g_14fe;
unsigned g_1500;
LOGFONT g_1502;
unsigned g_1534;
unsigned g_1536;
unsigned g_1538;
int g_153a;
int g_153c;
POINT g_153e;
int g_1542;
unsigned far *g_1544;
RECT g_1548;
Dib far *g_1550;
unsigned g_1554;
Image far *g_1556;
Image far *g_155a;

/* 7:11ac */
int far sub_7_11ac(int a_6)
{
    g_1500 = CreateSolidBrush(0xffffff);
    g_1554 = LoadLibrary("INFORES.DLL");
    g_1536 = LoadResource(g_0d02, FindResource(g_0d02, MAKEINTRESOURCE(0xbb9), MAKEINTRESOURCE(10)));
    g_1544 = LockResource(g_1536);
    g_1550 = Dib_Create(310, 275);
    g_155a = Res_Lock(g_0d02, MAKEINTRESOURCE(0xbb8), "IMAGE");
    g_1556 = Res_Lock(g_0d02, MAKEINTRESOURCE(0xbbc), "IMAGE");
    sub_7_15c5();
    Music_Select(0);
    Music_Start();
    g_1542 = -1;
    SetTimer(a_6, 900, 100, 0);
    g_1534 = (int)SendMessage(a_6, 49, 0, 0);
    if (g_1534 != 0 && GetObject(g_1534, 50, (LPSTR)&g_1502) != 0) {
        g_1502.lfItalic = 1;
        g_1534 = CreateFontIndirect(&g_1502);
        if (g_1534 != 0)
            SendDlgItemMessage(a_6, 0x41d, 48, g_1534, 0);
    }
    return g_1554;
}

/* 7:12d2 */
int far sub_7_12d2(int a_6, long a_8)
{
    switch (HIWORD(a_8)) {
    case 4:
        return g_1500;
    case 6:
        SetTextColor(a_6, 0);
        SetBkColor(a_6, 0xffffff);
        return g_1500;
    }
    return 0;
}

/* 7:1318 */
int far sub_7_1318(int a_6, int a_8)
{
    if (a_8 == 900) {
        if (g_0cac != 5 && g_1542 >= 0)
            sub_7_1797(a_6);
        return 0;
    } else
        return 1;
}

/* 7:134f */
int far sub_7_134f(int a_6)
{
    return g_1544[a_6];
}

/* 7:136d */
void far sub_7_136d(int a_6)
{
    int v_4;
    PAINTSTRUCT v_24;

    v_4 = BeginPaint(a_6, &v_24);
    if (g_1550 != NULL)
        Dib_Show(v_4, g_1550, 0, 0, g_1548.left, g_1548.top, g_1548.right - g_1548.left, g_1548.bottom - g_1548.top);
    EndPaint(a_6, &v_24);
}

/* 7:13ce */
void far sub_7_13ce(int a_6)
{
    int v_4;

    v_4 = GetDC(a_6);
    if (g_1550 != NULL)
        Dib_Show(v_4, g_1550, 0, 0, g_1548.left, g_1548.top, g_1548.right - g_1548.left, g_1548.bottom - g_1548.top);
    ReleaseDC(a_6, v_4);
}

/* 7:1426 */
void far sub_7_1426(int a_6)
{
    DeleteObject(g_1500);
    KillTimer(a_6, 900);
    GlobalUnlock(g_1536);
    FreeResource(g_1536);
    if (g_1542 >= 0)
        sub_7_1bc1(g_1542);
    if (g_155a != NULL)
        Res_Free(g_155a);
    if (g_1556 != NULL)
        Res_Free(g_1556);
    if (g_1554 > 32)
        FreeLibrary(g_1554);
    Dib_Free(g_1550);
    DeleteObject(g_1534);
}

/* 7:14bb */
void far sub_7_14bb(int a_6, int a_8)
{
    int v_4;
    void far *v_8;
    char v_2c[36];

    LoadString(g_1554, a_8 + 168, &v_2c, 35);
    SetWindowText(GetDlgItem(a_6, 0x41d), &v_2c);
    LoadString(g_1554, a_8 + (g_0ca4 != 0 ? 376 : 272), &v_2c, 35);
    SetWindowText(GetDlgItem(a_6, 0x41f), &v_2c);
    LoadString(g_1554, a_8 + 480, &v_2c, 35);
    SetWindowText(GetDlgItem(a_6, 0x41e), &v_2c);
    v_4 = LoadResource(g_1554, FindResource(g_1554, (LPCSTR)(a_8 + 500), MAKEINTRESOURCE(10)));
    v_8 = LockResource(v_4);
    SetWindowText(GetDlgItem(a_6, 0x41b), v_8);
    GlobalUnlock(v_4);
    FreeResource(v_4);
    sub_7_165e(a_6, a_8);
}

/* 7:15c5 */
void far sub_7_15c5(void)
{
    long v_6;
    unsigned v_8;
    unsigned v_a;

    v_8 = (int)GetDialogBaseUnits();
    v_a = HIWORD(GetDialogBaseUnits());
    v_6 = (long)v_a * 73;
    g_1548.top = (int)(v_6 / 8);
    v_6 = (long)v_a * 76;
    g_1548.bottom = g_1548.top + (int)(v_6 / 8);
    v_6 = (long)v_8 << 1;
    g_1548.left = (int)(v_6 / 4);
    v_6 = (long)v_8 * 115;
    g_1548.right = g_1548.left + (int)(v_6 / 4);
}

/* 7:165e */
void far sub_7_165e(int a_6, int a_8)
{
    if (g_1542 >= 0)
        sub_7_1bc1(g_1542);
    g_1542 = g_1544[a_8];
    g_14fe = 5;
    if (g_1542 & -0x8000) {
        sub_7_1aa7();
        sub_7_13ce(a_6);
        g_1542 = -1;
    } else {
        if (g_0ef2[g_1542].loaded == 0)
            sub_7_1c1c(g_1542);
        switch (g_0ef2[g_1542].f_2aa) {
        case 0:
            g_153e.y = 30;
            g_153e.x = 9;
            break;
        case 1:
            g_153e.y = g_1548.bottom - g_1548.top - 12 - Img_CellHeight(g_0ef2[g_1542].image, 0);
            g_153e.x = 9;
            break;
        case 2:
            g_153e.y = g_1548.bottom - g_1548.top - 60 - Img_CellHeight(g_0ef2[g_1542].image, 0);
            g_153e.x = g_1548.left + 50;
            break;
        }
        g_153c = 0;
        g_153a = 0;
        g_1538 = *g_0ef2[g_1542].frames;
        sub_7_1797(a_6);
    }
}

/* 7:1797 */
void far sub_7_1797(int a_6)
{
    if (g_0ef2[g_1542].f_2aa == 2) {
        if (g_14fe++ < 5)
            return;
        else
            g_14fe = 0;
    }
    if (g_0ef2[g_1542].f_2aa == 0) {
        if (g_155a != NULL)
            sub_2_0e19(g_1550, g_155a, 0, 0, 0, 0, 0, 0, 0, -1, 0);
    } else if (g_1556 != NULL)
        sub_2_0e19(g_1550, g_1556, 0, 0, 0, 0, 0, 0, 0, -1, 0);
    if (g_153a != 0) {
        if (g_0ef2[g_1542].frames[2] <= g_1538) {
            g_1538 = *g_0ef2[g_1542].frames;
            g_153a = 0;
        }
    } else if (g_0ef2[g_1542].f_2aa != 2) {
        g_153e.x += 3 - g_153c * 6;
        if (g_153c == 0 && g_1548.right - Img_CellWidth(g_0ef2[g_1542].image, g_0ef2[g_1542].frames[g_1538]) - g_1548.left <= g_153e.x) {
            if (*g_0ef2[g_1542].frames == 2)
                g_153c = !g_153c;
            else {
                g_153a = 1;
                g_1538 = g_0ef2[g_1542].frames[1];
            }
        }
        if (g_153c != 0 && g_153e.x <= g_1548.left) {
            if (*g_0ef2[g_1542].frames == 2)
                g_153c = !g_153c;
            else {
                g_153a = 1;
                g_1538 = g_0ef2[g_1542].frames[1];
            }
        }
        if (g_153a == 0 && g_0ef2[g_1542].frames[1] <= g_1538)
            g_1538 = *g_0ef2[g_1542].frames;
    } else if (g_0ef2[g_1542].frames[1] <= g_1538)
        g_1538 = *g_0ef2[g_1542].frames;
    if (g_0ef2[g_1542].image != NULL) {
        if (g_0ef2[g_1542].frames[g_1538] & -0x8000)
            g_153c = !g_153c;
        sub_2_0e19(g_1550, g_0ef2[g_1542].image, g_0ef2[g_1542].frames[g_1538] & 0x7fff, 0, 0, 0, 0, g_153e.x, g_153e.y, 0, g_153c);
        g_1538++;
    }
    sub_7_13ce(a_6);
}

/* 7:1aa7 */
void far sub_7_1aa7(void)
{
    void far *v_6;
    int v_8;
    RECT v_10;
    int v_12;
    int v_14;
    int v_16;
    int v_18;

    v_8 = sub_2_14b8(g_1550);
    if (v_8 != 0) {
        v_12 = CreateSolidBrush(0x10000e2);
        v_14 = SelectObject(v_8, v_12);
        v_10.top = 0;
        v_10.left = 0;
        v_10.bottom = g_1548.bottom - g_1548.top;
        v_10.right = g_1548.right - g_1548.left;
        FillRect(v_8, &v_10, v_12);
        SelectObject(v_8, v_14);
        DeleteObject(v_12);
        DeleteDC(v_8);
    }
    v_6 = Res_Lock(g_0d02, (LPCSTR)((g_1542 & 0x7fff) + 0x834), "IMAGE");
    if (v_6 != NULL) {
        v_16 = g_1548.right - g_1548.left - Img_CellWidth(v_6, 0) >> 1;
        v_18 = g_1548.bottom - g_1548.top - Img_CellHeight(v_6, 0) >> 1;
        sub_2_0e19(g_1550, v_6, 0, 0, 0, 0, 0, v_16, v_18, 0, 0);
        Res_Free(v_6);
    }
}

/* 7:1bc1 */
void far sub_7_1bc1(int a_6)
{
    if (g_0ef2[a_6].loaded != 0) {
        sub_7_1cea(a_6);
        g_0ef2[a_6].loaded = 0;
        g_0ef2[a_6].image = NULL;
    }
}
