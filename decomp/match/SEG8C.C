#include "ODELL.H"

unsigned g_spriteResMem;
unsigned g_centresRes;
POINT far *g_centres;
unsigned g_animTimesRes;
Sprite g_sprites[75];
SpriteRes far *g_spriteRes;
int far *g_animTimes;

/* 8:1418 */
void far Sprite_SetAnim(Stage far *stage, Sprite far *sprite, int anim)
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
int far Sprite_Animate(Stage far *stage, Sprite far *which)
{
    Sprite far *sprite;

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
void far Sprite_SetTime(Sprite far *sprite)
{
    int least;
    int most;
    int far *times;
    long range;
    long extra;
    int entry;
    int species;

    entry = sprite->anim << 1;
    species = sprite->species;
    times = g_animTimes + species * 18 + entry;
    least = *times;
    times++;
    most = *times;
    if (entry == 2)
        extra = species == SP_OWN_FISH ? (long)((unsigned)(500 - g_ownAgility) / 50) : (long)((least >> 1) * (-1));
    else {
        range = most - least + 1;
        extra = (long)rand() % range;
    }
    sprite->nextStep = Time_Ticks60() + extra + (long)least;
}

/* 8:1605 */
Sprite far * far Sprite_New(Stage far *stage, int species, POINT at, int flip, int unused, int last)
{
    Sprite far *sprite;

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
void far Sprite_SetCell(Stage far *stage, Sprite far *which, int cell)
{
    Sprite far *sprite;
    int species;

    sprite = which;
    species = sprite->species;
    if (cell < 0) {
        cell &= CELL_NUMBER;
        sprite->flip = !sprite->flip;
    }
    if (sprite->cellOffset != 0) {
        cell += sprite->cellOffset;
        if (Time_Ticks60() == (long)sprite->offsetUntil)
            sprite->cellOffset = 0;
    }
    sprite->image = g_spriteRes[species].image;
    Img_GetRect(sprite->image, cell, &sprite->cur.box);
    Img_GetOrigin(sprite->image, cell, &sprite->cur.dx);
    Sprite_UpdateRect(sprite);
    sprite->cur.cell = cell;
    sprite->redraw = 1;
}

/* 8:1837 */
void far Sprite_Delete(Stage far *stage, Sprite far *sprite, int now)
{
    int species;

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
void far Sprites_Init(void)
{
    int i;
    int found;

    for (i = 0; i < SPRITES; i++)
        g_sprites[i].used = 0;
    g_spriteResMem = GlobalAlloc(GMEM_FIXED, 1710);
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
void far Sprites_Free(void)
{
    GlobalUnlock(g_spriteResMem);
    GlobalFree(g_spriteResMem);
    GlobalUnlock(g_animTimesRes);
    GlobalUnlock(g_centresRes);
    FreeResource(g_animTimesRes);
    FreeResource(g_centresRes);
}

/* 8:1a32 */
int far SpriteRes_Load(int species)
{
    int ok;

    ok = 0;
    if (species == SP_OWN_FISH)
        g_spriteRes[species].own = 1;
    else
        g_spriteRes[species].own = 0;
    if (species == SP_OWN_FISH) {
        SpriteRes_SetOwnCentre();
        if (g_spriteRes[species].image == NULL) {
            g_spriteRes[species].image = g_ownImage;
            g_spriteRes[species].frames = (int far *)g_ownFrames;
        }
        return 1;
    }
    if (g_spriteRes[species].image != NULL)
        ok = 1;
    if (ok == 0) {
        g_spriteRes[species].image = NULL;
        g_spriteRes[species].res = LoadResource(g_dataRes, FindResource(g_dataRes,
            (LPSTR)(unsigned)(species + RC_ANIMS), RT_RCDATA));
        if (g_spriteRes[species].res != 0) {
            g_spriteRes[species].frames = LockResource(g_spriteRes[species].res);
            g_spriteRes[species].image = Res_Lock(g_fishRes, (LPSTR)(unsigned)(species + IMG_SPECIES), "IMAGE");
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
void far SpriteRes_Free(unsigned species)
{
    void far *unused;

    unused = MAKELONG(0, species);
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
void far SpriteRes_SetOwnCentre(void)
{
    g_centres[SP_OWN_FISH].x = (Img_CellWidth(g_ownImage, 0) >> 2) * 3;
    g_centres[SP_OWN_FISH].y = Img_CellHeight(g_ownImage, 0) >> 1;
}
