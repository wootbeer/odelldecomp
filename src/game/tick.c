#include "odell.h"

i16 g_065a = 0;

/* 8:0780 */
void Game_Tick(void)
{
    FARPROC v_6;
    u16 v_8;
    u16 v_a;
    i16 v_c;
    i32 v_10;
    i16 v_12;
    Sprite *v_16;
    Sprite *v_1a;
    Sprite *v_1e;
    Fish *v_22;
    i16 v_24;
    i16 v_26;
    i16 v_28;
    i16 v_2a;
    POINT v_2e;
                char v_130[256];
                char v_230[256];
                char v_330[256];
                char v_530[1024];
    
    /* the compiler's temporary for a switch is at switch_temp_30 */

    v_2a = 0;
    if (g_4712 == 0) {
        if (reef_wide)
            g_157a = g_fish->screen;
        else if (g_fish->screen != g_157a) {
            Sound_Play(305);
            Screen_Leave();
            Screen_Enter();
        }
        if (g_fish->energy > 0)
            g_0564 = g_0566 = 0;
        Reef_Tick();
        v_16 = g_stage->first;
        g_0786 = 0;
        for (; v_16 != NULL; v_16 = v_16->next) {
            v_22 = v_16->fish;
            if (v_22 != NULL && v_22->state & 0x60014) {
                v_1e = g_fish[v_22->other].sprite;
                if (v_1e != NULL && v_1e != (Sprite *)0xffff) {
                    g_45e6[g_0786] = v_1e;
                    g_0786++;
                }
            }
        }
        for (v_a = 0; v_a < g_0786; v_a++)
            sub_9_07c6(g_stage, g_45e6[v_a]);
        v_16 = g_stage->first;
        v_28 = g_476e;
        v_26 = g_4770;
        while (v_16 != NULL) {
            v_22 = v_16->fish;
            v_2a = 1;
            if (v_22 == g_fish) {
                Player_Move(g_fish, v_16);
                sub_8_0688(g_stage, v_16);
                if (g_fish->state & 256 && g_0c9a != g_0ca0) {
                    SetCursor(g_0ca0);
                    g_0c9a = g_0ca0;
                } else if (!(g_fish->state & 256) && g_0c9a != g_0c9c) {
                    SetCursor(g_0c9c);
                    g_0c9a = g_0c9c;
                }
                L_092f:
                v_2a = v_28 == g_476e && v_26 == g_4770;
            }
            if (v_2a != 0) {
                sub_11_097b(v_16);
                v_16 = v_16->next;
            } else
                v_16 = NULL;
        }
        v_16 = g_stage->first;
        while (v_16 != NULL) {
            if (v_16->fish != NULL)
                v_24 = v_16->fish->state == 0x400;
            else
                v_24 = 0;
            if (v_16->f_72 != 0 || v_24 != 0) {
                if (v_24 != 0) {
                    v_2e.x = v_16->cur.pos.x + v_16->cur.f_14.right / 2;
                    v_2e.y = v_16->cur.pos.y + v_16->cur.f_14.bottom / 2;
                    if ((v_1a = sub_8_1605(g_stage, 78, v_2e, 0, 1, 1)) != NULL) {
                        sub_8_1418(g_stage, v_1a, 0);
                        v_1a->f_70 = 1;
                        v_1a->fish = NULL;
                    }
                }
                v_16->fish->sprite = NULL;
                sub_8_1837(g_stage, v_16, 0);
            }
            v_16 = v_16->next;
        }
        if (v_2a != 0)
            sub_11_06ef();
        v_c = GetDC(g_hwnd);
        Status_Draw(v_c, 0);
        if (v_2a != 0 && g_4712 == 0) {
            for (v_8 = 0; v_8 < 10; v_8++) {
                if (g_4788[v_8] >= 0)
                    Sponge_Draw(v_8, 1);
            }
            Stage_Draw(g_stage, g_0cf0, g_0ca6, v_c, 0, NULL);
        }
        ReleaseDC(g_hwnd, v_c);
        if (g_fish->state & 0x400 || ((g_0cb0 == 1 || g_0cb0 == 2) && g_0cbe >= g_0cc2)) {
            if (g_fish->state & 0x400) {
                
                v_10 = Time_Ticks60() + 180;
                do {
                    v_16 = g_stage->first;
                    while (v_16 != NULL) {
                        sub_11_097b(v_16);
                        v_16 = v_16->next;
                    }
                    v_c = GetDC(g_hwnd);
                    Stage_Draw(g_stage, g_0cf0, g_0ca6, v_c, 0, NULL);
                    ReleaseDC(g_hwnd, v_c);
                    port_idle();
                } while (Time_Ticks60() < v_10);
                switch (g_0564) {
                case 1:
                    v_12 = 2;
                    break;
                case 5:
                case 6:
                case 7:
                    v_12 = 3;
                    break;
                case 16:
                case 17:
                    v_12 = 4;
                    break;
                case 15:
                    v_12 = 5;
                    break;
                case 28:
                    v_12 = 1;
                    break;
                case 29:
                    v_12 = 6;
                    break;
                default:
                    v_12 = 1;
                    break;
                }
                LoadString(g_0d06, rand() % 20 + 0x515, v_330, 255);
                if (g_0566 == 45)
                    v_12 = 7;
                LoadString(g_0d06, (UINT)(v_12 + 0x566) - 1, v_230, 255);
                if (g_0566 != 0)
                    LoadString(g_0d06, g_0566 + 0x44d, v_130, 255);
                g_0cb4++;
                sub_9_19c3(v_530, v_230, v_330, v_130);
                MessageBox(g_hwnd, v_530, "", 0);
                Game_End(1);
            } else {
                if (g_0cbe >= g_0cc2)
                    g_0cbe = g_0cc2;
                g_0cb4++;
                v_6 = MakeProcInstance((FARPROC)DlgBonus, g_0d06);
                DialogBox(g_0d06, MAKEINTRESOURCE(105), g_hwnd, v_6);
                FreeProcInstance(v_6);
                Game_End(2);
            }
        }
    }
}

