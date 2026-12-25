#include "odell.h"

i32 g_drainedAt = 0;
i16 g_healthWarned = 0;
i16 g_moveX = 0;
i16 g_moveY = 0;
char g_unused_1566[8];

/* 8:0000 */
void Player_Move(Fish *fish, Sprite *sprite)
{
    Species *sp;
    RECT window;
    i16 signY;
    i16 signX;
    RECT body;
    RECT view = { 0, 0, 0, 0 };
    i32 energy;
    i16 speed;
    i16 energyLeft;
    char text[200];
    float steer_x, steer_y;
    int steered;                /* g_mouse is a place in the reef already */

    sp = Species_Get(g_fish->species);
    if (g_gridX < 3 && g_gridY < 3)
        view = g_gridRects[g_gridX][g_gridY];
    GetWindowRect(g_hwnd, &window);
    GetCursorPos(&g_mouse);
    g_mouse.x -= window.left;
    g_mouse.y += -window.top - GetSystemMetrics(SM_CYCAPTION) - GetSystemMetrics(SM_CYBORDER) -
        GetSystemMetrics(SM_CYMENU);
    steered = port_steer(&steer_x, &steer_y);
    if (steered) {
        g_mouse.x = fish->pos.x + (i16)(steer_x * 300);
        g_mouse.y = fish->pos.y + (i16)(steer_y * 300);
    } else if (reef_wide) {
        Reef_Pointer(&g_mouse);
        steered = 1;
    }
    if (fish->state & STATE_BEING_CLEANED)
        Sound_Play(SOUND_CLEANED);
    if (sprite != NULL && fish->state & STATE_PLAYER) {
        energy = fish->energy;
        if (energy < 2000)
            energy = 2000;
        if (fish->energy > FULL_ENERGY)
            energy = fish->energy = FULL_ENERGY;
        if (!steered) {
            if (g_mouse.x < 5)
                g_mouse.x -= 100;
            else if (g_mouse.x > 507)
                g_mouse.x += 100;
            if (g_mouse.y < 5)
                g_mouse.y -= 100;
            else if (g_mouse.y > 315)
                g_mouse.y += 100;
            g_mouse.x += view.left;
            g_mouse.y += view.top;
        }
        body = sprite->cur.box;
        OffsetRect(&body, sprite->cur.pos.x, sprite->cur.pos.y);
        body.right = body.left + sprite->width;
        OffsetRect(&body, view.left, view.top);
        InflateRect(&body, 5, 5);
        if (PtInRect(&body, g_mouse) == 0) {
            if (g_mouse.x > body.left && g_mouse.x < body.right) {
                fish->target.y = g_mouse.y;
                g_mouse.x = fish->pos.x;
            } else {
                fish->target.x = g_mouse.x;
                fish->target.y = g_mouse.y;
            }
            Fish_UpdateScreen(0);
            g_moveX = g_mouse.x - fish->pos.x;
            g_moveY = g_mouse.y - fish->pos.y;
            signX = g_moveX < 0 ? -1 : 1;
            signY = g_moveY < 0 ? -1 : 1;
            if (g_ownFish != 0) {
                speed = g_ownSpeed / 15 + 15;
                if (energy < 3000)
                    speed = (speed << 1) / 3;
            } else {
                speed = (u16)sp->speed >> 1;
                if (energy < 3000)
                    speed = (u16)sp->speed / 3;
            }
            g_moveX = g_moveX < 0 ? -g_moveX : g_moveX;
            g_moveX = g_moveX / 4;
            if (g_moveX > speed)
                g_moveX = speed;
            g_moveY = g_moveY < 0 ? -g_moveY : g_moveY;
            g_moveY = g_moveY / 4;
            if (g_moveY > speed)
                g_moveY = speed;
            signX *= g_moveX;
            signY *= g_moveY;
            if (sprite->anim != ANIM_TURN) {
                fish->pos.y += signY;
                fish->pos.x += signX;
                Fish_UpdateScreen(0);
            }
        }
        if (Time_Ticks60() - g_drainedAt > 5) {
            energy = (g_moveX / 2 + g_moveY / 3) * 3;
            if (g_ownFish != 0) {
                speed = (u16)(500 - g_ownEndurance) / 25;
                if (speed < 1)
                    speed = 1;
            } else
                speed = sp->endurance << 1;
            if ((i32)speed > energy)
                energy = speed;
            fish->energy -= energy + 5;
            if (fish->health > 7900)
                g_healthWarned = 0;
            else if (fish->health < 2666 && g_healthWarned == 0) {
                g_healthWarned = 1;
                lstrcpy(text, "Your health is getting low! Better find a cleaner fish!");
                MessageBox(g_hwnd, text, "Alert!", MB_OK);
            }
            energyLeft = LOWORD(fish->energy);
            if (energyLeft > 9000)
                fish->health -= 10;
            else if (energyLeft > 6000)
                energyLeft -= 15;
            else if (energyLeft > 3000)
                fish->health -= 20;
            else
                fish->health -= 25;
            g_drainedAt = Time_Ticks60();
        }
    }
}

