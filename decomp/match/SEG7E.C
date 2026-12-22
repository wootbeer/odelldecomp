#include "ODELL.H"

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
    if (g_1534 != 0 && GetObject(g_1534, 50, "" /* 1502 */) != 0) {
        g_150c = 1;
        g_1534 = CreateFontIndirect("" /* 1502 */);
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
