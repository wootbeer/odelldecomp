#include "ODELL.H"

/* 8:109e */
void far Screen_Leave(void)
{
    int v_4;

    sub_7_0615();
    sub_11_0612();
    if (g_stage != NULL) {
        for (v_4 = 0; v_4 < g_stage->f_1c; v_4++)
            Res_Free(g_stage->f_1e[v_4]);
        g_stage->f_1c = 0;
    }
    sub_9_065b(g_stage);
    g_stage = NULL;
    sub_11_0441();
    GlobalUnlock(g_157c);
    GlobalFree(g_157c);
}

/* 8:1125 */
void far sub_8_1125(int a_6, int a_8)
{
    long v_6;
    char v_6a[100];
    char v_ce[100];
    char v_132[100];
    char v_164[50];

    if (g_0cb0 == 2)
        v_6 = g_0cbe + (long)(((long)g_0cb4 > 0) * 0x1388) + 0x2710;
    else
        v_6 = ((long)g_0cb4 - 1) * 0x1388 + g_0cbe + 0x4e20;
    g_0cc2 = v_6;
    g_065a = 1;
    LoadString(g_0d06, rand() % 11 + 0x591, &v_132, 255);
    if (a_8 == 0)
        LoadString(g_0d06, 0x58c, &v_6a, 255);
    else
        LoadString(g_0d06, 0x590, &v_6a, 255);
    ltoa(v_6, &v_164, 10);
    sub_9_19c3(&v_ce, &v_6a, &v_132, &v_164);
    SetWindowText(a_6, &v_ce);
}

/* 8:1223 */
int FAR PASCAL DlgBonus(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    int v_4;
    int v_6;
    int v_8;
    char v_108[256];

    switch (a_c) {
    case 272:
        v_8 = (g_0cb0 != 1 || g_0cb4 >= 4) && (g_0cb0 != 2 || g_0cb4 >= g_0cb6[0]);
        v_4 = GetDlgItem(a_e, 0x3f5);
        sub_8_1125(v_4, v_8);
        SetWindowText(GetDlgItem(a_e, 0x3f6), ltoa(g_0cbe, &v_108, 10));
        g_156e = v_8 * 0x2710 + 0x2710;
        SetWindowText(GetDlgItem(a_e, 0x3f7), ltoa(g_156e, &v_108, 10));
        g_1572 = g_0cbe;
        g_1576 = g_1572 + g_156e;
        SetWindowText(GetDlgItem(a_e, 0x3f8), ltoa(g_1572, &v_108, 10));
        SetTimer(a_e, 398, 20, 0);
        sub_2_1eae(a_e);
        return 1;
    case 275:
        v_6 = 100;
        if (g_156e - (long)v_6 < 0)
            v_6 = LOWORD(g_156e);
        g_156e -= (long)v_6;
        g_1572 += (long)v_6;
        SetWindowText(GetDlgItem(a_e, 0x3f7), ltoa(g_156e, &v_108, 10));
        SetWindowText(GetDlgItem(a_e, 0x3f8), ltoa(g_1572, &v_108, 10));
        Sound_Play(316);
if (g_156e <= 0) {KillTimer(a_e, 398); g_0cbe = g_1572; return 0;} return 0;
case 273:
if (a_a == 1 || a_a == 2) {EndDialog(a_e, 1); g_0cbe = g_1576; break;}
    }
    return 0;
}
