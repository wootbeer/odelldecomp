#include "odell.h"


/* 5:0000 */
void Game_StartFish(i16 a_6)
{
    i16 v_4;

    v_4 = g_0ef2[a_6].active;
    if (v_4 == 3)
        v_4 = rand() % 2 + 1;
    if (g_0568 != 0) {
        v_4 = g_0cec;
        a_6 = 20;
    }
    g_0cb2 = v_4;
    Reef_Init(a_6, g_0cb2);
}

/* 5:0060 */
i16 Game_New(i16 a_6, i16 a_8)
{
    i16 v_4;
    FARPROC v_8;
    i16 v_a;
    char v_10a[256];
    char v_124[26];

    if (a_8 == 108) {
        v_8 = MakeProcInstance((FARPROC)DlgChooseGame, g_0d06);
        g_0cb0 = DialogBox(g_0d06, MAKEINTRESOURCE(117), a_6, v_8);
        FreeProcInstance(v_8);
        if (g_0cb0 < 0) {
            L_00b0:
            return 0;
        }
        g_42f2 = 0;
        g_42ee = 0;
        g_0cb4 = 0;
        g_0cbe = 0;
        g_0cc2 = 0x1388;
        g_0cc6 = 0;
        g_065a = 1;
        if (rand() % 2 != 0)
            g_0cc6 = g_0cc6 | 1;
        v_4 = rand() % 3;
        if (v_4 == 1)
            g_0cc6 = g_0cc6 | 2;
        else if (v_4 == 2)
            g_0cc6 = g_0cc6 | 4;
        L_012e:
        v_a = sub_5_030a(a_6);
        if (v_a < 0)
            goto L_00b0;
        Game_StartFish(v_a);
        g_fish->state = 0x100000;
        g_0e0e[0] = 0;
        g_0e00[0] = 0;
    } else {
        if (Game_Load(a_6) == 0) {
            g_065a = 1;
            return 0;
        }
        if (g_0cb0 == 3)
            sub_4_0842();
    }
    Rewind_Forget();
    Game_Begin();
    switch (g_0cb0) {
    case 1:
    case 2:
        lstrcpy(v_10a, "You need to get ");
        sub_9_1a90(g_0cc2, v_124);
        lstrcat(v_10a, v_124);
        lstrcat(v_10a, " points to make it to the next fish.  Good Luck!");
        MessageBox(g_hwnd, v_10a, "", 0);
        break;
    case 3:
        g_0cc2 = 0x7fffffff;
        break;
    }
    return 1;
}

/* from the title to the reef; a part of Game_New in the original */
void Game_Begin(void)
{
    i16 a_6 = g_hwnd;

    if (g_0cb0 == 0) {
        EnableMenuItem(GetMenu(a_6), 104, 3);
        EnableMenuItem(GetMenu(a_6), 120, 3);
    } else {
        EnableMenuItem(GetMenu(a_6), 104, 0);
        EnableMenuItem(GetMenu(a_6), 120, 0);
    }
    EnableMenuItem(GetMenu(a_6), 109, 0);
    EnableMenuItem(GetMenu(a_6), 108, 3);
    EnableMenuItem(GetMenu(a_6), 101, 3);
    EnableMenuItem(GetMenu(a_6), 112, 3);
    EnableMenuItem(GetMenu(a_6), 117, 3);
    sub_10_0101();
    g_0cac = 2;
    Screen_Enter();
    g_42e6 = 0;
    g_0dfe = CreateWindow("BUTTON", "Info", 0x50000000, 0, 321, 80, 20, a_6, 0x1388, g_0d06, NULL);
}

