#include "ODELL.H"

/* 7:03aa */
void far sub_7_03aa(POINT far *a_6, int a_a)
{
    char v_3a[55];
    char v_72[55] = "";

    if (a_a >= 0)
        sub_7_06c6(a_a, &v_3a, v_72);
    else {
        a_a = sub_7_0d86(a_6);
        if (a_a >= 0)
            sub_7_067e(a_a, &v_3a);
    }
    if (a_a >= 0) {
        if (lstrlen(v_72) > 2)
            sub_7_0a03(g_hwnd, a_6, &v_3a, v_72);
        else
            sub_7_0a03(g_hwnd, a_6, &v_3a, NULL);
        g_0cac = 4;
        Cursor_Set(0, 0);
    }
}

/* 7:0458 */
void far sub_7_0458(POINT far *a_6)
{
    char pad_2[1];           /* not used */
    char v_a[7] = "Sponge";

    sub_7_0a03(g_hwnd, a_6, v_a, NULL);
    g_0cac = 4;
    Cursor_Set(0, 0);
}

/* 7:04a8 */
void far sub_7_04a8(int a_6)
{
    int v_4;
    int v_6;
    int v_8;
    int v_a;

    g_14fc = LoadLibrary("PNTRES.DLL");
    g_14fa = LoadResource(g_14fc, FindResource(g_14fc, (LPSTR)(unsigned)(a_6 + 609), MAKEINTRESOURCE(10)));
    g_056c = LockResource(g_14fa);
    g_14f8 = LoadResource(g_14fc, FindResource(g_14fc, (LPSTR)(unsigned)(a_6 + 618), MAKEINTRESOURCE(10)));
    g_0570 = LockResource(g_14f8);
    g_14f6 = LoadResource(g_14fc, FindResource(g_14fc, (LPSTR)(unsigned)(a_6 + 600), MAKEINTRESOURCE(10)));
    g_0574 = LockResource(g_14f6);
    g_14f4 = *(int far *)g_0570;
    for (v_4 = 0; v_4 < g_14f4; v_4++) {
        SetRectEmpty(&g_1454[v_4]);
        v_8 = *(int far *)((char far *)g_0570 + 2 + v_4 * 2);
        v_a = *(int far *)((char far *)g_0570 + 2 + (v_4 + 1) * 2);
        g_142c[v_4] = v_a - v_8;
        g_1454[v_4] = g_056c[v_8];
        for (v_6 = v_8 + 1; v_6 < v_a; v_6++)
            UnionRect(&g_1454[v_4], &g_056c[v_6], &g_1454[v_4]);
    }
}

/* 7:0615 */
void far sub_7_0615(void)
{
    if (g_14fa != 0) {
        GlobalUnlock(g_14fa);
        FreeResource(g_14fa);
    }
    if (g_14f8 != 0) {
        GlobalUnlock(g_14f8);
        FreeResource(g_14f8);
    }
    if (g_14f6 != 0) {
        GlobalUnlock(g_14f6);
        FreeResource(g_14f6);
    }
    if (g_14fc > 32)
        FreeLibrary(g_14fc);
}