/* 8:0438 */
void Player_Attack(i16 slot)
{
    if (!(g_fish->state & STATE_PLAYER))
        return;
    if (g_fish[slot].state & STATE_DEAD)
        return;
    g_fish->state = STATE_PURSUING;
    g_fish->other = slot;
    if (Fish_CanCatch(0, slot) != 0)
        g_fish[slot].state = STATE_CAUGHT;
}

/* 8:04a4 */
void Player_AttackPainted(POINT *at, i16 kind)
{
    Fish *fish;

    fish = g_fish;
    if (kind == PAINTED_CAVE)
        return;
    {
        fish->target.x = at->x;
        fish->target.y = at->y;
        fish->state = STATE_PURSUING | STATE_PAINTED;
        if (kind <= PAINTED_LAST_CORAL) {
        fish->other = SLOT_CORAL;
        return;
    }
    {
            switch (kind) {
            case PAINTED_ALGAE:
                fish->other = SLOT_ALGAE;
                return;
            case PAINTED_GRASS:
                fish->other = SLOT_GRASS;
                return;
            case PAINTED_SPONGE:
                fish->other = SLOT_SPONGE;
                return;
            case PAINTED_MIXED:
            case PAINTED_SEA_PEN:
            case PAINTED_ZOOANTHIDS:
                fish->other = SLOT_CORAL;
                return;
            }
        }
    }
}

/* 8:0544 */
void Player_UseSpecial(void)
{
    Fish *fish;

    fish = g_fish;
    if (fish->state & (STATE_ATTACKING | STATE_EATING | STATE_BITING))
        return;
    {
        if (fish->state & STATE_SPECIAL)
            fish->state = STATE_PLAYER;
        else {
            fish->state = STATE_SPECIAL | STATE_PLAYER;
            if (g_ownFish != 0 && g_ownSpecial == SPECIAL_SONIC)
                Sound_Play(SOUND_SONIC);
        }
    }
}

/* 8:05a7 */
i16 Fish_InInk(i16 slot, i16 other)
{
    Sprite *sprite;
    Sprite *ink;

    sprite = g_fish[other].sprite;
    if (sprite == (Sprite *)NOT_SHOWN)
        return 0;
    if (sprite != NULL) {
        ink = g_stage->first;
        while (ink != NULL) {
            if (ink->species == SPRITE_INK && ink->cur.rect.left <= sprite->cur.rect.right &&
                sprite->cur.rect.left <= ink->cur.rect.right && ink->cur.rect.top <= sprite->cur.rect.bottom &&
                sprite->cur.rect.top <= ink->cur.rect.bottom)
                return 1;
            ink = ink->next;
        }
    } else
        return Reef_Distance(g_fish[slot].pos, g_fish[other].pos) <= 100;
    return 0;                           /* the original has none: AX is the end of the list, 0 */
}

/* 8:0688 */
void Player_CheckHiding(Stage *stage, Sprite *sprite)
{
    i16 count;
    i16 i;
    RECT coral;
    RECT common;
    RECT body;
    i16 covered;
    i16 size;

    body = sprite->cur.rect;
    g_fish->state &= ~STATE_HIDDEN;
    count = stage->corals;
    for (i = 0; i < count; i++) {
        coral.top = stage[0].coralRect[i].top;
        coral.left = stage[0].coralRect[i].left;
        coral.bottom = stage[0].coralRect[i].bottom;
        coral.right = stage[0].coralRect[i].right;
        IntersectRect(&common, &sprite->cur.rect, &coral);
        if ((covered = (common.right - common.left) * (common.bottom - common.top)) != 0) {
            if (sprite->cur.rect.bottom > coral.bottom)
                break;
            size = (body.right - body.left) * (body.bottom - body.top);
            if (size / 2 < covered && g_fish->last.x == g_fish->pos.x && g_fish->last.y == g_fish->pos.y) {
                g_fish->state |= STATE_HIDDEN;
                return;
            }
        }
    }
}
