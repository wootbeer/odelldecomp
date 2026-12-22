#include "ODELL.H"

/* 7:1c1c */
int far sub_7_1c1c(int a_6)
{
    int v_4;
    int v_6;

    v_4 = 0;
    v_6 = LoadResource(g_0d04, FindResource(g_0d04, (LPSTR)(unsigned)(a_6 + 0xbb8), MAKEINTRESOURCE(10)));
    if (v_6 != 0) {
        g_0ef2[a_6].frames = LockResource(v_6);
        g_0ef2[a_6].image = Res_Lock(g_0d02, (LPSTR)(unsigned)(a_6 + 0x7d0), "IMAGE");
        if (g_0ef2[a_6].frames != NULL && g_0ef2[a_6].image != NULL)
            v_4 = 1;
    }
    return v_4;
}

/* 7:1cea */
void far sub_7_1cea(int a_6)
{
    GlobalUnlock(HIWORD(g_0ef2[a_6].frames) - 1);
    FreeResource(HIWORD(g_0ef2[a_6].frames) - 1);
    if (g_0ef2[a_6].image != NULL)
        Res_Free(g_0ef2[a_6].image);
}

/* 7:1d68 */
void far Screen_LoadBackdrop(void)
{
    int v_4;

    if (g_0ca6 != NULL)
        Res_Free(g_0ca6);
    switch (g_0cac) {
    case 0:
        v_4 = 0x3e8;
        break;
    case 1:
        v_4 = 0x3ea;
        break;
    default:
        sub_9_0ce6();
        v_4 = g_fish->screen + 0x44c;
        break;
    }
    g_0ca6 = Res_Lock(g_0cae, (LPSTR)(unsigned)v_4, "IMAGE");
    return;
}
