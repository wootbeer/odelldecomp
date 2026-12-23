#include "ODELL.H"

Stage far *g_stage = NULL;
int g_targetCount = 0;
long g_unset_45e2;
Sprite far *g_targets[75];
int g_needsPaint;
int g_gridScreens[3][3];
RECT g_gridRects[3][3];
int g_gridX;
int g_gridY;
int g_spongeCount;
int g_spongeStage[10];
int g_spongeSlot[10];
RECT far *g_spongeRects;
Image far *g_spongeImage;
char g_unused_47a4[2];
unsigned g_spongeRectsRes;

/* 11:0000 */
int far Rect_IsHidden(RECT far *rect)
{
    return 0;
}

/* 11:0012 */
void far Stage_Click(POINT far *at)
{
    Sprite far *sprite;
    int found;
    int done;
    RECT rect;

    done = 0;
    if (PtInRect(&g_stage->rect, *at) != 0) {
        if (g_mode == 3) {
            sprite = g_stage->last;
            while (sprite != NULL && done == 0) {
                rect = sprite->cur.rect;
                InflateRect(&rect, 5, 5);
                if (PtInRect(&rect, *at) != 0 && sprite->species != 78) {
                    Info_ShowAt(at, sprite->slot);
                    done = 1;
                }
                sprite = sprite->prev;
            }
            if (done == 0 && Sponge_At(at, &found) != 0) {
                Info_ShowSponge(at);
                done = 1;
            }
            if (done == 0)
                Info_ShowAt(at, -1);
        } else {
            sprite = g_stage->last;
            while (sprite != NULL && done == 0) {
                rect = sprite->cur.rect;
                InflateRect(&rect, 10, 10);
                if (sprite->slot != 0 && PtInRect(&rect, *at) != 0) {
                    Player_Attack(sprite->slot);
                    done = 1;
                }
                sprite = sprite->prev;
            }
            if (done == 0 && Sponge_At(at, &found) != 0 && found >= 0) {
                Player_Attack(found);
                done = 1;
            }
            if (done == 0) {
                found = Painted_At(at);
                if (found > -1) {
                    at->x += g_gridRects[g_gridX][g_gridY].left;
                    at->y += g_gridRects[g_gridX][g_gridY].top;
                    Player_AttackPainted(at, Painted_Kind(found));
                }
            }
        }
    }
}

/* 11:0228 */
void far Sponge_Load(int screen)
{
    int res;
    void far *count;
    Fish far *fish;
    Fish far *player;
    RECT rect;
    RECT view;
    POINT at;
    int i;
    int found;
    int slot;
    int sponges;
    int n;

    player = g_fish;
    sponges = 0;
    if (screen < 0 || screen > 8)
        return;
    g_spongeImage = Res_Lock(g_imgRes, (LPCSTR)(screen + 0xa8c), "IMAGE");
    if (g_spongeImage != NULL) {
        res = LoadResource(g_dataRes, FindResource(g_dataRes, (LPCSTR)(screen + 0x4ba), MAKEINTRESOURCE(10)));
        count = LockResource(res);
        g_spongeCount = *(int far *)count;
        GlobalUnlock(res);
        FreeResource(res);
        g_spongeRectsRes = LoadResource(g_dataRes, FindResource(g_dataRes, (LPCSTR)(screen + 0x4b0),
            MAKEINTRESOURCE(10)));
        if (g_spongeRectsRes != 0)
            g_spongeRects = LockResource(g_spongeRectsRes);
        else {
        }
    } else
        g_spongeCount = 0;
    for (i = 0; i < 10; i++) {
        g_spongeSlot[i] = -1;
        g_spongeStage[i] = -1;
    }
    if (g_spongeRects != NULL) {
        slot = g_firstOnScreen[player->screen];
        view = g_gridRects[g_gridX][g_gridY];
        do {
            fish = &g_fish[slot];
            found = -1;
            if (fish->species == 30) {
                sponges++;
                at.x = fish->pos.x - view.left;
                at.y = fish->pos.y - view.top;
                for (i = 0; i < g_spongeCount; i++) {
                    rect.top = g_spongeRects[i].top;
                    rect.left = g_spongeRects[i].left;
                    rect.bottom = g_spongeRects[i].bottom;
                    rect.right = g_spongeRects[i].right;
                    if (PtInRect(&rect, at) != 0) {
                        found = i;
                        break;
                    }
                }
                if (found >= 0)
                    g_spongeSlot[found] = slot;
            }
            slot = fish->next;
        } while (slot != 255);
        for (n = 0; n < sponges; n++)
            Sponge_Draw(n, 0);
    }
}

