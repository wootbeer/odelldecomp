#include "ODELL.H"

/* 11:1500 */
int far Sprite_Draw(Dib far *dib, Sprite far *sprite)
{
    ImgFrame far *f;
    char huge *src;
    unsigned char far *dst;
    int row;
    int h;
    int w;
    int srcX;
    int srcY;
    int x;
    int y;

    f = &sprite->image->frame[sprite->cur.cell];
    src = (char huge *)sprite->image + f->bits;
    w = f->w;
    h = f->h;
    x = sprite->cur.rect.left;
    y = sprite->cur.rect.top;
    if (y >= SCREEN_H || y + h < 0 || (long)x >= dib->bmi.biWidth || x + w < 0) {
        return 0;
    }
    srcY = 0;
    srcX = 0;
    if (x < 0) {
        w += x;
        if (w < 0)
            return 0;
        if (sprite->flip == 0)
            srcX -= x;
        x = 0;
    }
    if ((long)x > dib->bmi.biWidth)
        return 0;
    if ((long)(x + w) > dib->bmi.biWidth) {
        if (sprite->flip != 0)
            srcX = srcX + (w - (LOWORD(dib->bmi.biWidth) - x));
        w = LOWORD(dib->bmi.biWidth) - x;
    }
    if (y < 0) {
        h += y;
        if (h < 0)
            h = 0;
        srcY -= y;
        y = 0;
    }
    if (y > SCREEN_H) {
        y = 319;
        h = 0;
    }
    if (y + h > SCREEN_H)
        h = SCREEN_H - y;
    row = LOWORD(dib->bmi.biHeight) - y - h;
    dst = dib->bits;
    if (w > 0 && h > 0) {
        if (sprite->flip != 0)
            Blit_DrawFlipped(src, srcX, srcY, dst, x, row, f->pitch, dib->bmi.biWidth, w, h, 0);
        else
            Blit_Draw(src, srcX, srcY, dst, x, row, f->pitch, dib->bmi.biWidth, w, h, 0);
    } else
        return 0;
    return 1;
}
