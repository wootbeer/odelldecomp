#include "ODELL.H"

Sprite far *g_gone[75];
RECT g_drawn[75];
int g_spriteCount;

/* 9:0000 */
int far Stage_Init(Stage far *stage, RECT far *rect)
{
    stage->ready = 1;
    stage->window = *rect;
    stage->rect = *rect;
    stage->rect.top += -rect->top;
    stage->rect.left += -rect->left;
    stage->rect.bottom += -rect->top;
    stage->rect.right += -rect->left;
    stage->first = NULL;
    stage->last = NULL;
    stage->corals = 0;
    return 0;
}

/* 9:00a1 */
int far Stage_ReturnOne(void)
{
    return 1;
}

/* 9:00b4 */
void far Stage_Nothing(void)
{
}

/* 9:00c2 */
void far Stage_Draw(Stage far *stage, Dib far *dib, Dib far *backdrop, unsigned dc, int whole, RECT far *area)
{
    Sprite far *sprite;
    Sprite far *other;
    int i;
    int j;
    int drawn = 0;
    RECT rect;
    RECT part;
    RECT screen = { 0, 0, 511, 319 };
    int gone = 0;

    if (g_needsPaint != 0)
        g_needsPaint = 0;
    else if (stage->ready != 0) {
        if (area != NULL)
            Img_Draw(dib, backdrop, 0, area->left, area->top, area->right - area->left, area->bottom - area->top,
                area->left, area->top, -1, 0);
        sprite = stage->first;
        while (sprite != NULL) {
            if (whole != 0)
                sprite->redraw = 1;
            if (sprite->redraw != 0) {
                if (sprite->old.shown != 0) {
                    RECT unused;

                    if (sprite->cur.shown != 0) {
                        rect.top = sprite->old.rect.top < sprite->cur.rect.top ? sprite->old.rect.top
                            : sprite->cur.rect.top;
                        rect.bottom = sprite->old.rect.bottom > sprite->cur.rect.bottom ? sprite->old.rect.bottom
                            : sprite->cur.rect.bottom;
                        rect.left = sprite->old.rect.left < sprite->cur.rect.left ? sprite->old.rect.left
                            : sprite->cur.rect.left;
                        rect.right = sprite->old.rect.right > sprite->cur.rect.right ? sprite->old.rect.right
                            : sprite->cur.rect.right;
                        InflateRect(&rect, 1, 1);
                        IntersectRect(&part, &rect, &screen);
                        Img_Draw(dib, backdrop, 0, part.left, part.top, part.right - part.left,
                            part.bottom - part.top, part.left, part.top, -1, 0);
                        sprite->dirty = part;
                    } else {
                        part = sprite->old.rect;
                        InflateRect(&part, 1, 1);
                        IntersectRect(&part, &part, &screen);
                        sprite->dirty = part;
                        Img_Draw(dib, backdrop, 0, part.left, part.top, part.right - part.left,
                            part.bottom - part.top, part.left, part.top, -1, 0);
                    }
                    g_drawn[drawn++] = part;
                } else if (sprite->cur.shown != 0) {
                    IntersectRect(&sprite->dirty, &sprite->cur.rect, &screen);
                    g_drawn[drawn++] = sprite->dirty;
                }
            } else
                sprite->dirty = sprite->old.rect;
            sprite = sprite->next;
        }
        sprite = stage->first;
        while (sprite != NULL) {
            if (sprite->redraw == 0) {
                other = stage->first;
                while (other != NULL) {
                    if (other->dirty.left <= sprite->dirty.right && sprite->dirty.left <= other->dirty.right &&
                        other->dirty.top <= sprite->dirty.bottom && sprite->dirty.top <= other->dirty.bottom) {
                        sprite->redraw = 1;
                        other = NULL;
                    } else {
                        other = other->next;
                        if (other == sprite)
                            other = other->next;
                    }
                }
            }
            sprite = sprite->next;
        }
        sprite = stage->first;
        while (sprite != NULL) {
            if (sprite->deleted != 0) {
                g_gone[gone] = sprite;
                gone++;
            }
            if (sprite->cur.shown != 0 && sprite->redraw != 0) {
                Sprite_Draw(dib, sprite);
                sprite->redraw = 0;
            }
            sprite->old = sprite->cur;
            sprite = sprite->next;
        }
        if (stage->last != NULL)
            stage->last->next = NULL;
        for (i = 0; i < gone; i++)
            Stage_Remove(stage, g_gone[i]);
        for (i = 0; i < stage->corals; i++) {
            for (j = 0; j < drawn; j++) {
                rect = g_drawn[j];
                InflateRect(&rect, 1, 1);
                if (IntersectRect(&rect, &rect, &stage->coralRect[i]) != 0)
                    Img_Draw(dib, stage->coral[i], 0, rect.left - *(int far *)(&stage->coralRect[i]),
                        rect.top - stage->coralRect[i].top, rect.right - rect.left, rect.bottom - rect.top, rect.left,
                        rect.top, 0, 0);
            }
        }
        if (area != NULL)
            Dib_Show(dc, dib, area->left, area->top, area->left, area->top, area->right - area->left,
                area->bottom - area->top);
        for (i = 0; i < drawn; i++) {
            if (g_drawn[i].bottom != 0)
                Dib_Show(dc, dib, g_drawn[i].left, g_drawn[i].top, g_drawn[i].left, g_drawn[i].top,
                    g_drawn[i].right - g_drawn[i].left, g_drawn[i].bottom - g_drawn[i].top);
        }
    }
}