/* 11:0441 */
void far Sponge_Free(void)
{
    int i;

    for (i = 0; i < 10; i++)
        g_spongeStage[i] = 0;
    if (g_spongeImage != NULL) {
        if (g_spongeRectsRes != 0) {
            GlobalUnlock(g_spongeRectsRes);
            FreeResource(g_spongeRectsRes);
        }
        Res_Free(g_spongeImage);
    }
    g_spongeCount = 0;
}

/* 11:04a2 */
void far Sponge_Draw(int n, int show)
{
    RECT rect;
    POINT at;
    int energy;
    int before;
    int dc;

    before = g_spongeStage[n];
    if (g_spongeImage == NULL || g_spongeSlot[n] == -1)
        return;
    rect.top = g_spongeRects[n].top;
    rect.left = g_spongeRects[n].left;
    rect.bottom = g_spongeRects[n].bottom;
    rect.right = g_spongeRects[n].right;
    at.y = rect.top;
    at.x = rect.left;
    energy = LOWORD(g_fish[g_spongeSlot[n]].energy);
    if (g_fish[g_spongeSlot[n]].state & 0x400)
        energy = 0;
    if (energy > 0x1a0a)
        g_spongeStage[n] = 0;
    else if (energy > 0xd05)
        g_spongeStage[n] = 1;
    else if (energy > 0)
        g_spongeStage[n] = 2;
    else
        g_spongeStage[n] = 3;
    if (g_spongeStage[n] != before) {
        if (g_backdrop != NULL)
            Img_DrawOnImage(g_backdrop, 0, g_spongeImage, (n << 2) + g_spongeStage[n], 0, 0, 0, 0, at.x, at.y, 0, 0);
        if (show != 0) {
            dc = GetDC(g_hwnd);
            Stage_Draw(g_stage, g_screenDib, g_backdrop, dc, 1, &rect);
            ReleaseDC(g_hwnd, dc);
        }
    }
}

/* 11:0612 */
void far Stage_DropSprites(void)
{
    Sprite far *sprite;

    while ((sprite = g_stage->first) != NULL) {
        if (sprite->slot == 0) {
            g_playerAnim = sprite->anim;
            g_playerFlip = sprite->flip;
        }
        if (sprite->fish != NULL)
            sprite->fish->sprite = NULL;
        Sprite_Delete(g_stage, sprite, 1);
    }
}

/* 11:0681 */
void far Stage_StartAnims(void)
{
    Sprite far *sprite;

    sprite = g_stage->first;
    while (sprite != NULL) {
        if (sprite->fish != NULL) {
            if (sprite->fish->sprite == g_fish)
                Sprite_SetAnim(g_stage, sprite, g_playerAnim);
            else
                Sprite_SetAnim(g_stage, sprite, 0);
        }
        sprite = sprite->next;
    }
}

