#include "odell.h"

i16 g_goalSet = 0;

/* 8:0780 */
void Game_Tick(void)
{
    FARPROC proc;
    u16 i;
    u16 n;
    i16 dc;
    i32 until;
    i16 death;
    Sprite *sprite;
    Sprite *puff;
    Sprite *target;
    Fish *fish;
    i16 dead;
    i16 gridY;
    i16 gridX;
    i16 sameScreen;
    POINT at;
                char killer[256];
                char cause[256];
                char exclaim[256];
                char text[1024];
    
    /* the compiler's temporary for a switch is at switch_temp_30 */

    sameScreen = 0;
    if (g_needsPaint == 0) {
        if (reef_wide)
            g_screenShown = g_fish->screen;
        else if (g_fish->screen != g_screenShown) {
            Sound_Play(305);
            Screen_Leave();
            Screen_Enter();
        }
        if (g_fish->energy > 0)
            g_deathCause = g_killer = 0;
        Reef_Tick();
        sprite = g_stage->first;
        g_targetCount = 0;
        for (; sprite != NULL; sprite = sprite->next) {
            fish = sprite->fish;
            if (fish != NULL && fish->state & 0x60014) {
                target = g_fish[fish->other].sprite;
                if (target != NULL && target != (Sprite *)0xffff) {
                    g_targets[g_targetCount] = target;
                    g_targetCount++;
                }
            }
        }
        for (n = 0; n < g_targetCount; n++)
            Stage_MoveFirst(g_stage, g_targets[n]);
        sprite = g_stage->first;
        gridX = g_gridX;
        gridY = g_gridY;
        while (sprite != NULL) {
            fish = sprite->fish;
            sameScreen = 1;
            if (fish == g_fish) {
                Player_Move(g_fish, sprite);
                Player_CheckHiding(g_stage, sprite);
                if (g_fish->state & 256 && g_cursor != g_cursorHidden) {
                    SetCursor(g_cursorHidden);
                    g_cursor = g_cursorHidden;
                } else if (!(g_fish->state & 256) && g_cursor != g_cursorPlay) {
                    SetCursor(g_cursorPlay);
                    g_cursor = g_cursorPlay;
                }
                L_092f:
                sameScreen = gridX == g_gridX && gridY == g_gridY;
            }
            if (sameScreen != 0) {
                Sprite_Update(sprite);
                sprite = sprite->next;
            } else
                sprite = NULL;
        }
        sprite = g_stage->first;
        while (sprite != NULL) {
            if (sprite->fish != NULL)
                dead = sprite->fish->state == 0x400;
            else
                dead = 0;
            if (sprite->remove != 0 || dead != 0) {
                if (dead != 0) {
                    at.x = sprite->cur.pos.x + sprite->cur.box.right / 2;
                    at.y = sprite->cur.pos.y + sprite->cur.box.bottom / 2;
                    if ((puff = Sprite_New(g_stage, 78, at, 0, 1, 1)) != NULL) {
                        Sprite_SetAnim(g_stage, puff, 0);
                        puff->once = 1;
                        puff->fish = NULL;
                    }
                }
                sprite->fish->sprite = NULL;
                Sprite_Delete(g_stage, sprite, 0);
            }
            sprite = sprite->next;
        }
        if (sameScreen != 0)
            Stage_AddFish();
        dc = GetDC(g_hwnd);
        Status_Draw(dc, 0);
        if (sameScreen != 0 && g_needsPaint == 0) {
            for (i = 0; i < 10; i++) {
                if (g_spongeSlot[i] >= 0)
                    Sponge_Draw(i, 1);
            }
            Stage_Draw(g_stage, g_screenDib, g_backdrop, dc, 0, NULL);
        }
        ReleaseDC(g_hwnd, dc);
        if (g_fish->state & 0x400 || ((g_gameKind == 1 || g_gameKind == 2) && g_score >= g_goal)) {
            if (g_fish->state & 0x400) {
                
                until = Time_Ticks60() + 180;
                do {
                    sprite = g_stage->first;
                    while (sprite != NULL) {
                        Sprite_Update(sprite);
                        sprite = sprite->next;
                    }
                    dc = GetDC(g_hwnd);
                    Stage_Draw(g_stage, g_screenDib, g_backdrop, dc, 0, NULL);
                    ReleaseDC(g_hwnd, dc);
                    port_idle();
                } while (Time_Ticks60() < until);
                switch (g_deathCause) {
                case 1:
                    death = 2;
                    break;
                case 5:
                case 6:
                case 7:
                    death = 3;
                    break;
                case 16:
                case 17:
                    death = 4;
                    break;
                case 15:
                    death = 5;
                    break;
                case 28:
                    death = 1;
                    break;
                case 29:
                    death = 6;
                    break;
                default:
                    death = 1;
                    break;
                }
                LoadString(g_instance, rand() % 20 + 0x515, exclaim, 255);
                if (g_killer == 45)
                    death = 7;
                LoadString(g_instance, (UINT)(death + 0x566) - 1, cause, 255);
                if (g_killer != 0)
                    LoadString(g_instance, g_killer + 0x44d, killer, 255);
                g_fishNumber++;
                Text_Fill(text, cause, exclaim, killer);
                MessageBox(g_hwnd, text, "", 0);
                Game_End(1);
            } else {
                if (g_score >= g_goal)
                    g_score = g_goal;
                g_fishNumber++;
                proc = MakeProcInstance((FARPROC)DlgBonus, g_instance);
                DialogBox(g_instance, MAKEINTRESOURCE(105), g_hwnd, proc);
                FreeProcInstance(proc);
                Game_End(2);
            }
        }
    }
}

