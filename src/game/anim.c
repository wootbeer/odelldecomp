#include "odell.h"


/* 8:1418 */
void Sprite_SetAnim(Stage *stage, Sprite *sprite, i16 anim)
{
    if (*sprite->anims <= anim)
        anim = ANIM_SWIM;
    sprite->anim = anim;
    sprite->step = sprite->anims[anim];
    sprite->endStep = sprite->anims[anim + 1];
    Sprite_SetCell(stage, sprite, sprite->anims[sprite->step]);
    Sprite_SetTime(sprite);
}

/* 8:149e */
i16 Sprite_Animate(Stage *stage, Sprite *which)
{
    Sprite *sprite;

    sprite = which;
    if (Time_Ticks60() < sprite->nextStep)
        return 1;
    sprite->step++;
    if (sprite->step < sprite->endStep) {
        Sprite_SetCell(stage, sprite, sprite->anims[sprite->step]);
        Sprite_SetTime(sprite);
        return 1;
    }
    if (sprite->once != 0) {
        Sprite_Delete(stage, sprite, 0);
        sprite->deleted = 1;
        return 1;
    }
    return 0;
}

/* 8:153d */
void Sprite_SetTime(Sprite *sprite)
{
    i16 least;
    i16 most;
    i16 *times;
    i32 range;
    i32 extra;
    i16 entry;
    i16 species;

    entry = sprite->anim << 1;
    species = sprite->species;
    times = g_animTimes + species * 18 + entry;
    least = *times;
    times++;
    most = *times;
    if (entry == 2)
        extra = species == SP_OWN_FISH ? (i32)((u16)(500 - g_ownAgility) / 50) : (i32)((least >> 1) * (-1));
    else {
        range = most - least + 1;
        extra = (i32)rand() % range;
    }
    sprite->nextStep = Time_Ticks60() + extra + (i32)least;
}

/* 8:1605 */
Sprite *Sprite_New(Stage *stage, i16 species, POINT at, i16 flip, i16 unused, i16 last)
{
    Sprite *sprite;

    if (species < 0 || species > SPRITE_KINDS) {
        L_161e:
        return 0;
    }
    SpriteRes_Load(species);
    if (g_spriteRes[species].image == NULL)
        goto L_161e;
    (g_spriteRes[species].used)++;
    sprite = Stage_Add(stage, NULL, last);
    if (sprite != NULL) {
        sprite->image = g_spriteRes[species].image;
        sprite->anims = g_spriteRes[species].frames;
        sprite->cur.shown = 1;
        sprite->cur.pos = at;
        SetRect(&sprite->cur.box, 0, 0, 0, 0);
        sprite->flip = flip;
        sprite->species = species;
        Sprite_SetCell(stage, sprite, 0);
        sprite->centreX = g_centres[species].x;
        sprite->centreY = g_centres[species].y;
        sprite->width = Img_CellWidth(sprite->image, 0);
        Sprite_Show(sprite);
    }
    return sprite;
}

/* 8:175a */
void Sprite_SetCell(Stage *stage, Sprite *which, i16 cell)
{
    Sprite *sprite;
    i16 species;

    sprite = which;
    species = sprite->species;
    if (cell < 0) {
        cell &= CELL_NUMBER;
        sprite->flip = !sprite->flip;
    }
    if (sprite->cellOffset != 0) {
        cell += sprite->cellOffset;
        if (Time_Ticks60() == (i32)sprite->offsetUntil)
            sprite->cellOffset = 0;
    }
    sprite->image = g_spriteRes[species].image;
    Img_GetRect(sprite->image, cell, &sprite->cur.box.left);
    Img_GetOrigin(sprite->image, cell, &sprite->cur.dx);
    Sprite_UpdateRect(sprite);
    sprite->cur.cell = cell;
    sprite->redraw = 1;
}

