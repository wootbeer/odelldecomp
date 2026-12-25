#include "odell.h"

Stage *g_stage = NULL;
i16 g_targetCount = 0;
char g_unused_47a4[2];

/* 11:0000 */
i16 Rect_IsHidden(RECT *rect)
{
    return 0;
}

/* 11:0012 */
void Stage_Click(POINT *at)
{
    Sprite *sprite;
    i16 found;
    i16 done;
    RECT rect;

    done = 0;
    if (reef_wide) {
        if (at->x < -reef_side || at->x >= SCREEN_W + reef_side || at->y < 0 || at->y >= SCREEN_H)
            return;
        sprite = Reef_SpriteAt(Reef_Point(*at), g_mode == MODE_PAUSED ? 5 : 10, g_mode == MODE_PAUSED);
        if (g_mode == MODE_PAUSED) {
            if (sprite != NULL)
                Info_ShowAt(at, sprite->slot);
            else if (Sponge_At(at, &found) != 0)
                Info_ShowSponge(at);
            else
                Info_ShowAt(at, -1);
        } else if (sprite != NULL)
            Player_Attack(sprite->slot);
        else if (Sponge_At(at, &found) != 0 && found >= 0)
            Player_Attack(found);
        else if ((found = Painted_At(at)) > -1) {
            found = Painted_Kind(found);
            *at = Reef_Point(*at);
            Player_AttackPainted(at, found);
        }
        return;
    }
    if (PtInRect(&g_stage->rect, *at) != 0) {
        if (g_mode == MODE_PAUSED) {
            sprite = g_stage->last;
            while (sprite != NULL && done == 0) {
                rect = sprite->cur.rect;
                InflateRect(&rect, 5, 5);
                if (PtInRect(&rect, *at) != 0 && sprite->species != SP_GRASS) {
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
void Sponge_Load(i16 screen)
{
    i16 res;
    void *count;
    Fish *fish;
    Fish *player;
    RECT rect;
    RECT view;
    POINT at;
    i16 i;
    i16 found;
    i16 slot;
    i16 sponges;
    i16 n;

    player = g_fish;
    sponges = 0;
    if (screen < 0 || screen > 8)
        return;
    g_spongeImage = Res_Lock(g_imgRes, MAKEINTRESOURCE(screen + IMG_SPONGES), "IMAGE");
    if (g_spongeImage != NULL) {
        res = LoadResource(g_dataRes, FindResource(g_dataRes, MAKEINTRESOURCE(screen + RC_SPONGE_SLOTS), RT_RCDATA));
        count = LockResource(res);
        g_spongeCount = *(i16 *)count;
        GlobalUnlock(res);
        FreeResource(res);
        g_spongeRectsRes = LoadResource(g_dataRes, FindResource(g_dataRes, MAKEINTRESOURCE(screen + RC_SPONGE_RECTS),
            RT_RCDATA));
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
            if (fish->species == SP_SPONGE) {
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
        } while (slot != NONE);
        for (n = 0; n < sponges; n++)
            Sponge_Draw(n, 0);
    }
}

/* 11:0441 */
void Sponge_Free(void)
{
    i16 i;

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
void Sponge_Draw(i16 n, i16 show)
{
    RECT rect;
    POINT at;
    i16 energy;
    i16 before;
    i16 dc;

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
    if (g_fish[g_spongeSlot[n]].state & STATE_DEAD)
        energy = 0;
    if (energy > 6666)
        g_spongeStage[n] = 0;
    else if (energy > 3333)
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
void Stage_DropSprites(void)
{
    Sprite *sprite;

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
void Stage_StartAnims(void)
{
    Sprite *sprite;

    sprite = g_stage->first;
    while (sprite != NULL) {
        if (sprite->fish != NULL) {
            if ((void *)sprite->fish->sprite == g_fish)
                Sprite_SetAnim(g_stage, sprite, g_playerAnim);
            else
                Sprite_SetAnim(g_stage, sprite, ANIM_SWIM);
        }
        sprite = sprite->next;
    }
}

/* a creature gets its sprite: out of Stage_AddFish */
static void Fish_AddSprite(i16 n)
{
    Fish *f = &g_fish[n];
    RECT screen = g_gridRects[g_gridX][g_gridY];
    POINT at;
    Sprite *s;
    i16 left;

    at.x = f->pos.x - screen.left;
    at.y = f->pos.y - screen.top;
    s = Sprite_New(g_stage, f->species, at, 0, 1, Species_Get(f->species)->movement == MOVE_SWIMS);
    if (s == NULL) {
        Fish_Remove(n);
        return;
    }
    left = f->pos.x <= f->last.x;
    if (abs(f->pos.x - f->last.x) > 100)
        left = !left;
    if (f == g_fish)
        left = g_playerFlip;
    if (left != 0) {
        s->flip = 1;
        s->cur.pos.x = at.x - (s->width - s->centreX);
    } else {
        s->flip = 0;
        s->cur.pos.x = at.x - s->centreX;
    }
    s->cur.pos.y -= s->centreY;
    s->reef.x = f->pos.x;
    s->reef.y = f->pos.y;
    s->redraw = 1;
    Sprite_UpdateRect(s);
    s->fish = f;
    s->slot = n;
    f->sprite = s;
}

/* Stage_AddFish for the whole reef: every creature, and none taken away for want of room */
void Reef_AddSprites(void)
{
    i16 i;

    for (i = 0; i < CREATURES; i++) {
        if (g_fish[i].sprite != NULL || g_fish[i].state & STATE_DEAD)
            continue;
        switch (g_fish[i].species) {
        case 30:
        case 77:
        case 78:
        case 80:
            g_fish[i].sprite = (Sprite *)NOT_SHOWN;
            break;
        default:
            Fish_AddSprite(i);
        }
    }
}

/* 11:06ef */
void Stage_AddFish(void)
{
    Fish *fish;
    Fish *player;
    u16 slot;
    i16 add;
    i16 added;

    if (reef_wide) {
        Reef_AddSprites();
        return;
    }
    player = g_fish;
    added = 0;
    slot = g_firstOnScreen[player->screen];
    fish = &g_fish[slot];
    while (slot <= CREATURES) {
        switch (fish->species) {
        case SP_SPONGE:
        case SP_ALGAE:
        case SP_GRASS:
        case SP_CORAL:
            add = 0;
            break;
        default:
            add = fish->sprite == NULL && fish->state != STATE_DEAD;
        }
        if (add != 0) {
            added++;
            if (added > 10) {
                i16 before;
                
                before = fish->prev;
                Fish_MakeRoom(slot);
                fish = &g_fish[before];
                slot = before;
                added = -1000;
                add = 0;
            }
        }
        if (add != 0) {
            Fish_AddSprite(slot);
        } else if (fish->sprite == NULL)
            fish->sprite = (Sprite *)NOT_SHOWN;
        slot = fish->next;
        fish = &g_fish[slot];
    }
}

/* 11:097b */
void Sprite_Update(Sprite *which)
{
    Sprite *sprite;
    Fish *fish;
    RECT view;
    i16 dy;
    i16 dx;
    i32 state;
    i16 anim;
    i16 toLeft;
    i16 toRight;

    sprite = which;
    fish = sprite->fish;
    view = g_gridRects[g_gridX][g_gridY];
    if (fish != NULL) {
        state = fish->state & (~(STATE_NEVER_SET | STATE_BITTEN | STATE_PLAYER));
        anim = sprite->anim;
        dx = fish->pos.x - sprite->reef.x;
        dy = fish->pos.y - sprite->reef.y;
        if (!(sprite->state & STATE_SPECIAL) && state & STATE_SPECIAL)
            anim = Sprite_StartSpecial(fish, sprite, state);
        else if (sprite->state & STATE_SPECIAL && !(state & STATE_SPECIAL)) {
            anim = Sprite_EndSpecial(fish, sprite, state);
        }
        if (state & (STATE_EATING | STATE_BITING))
            anim = ANIM_BITE;
        if (anim < ANIM_BITE && anim != ANIM_TURN) {
            if ((((toLeft = fish->pos.x - sprite->reef.x) < 0 && sprite->flip == 0 && abs(toLeft) < 100) ||
                ((toRight = fish->pos.x - sprite->reef.x) > 0 && sprite->flip != 0 && abs(toRight) < 100)) &&
                Sprite_MustTurn(fish, sprite, state) != 0) {
                anim = ANIM_TURN;
                if (sprite->slot == 0)
                    Sound_Play(SOUND_TURN);
            } else {
                if (abs(dy) >= abs(dx) && (dx != 0 || dy != 0)) {
                    if (dy < 0)
                        anim = ANIM_UP;
                    else
                        anim = ANIM_DOWN;
                } else
                    anim = ANIM_SWIM;
                switch (sprite->anim) {
                case ANIM_UP:
                case ANIM_DOWN:
                    if (anim == ANIM_SWIM && Time_Ticks60() < sprite->holdUntil)
                        anim = sprite->anim;
                    break;
                case ANIM_SWIM:
                    if ((anim == ANIM_UP || anim == ANIM_DOWN) && Time_Ticks60() < sprite->holdUntil)
                        anim = sprite->anim;
                    break;
                }
            }
        }
        if (anim == ANIM_TURN) {
            fish->pos.x = sprite->reef.x;
            dx = 0;
            Fish_UpdateScreen(which->slot);
        }
    } else {
        anim = sprite->anim;
        dx = dy = 0;
    }
    if (sprite->anim == ANIM_TURN) {
        if (Sprite_Animate(g_stage, sprite) == 0) {
            Sprite_ShiftTurned(sprite, fish);
            dx = dy = 0;
            sprite->reef.x = fish->pos.x;
            sprite->reef.y = fish->pos.y;
            Fish_UpdateScreen(sprite->slot);
            Sprite_SetAnim(g_stage, sprite, ANIM_SWIM);
        }
    } else if (sprite->anim == ANIM_BITE) {
        if (Sprite_Animate(g_stage, sprite) == 0) {
            if (sprite->slot == 0)
                Sound_Play(SOUND_BITE);
            fish->state |= STATE_BITTEN;
            anim = ANIM_SWIM;
            if (sprite->slot == 0 && g_biteResult != 0)
                g_biteResult += BITE_TO_SHOW;
            else {
            }
            if (sprite->species == SP_CUTTLEFISH) {
                Sprite_ShiftTurned(sprite, fish);
                dx = dy = 0;
                sprite->reef.x = fish->pos.x;
                sprite->reef.y = fish->pos.y;
                Fish_UpdateScreen(sprite->slot);
            }
            Sprite_SetAnim(g_stage, sprite, ANIM_SWIM);
        }
    } else if (sprite->anim >= ANIM_SPECIAL && sprite->anim == anim) {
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
    if (g_unset_45e2 != 0 && state & STATE_HIDDEN && Rect_IsHidden(&sprite->cur.rect) != 0)
        ;
    sprite->state = state;
}

/* 11:0e30 */
i16 Sprite_MustTurn(Fish *fish, Sprite *sprite, i32 state)
{
    POINT inReef;
    POINT at;
    i16 w;
    i16 x;
    i16 turn;

    w = sprite->width;
    x = sprite->cur.pos.x;
    if (state & (STATE_PURSUING | STATE_PAINTED | STATE_ATTACKING | STATE_EATING | STATE_BITING)) {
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
void Sprite_SquirtInk(Sprite *sprite)
{
    POINT at;
    Sprite *ink;

    if (sprite->flip != 0) {
        at.x = sprite->cur.pos.x + sprite->cur.box.right - 44;
        at.y = sprite->cur.pos.y - 24;
    } else {
        at.x = sprite->cur.pos.x - 126;
        at.y = sprite->cur.pos.y - 24;
    }
    if ((ink = Sprite_New(g_stage, SPRITE_INK, at, sprite->flip, 1, 1)) != NULL) {
        Sprite_SetAnim(g_stage, ink, ANIM_SWIM);
        ink->once = 1;
        ink->fish = NULL;
        Sound_Play(SOUND_INK);
    }
}

/* 11:0f80 */
i16 Sprite_StartSpecial(Fish *fish, Sprite *sprite, i32 state)
{
    i16 anim;
    /* the compiler's temporary for a switch is at switch_temp_6 */

    switch (sprite->species) {
    case SP_OWN_FISH:
        if (g_ownSpecial == SPECIAL_INK)
            Sprite_SquirtInk(sprite);
        break;
    case SP_CUTTLEFISH:
        Sprite_SquirtInk(sprite);
        break;
    case SP_FLASHLIGHTFISH:
        if (sprite->slot == 0)
            Sound_Play(SOUND_LIGHT);
        sprite->cellOffset = 8;
        sprite->offsetUntil = (i16)Time_Ticks60() + 60;
        anim = ANIM_SWIM;
        break;
    case SP_PAINTED_FROGFISH:
        anim = ANIM_SPECIAL;
        if (sprite->slot == 0)
            Sound_Play(SOUND_LURE);
        break;
    case SP_GIANT_CLAM:
    case SP_SHRIMP:
        anim = ANIM_SPECIAL_START;
        Sound_Play(SOUND_SNAP);
        break;
    case SP_BLACKSPOTTED_PUFFER:
        anim = ANIM_SPECIAL_START;
        Sound_Play(SOUND_PUFF);
        break;
    case SP_LONGSNOUT_FLATHEAD:
        if (sprite->slot == 0)
            Sound_Play(SOUND_DIG_IN);
        break;
    case SP_PRAWN_GOBY:
        anim = ANIM_SPECIAL_START;
        if (sprite->slot == 0)
            Sound_Play(SOUND_DIG_IN);
        break;
    case SP_SHORT_TAIL_ELECTRIC_RAY:
        Sound_Play(SOUND_ELECTRIC);
        break;
    default:
        if (*sprite->anims > ANIM_SPECIAL)
            anim = ANIM_SPECIAL;
        else
            anim = ANIM_SWIM;
        break;
    }
    return anim;
}

/* 11:10bd */
i16 Sprite_EndSpecial(Fish *fish, Sprite *sprite, i32 state)
{
    i16 anim;
    /* the compiler's temporary for a switch is at switch_temp_6 */

    switch (sprite->species) {
    case SP_PAINTED_FROGFISH:
        break;
    case SP_BLACKSPOTTED_PUFFER:
    case SP_GIANT_CLAM:
    case SP_PRAWN_GOBY:
        anim = ANIM_SPECIAL;
        break;
    default:
        anim = ANIM_SWIM;
        break;
    }
    return anim;
}

/* 11:1118 */
i16 Sprite_NextSpecial(Fish *fish, Sprite *sprite, i32 state)
{
    i16 anim;

    switch (sprite->species) {
    case SP_BLACKSPOTTED_PUFFER:
    case SP_GIANT_CLAM:
    case SP_PRAWN_GOBY:
        if (sprite->anim == ANIM_SPECIAL_START) {
            L_1147:
            anim = ANIM_SPECIAL_ON;
        } else {
            if (sprite->anim == ANIM_SPECIAL_ON && sprite->state & STATE_SPECIAL)
                goto L_1147;
            anim = ANIM_SWIM;
        }
        break;
    default:
        anim = ANIM_SWIM;
        break;
    }
    return anim;
}

/* 11:117d */
void Sprite_ShiftTurned(Sprite *sprite, Fish *fish)
{
    i16 w;
    i16 centre;

    w = sprite->width;
    centre = sprite->centreX;
    if (sprite->flip != 0)
        fish->pos.x -= w - (w - centre << 1);
    else
        fish->pos.x += w - (w - centre << 1);
}

/* 11:11d2 */
void Grid_Init(void)
{
    i16 x;
    i16 y;
    i16 n;
    RECT *rect;

    n = 0;
    for (y = 0; y < 3; y++) {
        for (x = 0; x < 3; x++) {
            rect = &g_gridRects[x][y];
            g_gridScreens[x][y] = n;
            n++;
            rect->left = x << 9;
            rect->right = x + 1 << 9;
            rect->top = y * SCREEN_H;
            rect->bottom = (y + 1) * SCREEN_H;
        }
    }
}

/* 11:1267 */
i16 Grid_HasFish(POINT *at, i16 slot)
{
    if (at->x > 3 || at->y > 3)
        return 0;
    return g_gridScreens[at->x][at->y] == g_fish[slot].screen;
}

/* 11:12be */
i16 Fish_Touches(i16 slot, i16 other)
{
    Sprite *sprite;
    Sprite *otherSprite;
    POINT at;
    Fish *fish;
    RECT view;
    RECT rect;
    i16 touches;

    view = g_gridRects[g_gridX][g_gridY];
    touches = 0;
    if (g_fish[slot].state & STATE_PAINTED) {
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
        if (sprite != NULL && otherSprite != NULL && otherSprite != (Sprite *)NOT_SHOWN) {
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
void Grid_ToScreen(POINT *from, POINT *to)
{
    RECT view;

    view = g_gridRects[g_gridX][g_gridY];
    to->x = from->x - view.left;
    to->y = from->y - view.top;
}

/* 11:1466 */
i16 Sponge_At(POINT *at, i16 *slot)
{
    i16 i;
    i16 found;
    RECT rect;

    found = -1;
    if (reef_wide)
        return Reef_SpongeAt(Reef_Point(*at), slot);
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