/* 8:0d2b */
void Screen_Enter(void)
{
    i16 found;
    i16 res;
    void *data;
    RECT rect = { 0, 0, 512, 320 };
    void *extra;
    i16 x;
    i16 y;
    i16 i;

    if (reef_view != REEF_SCREENS) {
        Reef_Enter();
        return;
    }
    x = 0;
    y = 0;
    g_needsPaint = 1;
    g_screenShown = g_fish->screen;
    g_stageMem = GlobalAlloc(0, sizeof(Stage));
    g_stage = GlobalLock(g_stageMem);
    Stage_Init(g_stage, &rect);
    i = g_fish->screen;
    g_gridY = i / 3;
    g_gridX = i % 3;
    Stage_AddFish();
    Stage_StartAnims();
    g_fish->state = 0x100000;
    g_stage->corals = 0;
    found = FindResource(g_dataRes, MAKEINTRESOURCE(g_screenShown + 0x514), MAKEINTRESOURCE(10));
    res = LoadResource(g_dataRes, found);
    if (res != 0) {
        data = LockResource(res);
        g_stage->corals = *(i16 *)data;
        data = (char *)data + 2;
        for (i = 0; g_stage->corals > i; i++) {
            g_stage[0].coral[i] = Res_Lock(g_imgRes, MAKEINTRESOURCE(*(i16 *)data + 0x4af), "IMAGE");
            data = (char *)data + 2;
            g_stage[0].coralRect[i].left = *(i16 *)data;
            data = (char *)data + 2;
            g_stage[0].coralRect[i].top = *(i16 *)data;
            data = (char *)data + 2;
            g_stage[0].coralRect[i].right = g_stage[0].coralRect[i].left + Img_CellWidth(g_stage[0].coral[i], 0) - 1;
            g_stage[0].coralRect[i].bottom = g_stage[0].coralRect[i].top + Img_CellHeight(g_stage[0].coral[i], 0) - 1;
        }
        GlobalUnlock(res);
        FreeResource(res);
    }
    Screen_LoadBackdrop();
    Painted_Load(g_fish->screen);
    Sponge_Load(g_fish->screen);
    if (g_screenShown == 0 && g_extras & 1) {
        extra = Res_Lock(g_imgRes, MAKEINTRESOURCE(0x3ec), "IMAGE");
        if (extra != NULL) {
            y = 320 - Img_CellHeight(extra, 0);
            if (g_backdrop != NULL)
                Img_DrawOnImage(g_backdrop, 0, extra, 0, 0, 0, 0, 0, x, y, 0, 0);
            Res_Free(extra);
        }
    }
    if (g_screenShown == 8 && g_extras >= 2) {
        if (g_extras & 2)
            extra = Res_Lock(g_imgRes, MAKEINTRESOURCE(0x3ed), "IMAGE");
        else
            extra = Res_Lock(g_imgRes, MAKEINTRESOURCE(0x3ee), "IMAGE");
        if (extra != NULL) {
            x = 512 - Img_CellWidth(extra, 0) - 1;
            y = 1;
            if (g_backdrop != NULL)
                Img_DrawOnImage(g_backdrop, 0, extra, 0, 0, 0, 0, 0, x, y, 0, 0);
            Res_Free(extra);
        }
    }
    if (g_backdrop != NULL)
        Img_Draw(g_screenDib, g_backdrop, 0, 0, 0, 0, 0, 0, 0, -1, 0);
    InvalidateRect(g_hwnd, NULL, 0);
}