/* 8:0d2b */
void Screen_Enter(void)
{
    i16 v_4;
    i16 v_6;
    void *v_a;
    RECT v_12 = { 0, 0, 512, 320 };
    void *v_16;
    i16 v_18;
    i16 v_1a;
    i16 v_1c;

    if (reef_view != REEF_SCREENS) {
        Reef_Enter();
        return;
    }
    v_18 = 0;
    v_1a = 0;
    g_4712 = 1;
    g_157a = g_fish->screen;
    g_157c = GlobalAlloc(0, sizeof(Stage));
    g_stage = GlobalLock(g_157c);
    sub_9_0000(g_stage, &v_12);
    v_1c = g_fish->screen;
    g_4770 = v_1c / 3;
    g_476e = v_1c % 3;
    sub_11_06ef();
    sub_11_0681();
    g_fish->state = 0x100000;
    g_stage->f_1c = 0;
    v_4 = FindResource(g_0d04, MAKEINTRESOURCE(g_157a + 0x514), MAKEINTRESOURCE(10));
    v_6 = LoadResource(g_0d04, v_4);
    if (v_6 != 0) {
        v_a = LockResource(v_6);
        g_stage->f_1c = *(i16 *)v_a;
        v_a = (char *)v_a + 2;
        for (v_1c = 0; g_stage->f_1c > v_1c; v_1c++) {
            g_stage[0].f_1e[v_1c] = Res_Lock(g_0cae, MAKEINTRESOURCE(*(i16 *)v_a + 0x4af), "IMAGE");
            v_a = (char *)v_a + 2;
            g_stage[0].f_5a[v_1c].left = *(i16 *)v_a;
            v_a = (char *)v_a + 2;
            g_stage[0].f_5a[v_1c].top = *(i16 *)v_a;
            v_a = (char *)v_a + 2;
            g_stage[0].f_5a[v_1c].right = g_stage[0].f_5a[v_1c].left + Img_CellWidth(g_stage[0].f_1e[v_1c], 0) - 1;
            g_stage[0].f_5a[v_1c].bottom = g_stage[0].f_5a[v_1c].top + Img_CellHeight(g_stage[0].f_1e[v_1c], 0) - 1;
        }
        GlobalUnlock(v_6);
        FreeResource(v_6);
    }
    Screen_LoadBackdrop();
    sub_7_04a8(g_fish->screen);
    Sponge_Load(g_fish->screen);
    if (g_157a == 0 && g_0cc6 & 1) {
        v_16 = Res_Lock(g_0cae, MAKEINTRESOURCE(0x3ec), "IMAGE");
        if (v_16 != NULL) {
            v_1a = 320 - Img_CellHeight(v_16, 0);
            if (g_0ca6 != NULL)
                sub_2_10cd(g_0ca6, 0, v_16, 0, 0, 0, 0, 0, v_18, v_1a, 0, 0);
            Res_Free(v_16);
        }
    }
    if (g_157a == 8 && g_0cc6 >= 2) {
        if (g_0cc6 & 2)
            v_16 = Res_Lock(g_0cae, MAKEINTRESOURCE(0x3ed), "IMAGE");
        else
            v_16 = Res_Lock(g_0cae, MAKEINTRESOURCE(0x3ee), "IMAGE");
        if (v_16 != NULL) {
            v_18 = 512 - Img_CellWidth(v_16, 0) - 1;
            v_1a = 1;
            if (g_0ca6 != NULL)
                sub_2_10cd(g_0ca6, 0, v_16, 0, 0, 0, 0, 0, v_18, v_1a, 0, 0);
            Res_Free(v_16);
        }
    }
    if (g_0ca6 != NULL)
        sub_2_0e19(g_0cf0, g_0ca6, 0, 0, 0, 0, 0, 0, 0, -1, 0);
    InvalidateRect(g_hwnd, NULL, 0);
}