/* 5:030a */
i16 sub_5_030a(i16 a_6)
{
    FARPROC v_6;
    i16 v_8;

    v_8 = -1;
    if (g_0cb0 == 3) {
        v_6 = MakeProcInstance((FARPROC)DlgCreateAFish, g_0d06);
        v_8 = DialogBoxParam(g_0d06, MAKEINTRESOURCE(122), a_6, v_6, 0x3e8);
        FreeProcInstance(v_6);
        if (v_8 == 0)
            v_8 = -1;
        else {
            g_0568 = 1;
            g_056a = g_0cea;
            v_8 = g_056a;
        }
    } else {
        v_6 = MakeProcInstance((FARPROC)DlgPickAFish, g_0d06);
        if (g_0cb0 == 1 || g_0cb0 == 2) {
            if (g_0cb4 > 0)
                v_8 = DialogBox(g_0d06, MAKEINTRESOURCE(0x844), a_6, v_6);
            else
                v_8 = DialogBox(g_0d06, MAKEINTRESOURCE(116), a_6, v_6);
        } else
            v_8 = DialogBox(g_0d06, MAKEINTRESOURCE(116), a_6, v_6);
        FreeProcInstance(v_6);
    }
    return v_8;
}

/* 5:03f2 */
void Game_End(i16 a_6)
{
    i16 v_4;
    i16 v_6;
    i16 v_8;
    char v_108[256];
    char v_122[26];

    v_4 = -1;
    g_42f2 = -1;
    lstrcpy(v_108, "The game ");
    if (strlen(g_0e0e) != 0)
        lstrcat(v_108, g_0e0e);
    else
        lstrcat(v_108, "(untitled)");
    lstrcat(v_108, " has not been saved, do you want to save it?");
    v_8 = 7;
    if (a_6 == 3 && g_0cb0 != 0)
        v_8 = MessageBox(g_hwnd, v_108, "", 35);
    else if (a_6 == 0 && g_0cb0 != 0)
        v_8 = MessageBox(g_hwnd, v_108, "", 36);
    if (v_8 == 2)
        return;
    else if (v_8 == 6)
        Game_Save(g_hwnd, 104);
    Screen_Leave();
    sub_6_0067();
    if (g_0568 != 0) {
        sub_4_1156();
        g_0ef2[20].loaded = 0;
        g_0568 = 0;
        g_056a = 255;
    }
    if (a_6 == 2) {
        switch (g_0cb0) {
        case 1:
            if (g_0cb4 < 4) {
                v_4 = sub_5_030a(g_hwnd);
                if (v_4 < 0) {
                    g_0c98 = 1;
                    v_4 = g_0d5a;
                }
            } else
                a_6 = 4;
            break;
        case 2:
            if (g_0cb4 < g_0cb6[0]) {
                v_4 = sub_5_030a(g_hwnd);
                if (v_4 < 0) {
                    g_0c98 = 1;
                    v_4 = g_0d5a;
                }
            } else
                a_6 = 4;
            break;
        }
    }
    if (v_4 >= 0) {
        if (g_065a == 0) {
            if (g_0cb0 == 2)
                g_0cc2 = g_0cbe + (i32)(((i32)g_0cb4 > 0) * 0x1388) + 0x2710;
            else
                g_0cc2 = ((i32)g_0cb4 - 1) * 0x1388 + g_0cbe + 0x4e20;
        }
        g_065a = 0;
        Game_StartFish(v_4);
        Screen_Enter();
        Music_Select(-1);
    } else {
        if (g_0cb0 == 2 && g_0cb4 >= g_0cb6[0] && a_6 == 1)
            a_6 = 4;
        if (g_0cb0 != 0 && (a_6 == 1 || a_6 == 4)) {
            v_6 = sub_3_0742(g_0d06, g_hwnd, g_0cb0 - 1, g_0cbe, a_6);
            if (v_6 != 0 || g_0cb0 == 1)
                sub_10_0000(1, g_0cb0 - 1);
            else {
                v_4 = sub_5_030a(g_hwnd);
                if (v_4 < 0) {
                    g_0c98 = 1;
                    v_4 = g_0d5a;
                }
                g_0cbe = 0;
                g_0cc2 = 0x1388;
                lstrcpy(v_108, "You need to get ");
                sub_9_1a90(g_0cc2, v_122);
                lstrcat(v_108, v_122);
                lstrcat(v_108, " points to make it to the next fish.  Good Luck!");
                MessageBox(g_hwnd, v_108, "", 0);
                g_fish->state = 0x100000;
                g_fish->health = 0x1f40;
                g_fish->energy = 0x2710;
                Game_StartFish(v_4);
                Screen_Enter();
                return;
            }
        } else
            sub_10_0000(0, 0);
        Music_Select(4);
        EnableMenuItem(GetMenu(g_hwnd), 109, 3);
        EnableMenuItem(GetMenu(g_hwnd), 104, 3);
        EnableMenuItem(GetMenu(g_hwnd), 120, 3);
        EnableMenuItem(GetMenu(g_hwnd), 112, 0);
        EnableMenuItem(GetMenu(g_hwnd), 117, 0);
        EnableMenuItem(GetMenu(g_hwnd), 108, 0);
        EnableMenuItem(GetMenu(g_hwnd), 101, 0);
        DestroyWindow(g_0dfe);
    }
}