int g_nextSprite = 0;

/* 9:065b */
void far Stage_Empty(Stage far *stage)
{
    Sprite far *sprite;

    while ((sprite = stage->first) != NULL)
        Sprite_Delete(stage, sprite, 1);
}

/* 9:0695 */
Sprite far * far Sprite_Alloc(void)
{
    Sprite far *sprite;
    int tries;

    tries = 0;
    if (g_spriteCount >= 75) {
        L_06ae:
        return 0;
    }
    for (; ; ) {
        sprite = &g_sprites[g_nextSprite];
        if (sprite->used == 0) {
            sprite->used = 1;
            g_spriteCount++;
            sprite->cur.cell = 0;
            sprite->cur.shown = 0;
            SetRect(&sprite->old.rect, 0, 0, 0, 0);
            sprite->old.shown = 0;
            sprite->image = NULL;
            sprite->redraw = 0;
            sprite->species = 0;
            sprite->fish = NULL;
            sprite->slot = 0;
            sprite->anim = 0;
            sprite->step = 0;
            sprite->endStep = 0;
            sprite->once = 0;
            sprite->flip = 0;
            sprite->remove = 0;
            sprite->deleted = 0;
            sprite->next = NULL;
            sprite->prev = NULL;
            sprite->cellOffset = 0;
            sprite->reef.x = 0;
            sprite->reef.y = 0;
            sprite->state = 0;
            sprite->fish = NULL;
            sprite->slot = 0;
            sprite->holdUntil = 0;
            return sprite;
        }
        g_nextSprite++;
        if (g_nextSprite == 75)
            g_nextSprite = 0;
        tries++;
        if (tries > 76)
            goto L_06ae;
    }
}

/* 9:07c6 */
void far Stage_MoveFirst(Stage far *stage, Sprite far *sprite)
{
    Sprite far *oldFirst;

    if (stage->first != sprite) {
        if (sprite->prev != NULL)
            sprite->prev->next = sprite->next;
        if (sprite->next != NULL)
            sprite->next->prev = sprite->prev;
        if (stage->last == sprite)
            stage->last = sprite->prev;
        sprite->prev = NULL;
        sprite->next = NULL;
        oldFirst = stage->first;
        stage->first = sprite;
        if (oldFirst != NULL) {
            sprite->next = oldFirst;
            oldFirst->prev = sprite;
        } else {
            stage->last = stage->first = sprite;
        }
    }
}