/* 8:109e */
void Screen_Leave(void)
{
    i16 v_4;

    Reef_Leave();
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
void sub_8_1125(i16 a_6, i16 a_8)
{
    i32 v_6;
    char v_6a[256];
    char v_ce[1024];
    char v_132[256];
    char v_164[50];

    if (g_0cb0 == 2)
        v_6 = g_0cbe + (i32)(((i32)g_0cb4 > 0) * 0x1388) + 0x2710;
    else
        v_6 = ((i32)g_0cb4 - 1) * 0x1388 + g_0cbe + 0x4e20;
    g_0cc2 = v_6;
    g_065a = 1;
    LoadString(g_0d06, rand() % 11 + 0x591, v_132, 255);
    if (a_8 == 0)
        LoadString(g_0d06, 0x58c, v_6a, 255);
    else
        LoadString(g_0d06, 0x590, v_6a, 255);
    ltoa(v_6, v_164, 10);
    sub_9_19c3(v_ce, v_6a, v_132, v_164);
    SetWindowText(a_6, v_ce);
}

/* 8:1223 */
BOOL DlgBonus(HWND a_e, UINT a_c, WPARAM a_a, LPARAM a_6)
{
    i16 v_4;
    i16 v_6;
    i16 v_8;
    char v_108[256];

    switch (a_c) {
    case 272:
        v_8 = (g_0cb0 != 1 || g_0cb4 >= 4) && (g_0cb0 != 2 || g_0cb4 >= g_0cb6[0]);
        v_4 = GetDlgItem(a_e, 0x3f5);
        sub_8_1125(v_4, v_8);
        SetWindowText(GetDlgItem(a_e, 0x3f6), ltoa(g_0cbe, v_108, 10));
        g_156e = v_8 * 0x2710 + 0x2710;
        SetWindowText(GetDlgItem(a_e, 0x3f7), ltoa(g_156e, v_108, 10));
        g_1572 = g_0cbe;
        g_1576 = g_1572 + g_156e;
        SetWindowText(GetDlgItem(a_e, 0x3f8), ltoa(g_1572, v_108, 10));
        SetTimer(a_e, 398, 20, 0);
        sub_2_1eae(a_e);
        return 1;
    case 275:
        v_6 = 100;
        if (g_156e - (i32)v_6 < 0)
            v_6 = LOWORD(g_156e);
        g_156e -= (i32)v_6;
        g_1572 += (i32)v_6;
        SetWindowText(GetDlgItem(a_e, 0x3f7), ltoa(g_156e, v_108, 10));
        SetWindowText(GetDlgItem(a_e, 0x3f8), ltoa(g_1572, v_108, 10));
        Sound_Play(316);
if (g_156e <= 0) {KillTimer(a_e, 398); g_0cbe = g_1572; return 0;} return 0;
case 273:
if (a_a == 1 || a_a == 2) {EndDialog(a_e, 1); g_0cbe = g_1576; break;}
    }
    return 0;
}