/* 5:07bd */
i16 Game_Save(i16 a_6, i16 a_8)
{
    switch (a_8) {
    case 104:
        if (g_0e0e[0] != 0) {
            if (sub_5_0ab7() != 0) {
                EnableMenuItem(GetMenu(g_hwnd), 104, 0);
                return 1;
            } else {
                sub_5_08c1(a_6, "Could not write file %s", g_0e0e);
                return 0;
            }
        }
    case 120:
        if (sub_5_09aa(a_6) != 0) {
            if (sub_5_0ab7() != 0) {
                EnableMenuItem(GetMenu(a_6), 104, 0);
                return 1;
            } else {
                sub_5_08c1(a_6, "Could not write file %s", g_0e0e);
                return 0;
            }
        }
        return 0;
    default:
        break;
    }
    return 0;
}

/* 5:0842 */
i16 Game_Load(i16 a_6)
{
    i16 v_4;
    i16 v_6;

    v_4 = 0;
    if (sub_5_096e(a_6) != 0) {
        if (sub_5_0a37() == 0) {
            sub_5_08c1(a_6, "Could not read file %s!", g_0e0e);
            g_0e0e[0] = 0;
            g_0e00[0] = 0;
        } else
            v_4 = 1;
    }
    for (v_6 = 0; v_6 < 119; v_6++)
        g_fish[v_6].sprite = NULL;
    return v_4;
}

/* 5:08c1 */
void sub_5_08c1(u16 a_6, char *a_8, char *a_c)
{
    char v_50[78];

    wsprintf(v_50, a_8, *a_c != 0 ? a_c : "(untitled)");
    MessageBox(a_6, v_50, g_0cfe, 48);
}

char *g_022e[5] = { "Game Type (*.gam)", "*.gam", "Any Type (*.*)", "*.*", "\0" };

/* 5:0912 */
void sub_5_0912(i16 a_6)
{
    memset(&g_0e5e, 0, sizeof g_0e5e);
    g_0e5e.lStructSize = 72;
    g_0e5e.hwndOwner = a_6;
    g_0e5e.lpstrFilter = g_022e[0];
    g_0e5e.nFilterIndex = 0;
    g_0e5e.nMaxFile = 80;
    g_0e5e.nMaxFileTitle = 14;
    g_0e5e.lpstrDefExt = "gam";
}

/* 5:096e */
i16 sub_5_096e(i16 a_6)
{
    g_0e5e.hwndOwner = a_6;
    g_0e5e.lpstrFile = g_0e0e;
    g_0e5e.lpstrFileTitle = g_0e00;
    g_0e5e.Flags = 0x2004;
    return GetOpenFileName(&g_0e5e);
}

/* 5:09aa */
i16 sub_5_09aa(i16 a_6)
{
    g_0e5e.lpstrFile = g_0e0e;
    g_0e5e.lpstrFileTitle = g_0e00;
    g_0e5e.Flags = 6;
    return GetSaveFileName(&g_0e5e);
}

/* 5:09e0 */
i32 sub_5_09e0(i16 a_6)
{
    i32 v_6;
    i32 v_a;

    v_6 = _llseek(a_6, 0, 1);
    v_a = _llseek(a_6, 0, 2);
    _llseek(a_6, v_6, 0);
    return v_a;
}

/* A saved game: 64 bytes about the game, then 119 fish of 48 bytes. The original wrote its memory as it was; here
   the fish are longer (sprite is a pointer) and the variables aren't next to each other. */
