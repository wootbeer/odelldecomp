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
            Sound_Play(SOUND_NEW_SCREEN);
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
            if (fish != NULL && fish->state & (STATE_PURSUING | STATE_ATTACKING | STATE_EATING | STATE_BITING)) {
                target = g_fish[fish->other].sprite;
                if (target != NULL && target != (Sprite *)NOT_SHOWN) {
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
                if (g_fish->state & STATE_HIDDEN && g_cursor != g_cursorHidden) {
                    SetCursor(g_cursorHidden);
                    g_cursor = g_cursorHidden;
                } else if (!(g_fish->state & STATE_HIDDEN) && g_cursor != g_cursorPlay) {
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
                dead = sprite->fish->state == STATE_DEAD;
            else
                dead = 0;
            if (sprite->remove != 0 || dead != 0) {
                if (dead != 0) {
                    at.x = sprite->cur.pos.x + sprite->cur.box.right / 2;
                    at.y = sprite->cur.pos.y + sprite->cur.box.bottom / 2;
                    if ((puff = Sprite_New(g_stage, SPRITE_ARRRGH, at, 0, 1, 1)) != NULL) {
                        Sprite_SetAnim(g_stage, puff, ANIM_SWIM);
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
        if (g_fish->state & STATE_DEAD || ((g_gameKind == GAME_CHALLENGE || g_gameKind == GAME_TOURNAMENT) &&
            g_score >= g_goal)) {
            if (g_fish->state & STATE_DEAD) {
                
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
                case BITE_FOOD:
                    death = DIED_EATEN;
                    break;
                case BITE_STOMACHACHE:
                case BITE_POISONOUS:
                case BITE_DEADLY:
                    death = DIED_POISONED;
                    break;
                case BITE_CHUNK_VERY_SICK:
                case BITE_CHUNK_SICK:
                    death = DIED_BIT_POISON;
                    break;
                case BITE_CHUNK_STOMACHACHE:
                    death = DIED_BITTEN;
                    break;
                case DEATH_STARVED:
                    death = DIED_STARVED;
                    break;
                case DEATH_INFECTION:
                    death = DIED_INFECTION;
                    break;
                default:
                    death = DIED_STARVED;
                    break;
                }
                LoadString(g_instance, rand() % 20 + STR_EXCLAIM_BAD, exclaim, 255);
                if (g_killer == SP_GIANT_CLAM)
                    death = DIED_CRUSHED;
                LoadString(g_instance, (UINT)(death + STR_DIED) - 1, cause, 255);
                if (g_killer != 0)
                    LoadString(g_instance, g_killer + STR_SPECIES, killer, 255);
                g_fishNumber++;
                Text_Fill(text, cause, exclaim, killer);
                MessageBox(g_hwnd, text, "", MB_OK);
                Game_End(END_DIED);
            } else {
                if (g_score >= g_goal)
                    g_score = g_goal;
                g_fishNumber++;
                proc = MakeProcInstance((FARPROC)DlgBonus, g_instance);
                DialogBox(g_instance, MAKEINTRESOURCE(DLG_BONUS), g_hwnd, proc);
                FreeProcInstance(proc);
                Game_End(END_NEXT_FISH);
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
    RECT rect = { 0, 0, SCREEN_W, SCREEN_H };
    void *extra;
    i16 x;
    i16 y;
    i16 i;

    if (reef_view != REEF_SCREENS || reef_native) {
        Reef_Enter();
        return;
    }
    x = 0;
    y = 0;
    g_needsPaint = 1;
    g_screenShown = g_fish->screen;
    g_stageMem = GlobalAlloc(GMEM_FIXED, sizeof(Stage));
    g_stage = GlobalLock(g_stageMem);
    Stage_Init(g_stage, &rect);
    i = g_fish->screen;
    g_gridY = i / 3;
    g_gridX = i % 3;
    Stage_AddFish();
    Stage_StartAnims();
    g_fish->state = STATE_PLAYER;
    g_stage->corals = 0;
    found = FindResource(g_dataRes, MAKEINTRESOURCE(g_screenShown + RC_CORALS), RT_RCDATA);
    res = LoadResource(g_dataRes, found);
    if (res != 0) {
        data = LockResource(res);
        g_stage->corals = *(i16 *)data;
        data = (char *)data + 2;
        for (i = 0; g_stage->corals > i; i++) {
            g_stage[0].coral[i] = Res_Lock(g_imgRes, MAKEINTRESOURCE(*(i16 *)data + IMG_CORALS), "IMAGE");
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
    if (g_screenShown == 0 && g_extras & EXTRA_MAST) {
        extra = Res_Lock(g_imgRes, MAKEINTRESOURCE(IMG_MAST), "IMAGE");
        if (extra != NULL) {
            y = SCREEN_H - Img_CellHeight(extra, 0);
            if (g_backdrop != NULL)
                Img_DrawOnImage(g_backdrop, 0, extra, 0, 0, 0, 0, 0, x, y, 0, 0);
            Res_Free(extra);
        }
    }
    if (g_screenShown == 8 && g_extras >= 2) {
        if (g_extras & EXTRA_WRECK)
            extra = Res_Lock(g_imgRes, MAKEINTRESOURCE(IMG_WRECK), "IMAGE");
        else
            extra = Res_Lock(g_imgRes, MAKEINTRESOURCE(IMG_SHIP), "IMAGE");
        if (extra != NULL) {
            x = SCREEN_W - Img_CellWidth(extra, 0) - 1;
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

    if (g_gameKind == GAME_TOURNAMENT)
        goal = g_score + (i32)(((i32)g_fishNumber > 0) * 5000) + 10000;
    else
        goal = ((i32)g_fishNumber - 1) * 5000 + g_score + 20000;
    g_goal = goal;
    g_goalSet = 1;
    LoadString(g_instance, rand() % 11 + STR_PRAISE, praise, 255);
    if (won == 0)
        LoadString(g_instance, STR_NEXT_LEVEL, format, 255);
    else
        LoadString(g_instance, STR_GAME_WON, format, 255);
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
    case WM_INITDIALOG:
        won = (g_gameKind != GAME_CHALLENGE || g_fishNumber >= CHALLENGE_FISH) &&
            (g_gameKind != GAME_TOURNAMENT || g_fishNumber >= g_challengeFish[0]);
        control = GetDlgItem(dlg, ID_BONUS_MESSAGE);
        Bonus_SetText(control, won);
        SetWindowText(GetDlgItem(dlg, ID_BONUS_POINTS), ltoa(g_score, text, 10));
        g_bonusLeft = won * 10000 + 10000;
        SetWindowText(GetDlgItem(dlg, ID_BONUS_BONUS), ltoa(g_bonusLeft, text, 10));
        g_bonusScore = g_score;
        g_bonusTotal = g_bonusScore + g_bonusLeft;
        SetWindowText(GetDlgItem(dlg, ID_BONUS_TOTAL), ltoa(g_bonusScore, text, 10));
        SetTimer(dlg, TIMER_BONUS, 20, 0);
        Dlg_Centre(dlg);
        return 1;
    case WM_TIMER:
        step = 100;
        if (g_bonusLeft - (i32)step < 0)
            step = LOWORD(g_bonusLeft);
        g_bonusLeft -= (i32)step;
        g_bonusScore += (i32)step;
        SetWindowText(GetDlgItem(dlg, ID_BONUS_BONUS), ltoa(g_bonusLeft, text, 10));
        SetWindowText(GetDlgItem(dlg, ID_BONUS_TOTAL), ltoa(g_bonusScore, text, 10));
        Sound_Play(SOUND_BONUS);
if (g_bonusLeft <= 0) {KillTimer(dlg, TIMER_BONUS); g_score = g_bonusScore; return 0;} return 0;
case WM_COMMAND:
if (wParam == IDOK || wParam == IDCANCEL) {EndDialog(dlg, 1); g_score = g_bonusTotal; break;}
    }
    return 0;
}
