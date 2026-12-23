#include "ODELL.H"

long g_drainedAt = 0;
int g_healthWarned = 0;
int g_moveX = 0;
int g_moveY = 0;
POINT g_mouse;
int g_playerFlip;
int g_playerAnim;
char g_unused_1566[8];

/* 8:0000 */
void far Player_Move(Fish far *fish, Sprite far *sprite)
{
    Species far *sp;
    RECT window;
    int signY;
    int signX;
    RECT body;
    RECT view = { 0, 0, 0, 0 };
    long energy;
    int speed;
    int energyLeft;
    char text[200];

    sp = Species_Get(g_fish->species);
    if (g_gridX < 3 && g_gridY < 3)
        view = g_gridRects[g_gridX][g_gridY];
    GetWindowRect(g_hwnd, &window);
    GetCursorPos(&g_mouse);
    g_mouse.x -= window.left;
    g_mouse.y += -window.top - GetSystemMetrics(4) - GetSystemMetrics(6) - GetSystemMetrics(15);
    if (fish->state & 32)
        Sound_Play(310);
    if (sprite != NULL && fish->state & 0x100000) {
        energy = fish->energy;
        if (energy < 0x7d0)
            energy = 0x7d0;
        if (fish->energy > 0x2710)
            energy = fish->energy = 0x2710;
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
                if (energy < 0xbb8)
                    speed = (speed << 1) / 3;
            } else {
                speed = (unsigned)sp->speed >> 1;
                if (energy < 0xbb8)
                    speed = (unsigned)sp->speed / 3;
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
            if (sprite->anim != 1) {
                fish->pos.y += signY;
                fish->pos.x += signX;
                Fish_UpdateScreen(0);
            }
        }
        if (Time_Ticks60() - g_drainedAt > 5) {
            energy = (g_moveX / 2 + g_moveY / 3) * 3;
            if (g_ownFish != 0) {
                speed = (500 - g_ownEndurance) / 25;
                if (speed < 1)
                    speed = 1;
            } else
                speed = sp->endurance << 1;
            if ((long)speed > energy)
                energy = speed;
            fish->energy -= energy + 5;
            if (fish->health > 0x1edc)
                g_healthWarned = 0;
            else if (fish->health < 0xa6a && g_healthWarned == 0) {
                g_healthWarned = 1;
                lstrcpy(&text, "Your health is getting low! Better find a cleaner fish!");
                MessageBox(g_hwnd, &text, "Alert!", 0);
            }
            energyLeft = LOWORD(fish->energy);
            if (energyLeft > 0x2328)
                fish->health -= 10;
            else if (energyLeft > 0x1770)
                energyLeft -= 15;
            else if (energyLeft > 0xbb8)
                fish->health -= 20;
            else
                fish->health -= 25;
            g_drainedAt = Time_Ticks60();
        }
    }
}

/* 8:0438 */
void far Player_Attack(int slot)
{
    if (!(g_fish->state & 0x100000))
        return;
    if (g_fish[slot].state & 0x400)
        return;
    g_fish->state = 4;
    g_fish->other = slot;
    if (Fish_CanCatch(0, slot) != 0)
        g_fish[slot].state = 0x200000;
}

/* 8:04a4 */
void far Player_AttackPainted(POINT far *at, int kind)
{
    Fish far *fish;

    fish = g_fish;
    if (kind == 22)
        return;
    {
        fish->target.x = at->x;
        fish->target.y = at->y;
        fish->state = 12;
        if (kind <= 18) {
        fish->other = 108;
        return;
    }
    {
            switch (kind) {
            case 19:
                fish->other = 97;
                return;
            case 20:
                fish->other = 103;
                return;
            case 21:
                fish->other = 70;
                return;
            case 24:
            case 25:
            case 26:
                fish->other = 108;
                return;
            }
        }
    }
}

/* 8:0544 */
void far Player_UseSpecial(void)
{
    Fish far *fish;

    fish = g_fish;
    if (fish->state & 0x60010)
        return;
    {
        if (fish->state & 128)
            fish->state = 0x100000;
        else {
            fish->state = 0x100080;
            if (g_ownFish != 0 && g_ownSpecial == 11)
                Sound_Play(318);
        }
    }
}

/* 8:05a7 */
int far Fish_InInk(int slot, int other)
{
    Sprite far *sprite;
    Sprite far *ink;

    sprite = g_fish[other].sprite;
    if (sprite == 0xffff)
        return 0;
    if (sprite != NULL) {
        ink = g_stage->first;
        while (ink != NULL) {
            if (ink->species == 87 && ink->cur.rect.left <= sprite->cur.rect.right &&
                sprite->cur.rect.left <= ink->cur.rect.right && ink->cur.rect.top <= sprite->cur.rect.bottom &&
                sprite->cur.rect.top <= ink->cur.rect.bottom)
                return 1;
            ink = ink->next;
        }
    } else
        return Reef_Distance(g_fish[slot].pos, g_fish[other].pos) <= 100;
}

/* 8:0688 */
void far Player_CheckHiding(Stage far *stage, Sprite far *sprite)
{
    int count;
    int i;
    RECT coral;
    RECT common;
    RECT body;
    int covered;
    int size;

    body = sprite->cur.rect;
    g_fish->state &= -257;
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
                g_fish->state |= 256;
                return;
            }
        }
    }
}