#define SAVED_FISH 48

i16 Save_Head(u8 *b, i16 load)
{
    static const struct { void *p; i16 n; } part[] = {
        { &g_0cb0, 2 }, { &g_0cb2, 2 }, { &g_0cb4, 2 }, { g_0cb6, 8 }, { &g_0cbe, 4 }, { &g_0cc2, 4 },
        { &g_0cc6, 2 }, { g_0cc8, 20 }, { &g_0cdc, 2 }, { &g_0cde, 2 }, { &g_0ce0, 2 }, { &g_0ce2, 2 },
        { &g_0ce4, 2 }, { &g_0ce6, 2 }, { &g_0ce8, 2 }, { &g_0cea, 2 }, { &g_0cec, 2 }, { &g_0cee, 2 },
    };
    i16 i, at = 0;

    for (i = 0; i < sizeof part / sizeof part[0]; i++) {
        if (load)
            memcpy(part[i].p, b + at, part[i].n);
        else
            memcpy(b + at, part[i].p, part[i].n);
        at += part[i].n;
    }
    return at;
}

void Save_Fish(u8 *b, Fish *fish, i16 load)
{
    i16 i, n = offsetof(Fish, sprite);

    for (i = 0; i < 119; i++, b += SAVED_FISH, fish++) {
        if (load) {
            memcpy(fish, b, n);
            fish->sprite = NULL;
        } else {
            memcpy(b, fish, n);
            memset(b + n, 0, SAVED_FISH - n);
        }
    }
}

/* 5:0a37 */
i16 sub_5_0a37(void)
{
    i16 v_4;
    i16 v_6;
    i16 v_8;
    u8 buf[0x1650] = { 0 };

    v_4 = 0x1650;
    if (g_fish == NULL && g_fish == NULL) {
        L_0a59:
        return 0;
    }
    if ((v_6 = _lopen(g_0e0e, 32)) == -1)
        goto L_0a59;
    v_8 = _lread(v_6, buf, 64);
    Save_Head(buf, 1);
    v_8 = _lread(v_6, buf, v_4);
    Save_Fish(buf, g_fish, 1);
    _lclose(v_6);
    Reef_Attach(g_fish);
    return 1;
}

/* 5:0ab7 */
i16 sub_5_0ab7(void)
{
    i16 v_4;
    i32 v_8;
    Fish *v_c;
    u8 buf[0x1650];

    if ((v_4 = _lopen(g_0e0e, 17)) == -1 && (v_4 = _lcreat(g_0e0e, 0)) == -1)
        return 0;
    v_8 = 64;
    if ((i32)_lwrite(v_4, buf, Save_Head(buf, 0)) != v_8) {
        _lclose(v_4);
        return 0;
    }
    v_8 = 0x1650;
    v_c = sub_6_0082();
    Save_Fish(buf, v_c, 0);
    v_8 = (i32)_lwrite(v_4, buf, v_8);
    _lclose(v_4);
    return v_8 != -1;
}

/* 5:0b60 */
BOOL DlgChooseGame(HWND a_e, UINT a_c, WPARAM a_a, LPARAM a_6)
{
    i16 v_4;
    i16 v_6;
    FARPROC v_a;

    switch (a_c) {
    case 272:
        CheckRadioButton(a_e, 0x3f9, 0x3fc, 0x3fa);
        sub_2_1eae(a_e);
        return 1;
    case 273:
        switch (a_a) {
        case 1:
            v_4 = 0x3f8;
            v_6 = 0;
            while (v_6 == 0 && ++v_4 <= 0x3fc)
                v_6 = (i16)SendDlgItemMessage(a_e, v_4, BM_GETCHECK, 0, 0);
            EndDialog(a_e, v_4 - 0x3f9);
            break;
        case 4:
            v_a = MakeProcInstance((FARPROC)DlgHelp, g_0d06);
            DialogBoxParam(g_0d06, MAKEINTRESOURCE(114), a_e, v_a, 1);
            FreeProcInstance(v_a);
            break;
        case 2:
            EndDialog(a_e, -1);
            break;
        }
    }
    return 0;
}