/* 11:06ef */
void far Stage_AddFish(void)
{
    Sprite far *sprite;
    RECT view;
    POINT at;
    Fish far *fish;
    Fish far *player;
    Species far *sp;
    unsigned slot;
    int last;
    int left;
    int add;
    int added;
    /* the compiler's temporary for a switch is at switch_temp_2a */

    player = g_fish;
    added = 0;
    slot = g_firstOnScreen[player->screen];
    fish = &g_fish[slot];
    while (slot <= 119) {
        switch (fish->species) {
        case 30:
        case 77:
        case 78:
        case 80:
            add = 0;
            break;
        default:
            add = fish->sprite == NULL && fish->state != 0x400;
        }
        if (add != 0) {
            added++;
            if (added > 10) {
                int before;
                
                before = fish->prev;
                Fish_MakeRoom(slot);
                fish = &g_fish[before];
                slot = before;
                added = -1000;
                add = 0;
            }
        }
        if (add != 0) {
            view = g_gridRects[g_gridX][g_gridY];
            at.x = fish->pos.x - view.left;
            at.y = fish->pos.y - view.top;
            sp = Species_Get(fish->species);
            if (sp->movement != 0)
                last = 0;
            else
                last = 1;
            if ((sprite = Sprite_New(g_stage, fish->species, at, 0, 1, last)) != NULL) {
                left = fish->pos.x <= fish->last.x;
                if (abs(fish->pos.x - fish->last.x) > 100)
                    left = !left;
                if (fish == g_fish)
                    left = g_playerFlip;
                if (left != 0) {
                    sprite->flip = 1;
                    sprite->cur.pos.x = at.x - (sprite->width - sprite->centreX);
                } else {
                    sprite->flip = 0;
                    sprite->cur.pos.x = at.x - sprite->centreX;
                }
                sprite->cur.pos.y -= sprite->centreY;
                sprite->reef.x = fish->pos.x;
                sprite->reef.y = fish->pos.y;
                sprite->redraw = 1;
                Sprite_UpdateRect(sprite);
                sprite->fish = fish;
                sprite->slot = slot;
                fish->sprite = sprite;
            } else
                Fish_Remove(slot);
        } else if (fish->sprite == NULL)
            fish->sprite = (Sprite far *)0xffff;
        slot = fish->next;
        fish = &g_fish[slot];
    }
}

/* 11:097b */
void far Sprite_Update(Sprite far *which)
{
    Sprite far *sprite;
    Fish far *fish;
    RECT view;
    int dy;
    int dx;
    long state;
    int anim;
    int toLeft;
    int toRight;

    sprite = which;
    fish = sprite->fish;
    view = g_gridRects[g_gridX][g_gridY];
    if (fish != NULL) {
        state = fish->state & -0x190001;
        anim = sprite->anim;
        dx = fish->pos.x - sprite->reef.x;
        dy = fish->pos.y - sprite->reef.y;
        if (!(sprite->state & 128) && state & 128)
            anim = Sprite_StartSpecial(fish, sprite, state);
        else if (sprite->state & 128 && !(state & 128)) {
            anim = Sprite_EndSpecial(fish, sprite, state);
        }
        if (state & 0x60000)
            anim = 4;
        if (anim < 4 && anim != 1) {
            if ((((toLeft = fish->pos.x - sprite->reef.x) < 0 && sprite->flip == 0 && abs(toLeft) < 100) ||
                ((toRight = fish->pos.x - sprite->reef.x) > 0 && sprite->flip != 0 && abs(toRight) < 100)) &&
                Sprite_MustTurn(fish, sprite, state) != 0) {
                anim = 1;
                if (sprite->slot == 0)
                    Sound_Play(308);
            } else {
                if (abs(dy) >= abs(dx) && (dx != 0 || dy != 0)) {
                    if (dy < 0)
                        anim = 2;
                    else
                        anim = 3;
                } else
                    anim = 0;
                switch (sprite->anim) {
                case 2:
                case 3:
                    if (anim == 0 && Time_Ticks60() < sprite->holdUntil)
                        anim = sprite->anim;
                    break;
                case 0:
                    if ((anim == 2 || anim == 3) && Time_Ticks60() < sprite->holdUntil)
                        anim = sprite->anim;
                    break;
                }
            }
        }
        if (anim == 1) {
            fish->pos.x = sprite->reef.x;
            dx = 0;
            Fish_UpdateScreen(which->slot);
        }
    } else {
        anim = sprite->anim;
        dx = dy = 0;
    }
    if (sprite->anim == 1) {
        if (Sprite_Animate(g_stage, sprite) == 0) {
            Sprite_ShiftTurned(sprite, fish);
            dx = dy = 0;
            sprite->reef.x = fish->pos.x;
            sprite->reef.y = fish->pos.y;
            Fish_UpdateScreen(sprite->slot);
            Sprite_SetAnim(g_stage, sprite, 0);
        }
    } else if (sprite->anim == 4) {
        if (Sprite_Animate(g_stage, sprite) == 0) {
            if (sprite->slot == 0)
                Sound_Play(306);
            fish->state |= 0x80000;
            anim = 0;
            if (sprite->slot == 0 && g_biteResult != 0)
                g_biteResult += 100;
            else {
            }
            if (sprite->species == 6) {
                Sprite_ShiftTurned(sprite, fish);
                dx = dy = 0;
                sprite->reef.x = fish->pos.x;
                sprite->reef.y = fish->pos.y;
                Fish_UpdateScreen(sprite->slot);
            }
            Sprite_SetAnim(g_stage, sprite, 0);
        }
    } else if (sprite->anim >= 5 && sprite->anim == anim) {
        if (Sprite_Animate(g_stage, sprite) == 0) {
            anim = Sprite_NextSpecial(fish, sprite, state);
            Sprite_SetAnim(g_stage, sprite, anim);
        }
    } else if (sprite->anim == anim) {
        if (Sprite_Animate(g_stage, sprite) == 0)
            Sprite_SetAnim(g_stage, sprite, anim);
    } else {
        sprite->holdUntil = Time_Ticks60() + 30;
        Sprite_SetAnim(g_stage, sprite, anim);
    }
    Sprite_MoveBy(g_stage, sprite, dx, dy);
    sprite->reef.x += dx;
    sprite->reef.y += dy;
    if (dx != 0 || dy != 0)
        Fish_UpdateScreen(sprite->slot);
    if (g_unset_45e2 != 0 && state & 256 && Rect_IsHidden(&sprite->cur.rect) != 0)
        ;
    sprite->state = state;
}