/* 8:1837 */
void Sprite_Delete(Stage *stage, Sprite *sprite, i16 now)
{
    i16 species;

    species = sprite->species;
    if (species < 0 || species > SPRITE_KINDS)
        return;
    if (g_spriteRes[sprite->species].used > 0 && sprite->deleted == 0)
        g_spriteRes[sprite->species].used--;
    if (g_spriteRes[sprite->species].used == 0)
        SpriteRes_Free(sprite->species);
    if (now != 0)
        Stage_Remove(stage, sprite);
    else {
        sprite->cur.shown = 0;
        sprite->deleted = 1;
        sprite->redraw = 1;
    }
}

/* 8:18e5 */
void Sprites_Init(void)
{
    i16 i;
    i16 found;

    for (i = 0; i < SPRITES; i++)
        g_sprites[i].used = 0;
    g_spriteResMem = GlobalAlloc(GMEM_FIXED, 95 * sizeof(SpriteRes));
    g_spriteRes = GlobalLock(g_spriteResMem);
    found = FindResource(g_dataRes, MAKEINTRESOURCE(RC_ANIM_TIMES), RT_RCDATA);
    g_animTimesRes = LoadResource(g_dataRes, found);
    g_animTimes = LockResource(g_animTimesRes);
    found = FindResource(g_dataRes, MAKEINTRESOURCE(RC_CENTRES), RT_RCDATA);
    g_centresRes = LoadResource(g_dataRes, found);
    g_centres = LockResource(g_centresRes);
    for (i = 0; i < SPRITE_KINDS; i++) {
        g_spriteRes[i].used = 0;
        g_spriteRes[i].count = 0;
        g_spriteRes[i].image = NULL;
        g_spriteRes[i].unused = 0;
    }
}

/* 8:19ee */
void Sprites_Free(void)
{
    GlobalUnlock(g_spriteResMem);
    GlobalFree(g_spriteResMem);
    GlobalUnlock(g_animTimesRes);
    GlobalUnlock(g_centresRes);
    FreeResource(g_animTimesRes);
    FreeResource(g_centresRes);
}

/* 8:1a32 */
i16 SpriteRes_Load(i16 species)
{
    i16 ok;

    ok = 0;
    if (species == SP_OWN_FISH)
        g_spriteRes[species].own = 1;
    else
        g_spriteRes[species].own = 0;
    if (species == SP_OWN_FISH) {
        SpriteRes_SetOwnCentre();
        if (g_spriteRes[species].image == NULL) {
            g_spriteRes[species].image = g_ownImage;
            g_spriteRes[species].frames = (i16 *)g_ownFrames;
        }
        return 1;
    }
    if (g_spriteRes[species].image != NULL)
        ok = 1;
    if (ok == 0) {
        g_spriteRes[species].image = NULL;
        g_spriteRes[species].res = LoadResource(g_dataRes, FindResource(g_dataRes,
            MAKEINTRESOURCE(species + RC_ANIMS), RT_RCDATA));
        if (g_spriteRes[species].res != 0) {
            g_spriteRes[species].frames = LockResource(g_spriteRes[species].res);
            g_spriteRes[species].image = Res_Lock(g_fishRes, MAKEINTRESOURCE(species + IMG_SPECIES), "IMAGE");
            if (g_spriteRes[species].image == NULL) {
                GlobalUnlock(g_spriteRes[species].res);
                FreeResource(g_spriteRes[species].res);
            } else {
                g_spriteRes[species].count = g_spriteRes[species].image->count;
                ok = 1;
            }
        }
    }
    return ok;
}

/* 8:1c19 */
void SpriteRes_Free(u16 species)
{
    if (g_spriteRes[species].image != NULL) {
        if (species != SP_OWN_FISH) {
            Res_Free(g_spriteRes[species].image);
            GlobalUnlock(g_spriteRes[species].res);
            FreeResource(g_spriteRes[species].res);
        }
        g_spriteRes[species].image = NULL;
        g_spriteRes[species].frames = NULL;
    }
}

/* 8:1cd8 */
void SpriteRes_SetOwnCentre(void)
{
    g_centres[SP_OWN_FISH].x = (Img_CellWidth(g_ownImage, 0) >> 2) * 3;
    g_centres[SP_OWN_FISH].y = Img_CellHeight(g_ownImage, 0) >> 1;
}