/* 9:08b2 */
Sprite far * far Stage_Add(Stage far *stage, Sprite far *sprite, int last)
{
    Sprite far *neighbour;

    if (sprite == NULL)
        sprite = Sprite_Alloc();
    if (sprite != NULL) {
        if (last != 0) {
            neighbour = stage->last;
            stage->last = sprite;
            if (neighbour != NULL) {
                sprite->prev = neighbour;
                neighbour->next = sprite;
            } else {
                stage->last = stage->first = sprite;
            }
        } else {
            neighbour = stage->first;
            stage->first = sprite;
            if (neighbour != NULL) {
                sprite->next = neighbour;
                neighbour->prev = sprite;
            } else {
                stage->last = stage->first = sprite;
            }
        }
    }
    return sprite;
}

/* 9:0988 */
Sprite far * far Stage_Insert(Stage far *stage, Sprite far *sprite, int place)
{
    Sprite far *after;

    if (sprite != NULL) {
        after = stage->first;
        while (place-- != 0 && after != NULL)
            after = after->next;
        if (after == NULL)
            return Stage_Add(stage, sprite, 1);
        if (sprite == NULL)
            sprite = Sprite_Alloc();
        if (sprite != NULL) {
            sprite->prev = after->prev;
            sprite->next = after;
            after->prev = sprite;
            if (stage->first == after)
                stage->first = sprite;
            else
                sprite->prev->next = sprite;
        }
    }
    return sprite;
}

/* 9:0a60 */
void far Stage_Unlink(Stage far *stage, Sprite far *sprite)
{
    if (sprite != NULL) {
        if (stage->first == sprite)
            stage->first = sprite->next;
        if (stage->last == sprite)
            stage->last = sprite->prev;
        if (sprite->prev != NULL)
            sprite->prev->next = sprite->next;
        if (sprite->next != NULL)
            sprite->next->prev = sprite->prev;
        sprite->prev = NULL;
        sprite->next = NULL;
    }
}

/* 9:0b13 */
void far Stage_Remove(Stage far *stage, Sprite far *sprite)
{
    if (sprite != NULL) {
        g_spriteCount--;
        sprite->used = 0;
        Stage_Unlink(stage, sprite);
    }
}

/* 9:0b44 */
void far Sprite_UpdateRect(Sprite far *sprite)
{
    int left;

    if (sprite != NULL) {
        sprite->cur.rect = sprite->cur.box;
        sprite->cur.rect.top += sprite->cur.pos.y + sprite->cur.dy;
        sprite->cur.rect.bottom += sprite->cur.pos.y + sprite->cur.dy;
        if (sprite->flip != 0) {
            left = sprite->width - sprite->cur.dx - sprite->cur.box.right;
            sprite->cur.rect.left += sprite->cur.pos.x + left;
            sprite->cur.rect.right += sprite->cur.pos.x + left;
        } else {
            sprite->cur.rect.left += sprite->cur.pos.x + sprite->cur.dx;
            sprite->cur.rect.right += sprite->cur.pos.x + sprite->cur.dx;
        }
    }
}

/* 9:0bdf */
void far Sprite_MoveBy(Stage far *stage, Sprite far *sprite, int dx, int dy)
{
    if (dx != 0 || dy != 0) {
        sprite->cur.pos.x += dx;
        sprite->cur.pos.y += dy;
        sprite->redraw = 1;
        Sprite_UpdateRect(sprite);
    }
}

/* 9:0c1b */
int far Sprite_MouthTouches(Sprite far *sprite, Sprite far *other, int far *area)
{
    RECT common;
    RECT mouth;

    mouth = sprite->cur.rect;
    if (sprite->flip != 0)
        mouth.right -= (sprite->cur.box.right >> 2) * 3;
    else
        mouth.left += (sprite->cur.box.right >> 2) * 3;
    IntersectRect(&common, &mouth, &other->cur.rect);
    *area = (common.bottom - common.top) * (common.right - common.left);
    return *area != 0;
}

/* 9:0cab */
void far Sprite_Show(void far *sprite)
{
    *(int far *)((char far *)sprite + 2) = 1;
    *(int far *)((char far *)sprite + 78) = 1;
}

/* 9:0cc8 */
void far Sprite_Hide(void far *sprite)
{
    *(int far *)((char far *)sprite + 2) = 0;
    *(int far *)((char far *)sprite + 78) = 1;
}