/* 11:0e30 */
int far Sprite_MustTurn(Fish far *fish, Sprite far *sprite, long state)
{
    POINT inReef;
    POINT at;
    int w;
    int x;
    int turn;

    w = sprite->width;
    x = sprite->cur.pos.x;
    if (state & 0x6001c) {
        inReef = g_fish[fish->other].pos;
        Grid_ToScreen(&inReef, &at);
        turn = at.x < x || x + w < at.x;
    } else {
        inReef = fish->target;
        Grid_ToScreen(&inReef, &at);
        turn = at.x < x || x + w < at.x;
    }
    return turn;
}

/* 11:0ee3 */
void far Sprite_SquirtInk(Sprite far *sprite)
{
    POINT at;
    Sprite far *ink;

    if (sprite->flip != 0) {
        at.x = sprite->cur.pos.x + sprite->cur.box.right - 44;
        at.y = sprite->cur.pos.y - 24;
    } else {
        at.x = sprite->cur.pos.x - 126;
        at.y = sprite->cur.pos.y - 24;
    }
    if ((ink = Sprite_New(g_stage, 87, at, sprite->flip, 1, 1)) != NULL) {
        Sprite_SetAnim(g_stage, ink, 0);
        ink->once = 1;
        ink->fish = NULL;
        Sound_Play(313);
    }
}

/* 11:0f80 */
int far Sprite_StartSpecial(Fish far *fish, Sprite far *sprite, long state)
{
    int anim;
    /* the compiler's temporary for a switch is at switch_temp_6 */

    switch (sprite->species) {
    case 20:
        if (g_ownSpecial == 6)
            Sprite_SquirtInk(sprite);
        break;
    case 6:
        Sprite_SquirtInk(sprite);
        break;
    case 59:
        if (sprite->slot == 0)
            Sound_Play(314);
        sprite->cellOffset = 8;
        sprite->offsetUntil = (int)Time_Ticks60() + 60;
        anim = 0;
        break;
    case 42:
        anim = 5;
        if (sprite->slot == 0)
            Sound_Play(312);
        break;
    case 45:
    case 49:
        anim = 7;
        Sound_Play(309);
        break;
    case 7:
        anim = 7;
        Sound_Play(317);
        break;
    case 60:
        if (sprite->slot == 0)
            Sound_Play(307);
        break;
    case 71:
        anim = 7;
        if (sprite->slot == 0)
            Sound_Play(307);
        break;
    case 3:
        Sound_Play(319);
        break;
    default:
        if (*sprite->anims > 5)
            anim = 5;
        else
            anim = 0;
        break;
    }
    return anim;
}