/* 8:109e */
void Screen_Leave(void)
{
    i16 i;

    Reef_Leave();
    Painted_Free();
    Stage_DropSprites();
    if (g_stage != NULL) {
        for (i = 0; i < g_stage->corals; i++)
            Res_Free(g_stage->coral[i]);
        g_stage->corals = 0;
    }
    Stage_Empty(g_stage);
    g_stage = NULL;
    Sponge_Free();
    GlobalUnlock(g_stageMem);
    GlobalFree(g_stageMem);
}

/* 8:1125 */
void Bonus_SetText(i16 control, i16 won)
{
    i32 goal;
    char format[256];
    char text[1024];
    char praise[256];
    char points[50];

    if (g_gameKind == 2)
        goal = g_score + (i32)(((i32)g_fishNumber > 0) * 0x1388) + 0x2710;
    else
        goal = ((i32)g_fishNumber - 1) * 0x1388 + g_score + 0x4e20;
    g_goal = goal;
    g_goalSet = 1;
    LoadString(g_instance, rand() % 11 + 0x591, praise, 255);
    if (won == 0)
        LoadString(g_instance, 0x58c, format, 255);
    else
        LoadString(g_instance, 0x590, format, 255);
    ltoa(goal, points, 10);
    Text_Fill(text, format, praise, points);
    SetWindowText(control, text);
}

/* 8:1223 */
BOOL DlgBonus(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    i16 control;
    i16 step;
    i16 won;
    char text[256];

    switch (msg) {
    case 272:
        won = (g_gameKind != 1 || g_fishNumber >= 4) && (g_gameKind != 2 || g_fishNumber >= g_challengeFish[0]);
        control = GetDlgItem(dlg, 0x3f5);
        Bonus_SetText(control, won);
        SetWindowText(GetDlgItem(dlg, 0x3f6), ltoa(g_score, text, 10));
        g_bonusLeft = won * 0x2710 + 0x2710;
        SetWindowText(GetDlgItem(dlg, 0x3f7), ltoa(g_bonusLeft, text, 10));
        g_bonusScore = g_score;
        g_bonusTotal = g_bonusScore + g_bonusLeft;
        SetWindowText(GetDlgItem(dlg, 0x3f8), ltoa(g_bonusScore, text, 10));
        SetTimer(dlg, 398, 20, 0);
        Dlg_Centre(dlg);
        return 1;
    case 275:
        step = 100;
        if (g_bonusLeft - (i32)step < 0)
            step = LOWORD(g_bonusLeft);
        g_bonusLeft -= (i32)step;
        g_bonusScore += (i32)step;
        SetWindowText(GetDlgItem(dlg, 0x3f7), ltoa(g_bonusLeft, text, 10));
        SetWindowText(GetDlgItem(dlg, 0x3f8), ltoa(g_bonusScore, text, 10));
        Sound_Play(316);
if (g_bonusLeft <= 0) {KillTimer(dlg, 398); g_score = g_bonusScore; return 0;} return 0;
case 273:
if (wParam == 1 || wParam == 2) {EndDialog(dlg, 1); g_score = g_bonusTotal; break;}
    }
    return 0;
}