/* 11:10bd */
int far Sprite_EndSpecial(Fish far *fish, Sprite far *sprite, long state)
{
    int anim;
    /* the compiler's temporary for a switch is at switch_temp_6 */

    switch (sprite->species) {
    case 42:
        break;
    case 7:
    case 45:
    case 71:
        anim = 5;
        break;
    default:
        anim = 0;
        break;
    }
    return anim;
}

/* 11:1118 */
int far Sprite_NextSpecial(Fish far *fish, Sprite far *sprite, long state)
{
    int anim;

    switch (sprite->species) {
    case 7:
    case 45:
    case 71:
        if (sprite->anim == 7) {
            L_1147:
            anim = 6;
        } else {
            if (sprite->anim == 6 && sprite->state & 128)
                goto L_1147;
            anim = 0;
        }
        break;
    default:
        anim = 0;
        break;
    }
    return anim;
}

/* 11:117d */
void far Sprite_ShiftTurned(Sprite far *sprite, Fish far *fish)
{
    int w;
    int centre;

    w = sprite->width;
    centre = sprite->centreX;
    if (sprite->flip != 0)
        fish->pos.x -= w - (w - centre << 1);
    else
        fish->pos.x += w - (w - centre << 1);
}

/* 11:11d2 */
void far Grid_Init(void)
{
    int x;
    int y;
    int n;
    RECT far *rect;

    n = 0;
    for (y = 0; y < 3; y++) {
        for (x = 0; x < 3; x++) {
            rect = &g_gridRects[x][y];
            g_gridScreens[x][y] = n;
            n++;
            rect->left = x << 9;
            rect->right = x + 1 << 9;
            rect->top = y * 320;
            rect->bottom = (y + 1) * 320;
        }
    }
}

/* 11:1267 */
int far Grid_HasFish(POINT far *at, int slot)
{
    if (at->x > 3 || at->y > 3)
        return 0;
    return g_gridScreens[at->x][at->y] == g_fish[slot].screen;
}

/* 11:12be */
int far Fish_Touches(int slot, int other)
{
    Sprite far *sprite;
    Sprite far *otherSprite;
    POINT at;
    Fish far *fish;
    RECT view;
    RECT rect;
    int touches;

    view = g_gridRects[g_gridX][g_gridY];
    touches = 0;
    if (g_fish[slot].state & 8) {
        L_1307:
        touches = 1;
    } else {
        if (slot == 0)
            goto L_1307;
        if (slot == -1)
            slot = 0;
    }
    if (touches == 0) {
        fish = &g_fish[slot];
        sprite = fish->sprite;
        otherSprite = g_fish[other].sprite;
        if (sprite != NULL && otherSprite != NULL && otherSprite != 0xffff) {
            at.x = fish->pos.x - view.left;
            at.y = fish->pos.y - view.top;
            rect = otherSprite->cur.rect;
            InflateRect(&rect, 2, 2);
            touches = PtInRect(&rect, at);
        } else
            touches = Reef_Distance(g_fish[slot].pos, g_fish[other].pos) < 25;
    }
    return touches;
}

/* 11:1411 */
void far Grid_ToScreen(POINT far *from, POINT far *to)
{
    RECT view;

    view = g_gridRects[g_gridX][g_gridY];
    to->x = from->x - view.left;
    to->y = from->y - view.top;
}

/* 11:1466 */
int far Sponge_At(POINT far *at, int far *slot)
{
    int i;
    int found;
    RECT rect;

    found = -1;
    if (g_spongeImage == NULL)
        return 0;
    for (i = 0; i < g_spongeCount; i++) {
        rect.top = g_spongeRects[i].top;
        rect.left = g_spongeRects[i].left;
        rect.bottom = g_spongeRects[i].bottom;
        rect.right = g_spongeRects[i].right;
        if (PtInRect(&rect, *at) != 0) {
            found = i;
            break;
        }
    }
    if (found >= 0) {
        *slot = g_spongeSlot[found];
        return 1;
    } else
        return 0;
}
