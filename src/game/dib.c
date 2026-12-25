#include "odell.h"


/* 2:0c96 */
void *Res_Lock(u16 inst, char *id, char *type)
{
    i16 found;
    i16 res;

    found = FindResource(inst, id, type);
    if (found != 0) {
        res = LoadResource(inst, found);
        if (res != 0)
            return LockResource(res);
    }
    return 0;
}

/* 2:0ce2 */
void Res_Free(void *p)
{
    GlobalUnlock(GlobalHandle(p));
    FreeResource(GlobalHandle(p));
}

/* 2:0d0e */
i16 Img_CellHeight(Image *img, i16 cell)
{
    ImgFrame *f;

    f = &img[0].frame[cell & CELL_NUMBER];
    return f->height;
}

/* The index may have its top bit set, for a mirrored frame: in 16 bits, a frame being 24 bytes, it fell away. */

/* 2:0d40 */
i16 Img_CellWidth(Image *img, i16 cell)
{
    ImgFrame *f;

    f = &img[0].frame[cell & CELL_NUMBER];
    return f->width;
}

/* 2:0d73 */
void Img_GetOrigin(Image *img, i16 cell, i16 *origin)
{
    ImgFrame *f;

    f = &img[0].frame[cell & CELL_NUMBER];
    *origin = f->x;
    origin[1] = f->y;
}

/* 2:0db8 */
void Img_GetRect(Image *img, i16 cell, i16 *rect)
{
    ImgFrame *f;

    f = &img[0].frame[cell & CELL_NUMBER];
    rect[1] = f->top;
    rect[3] = f->h;
    *rect = f->left;
    rect[2] = f->w;
}

/* 2:0e19 */
i16 Img_Draw(Dib *dib, Image *img, i16 cell, i16 srcX, i16 srcY, i16 w, i16 h, i16 x, i16 y, i16 clear, i16 flip)
{
    ImgFrame *f;
    char *src;
    u8 *dst;
    u16 row;

    if (srcX < 0 || srcX > SCREEN_W || srcY < 0 || srcY > WINDOW_H)
        return 0;
    f = &img[0].frame[cell];
    src = (char *)img + f->bits;
    if (flip != 0)
        x = x + (f->width - (f->w + f->x));
    else
        x += f->x;
    y += f->y;
    if (w == 0)
        w = f->w;
    if (h == 0)
        h = f->h;
    if (f->h < h + srcY)
        h = f->h - srcY;
    if (f->w < w + srcX)
        w = f->w - srcX;
    if ((i32)y >= dib->bmi.biHeight || y + h < 0 || (i32)x >= dib->bmi.biWidth || x + w < 0)
        return -1;
    if (x < 0) {
        w += x;
        x = 0;
    }
    if ((i32)(x + w) > dib->bmi.biWidth)
        w = LOWORD(dib->bmi.biWidth) - x;
    if (y < 0) {
        h += y;
        y = 0;
    }
    if ((i32)(y + h) > dib->bmi.biHeight)
        h = LOWORD(dib->bmi.biHeight) - y;
    row = (i16)dib->bmi.biHeight - (y + h);
    dst = dib->bits;
    if (w > 0 && h > 0) {
        if (clear >= 0) {
            if (flip != 0)
                Blit_DrawFlipped(src, srcX, srcY, dst, x, (i32)row, f->pitch, dib->bmi.biWidth, w, h, clear);
            else
                Blit_Draw(src, srcX, srcY, dst, x, (i32)row, f->pitch, dib->bmi.biWidth, w, h, clear);
        } else
            Blit_Copy(src, srcX, srcY, dst, x, (i32)row, f->pitch, dib->bmi.biWidth, w, h);
    }
    return 1;
}

/* 2:10cd */
i16 Img_DrawOnImage(Image *onto, i16 ontoCell, Image *img, i16 cell, i16 srcX, i16 srcY, i16 w, i16 h, i16 x, i16 y,
    i16 clear, i16 flip)
{
    ImgFrame *f;
    ImgFrame *ontoF;
    char *src;
    char *dst;

    f = &img[0].frame[cell];
    src = (char *)img + f->bits;
    ontoF = &onto[0].frame[ontoCell & CELL_NUMBER];
    dst = (char *)((char *)onto + ontoF->bits) + 4;
    x += f->x;
    y += f->y;
    if (w == 0)
        w = f->w;
    if (h == 0)
        h = f->h;
    if (f->h < h + srcY)
        h = f->h - srcY;
    if (f->w < w + srcX)
        w = f->w - srcX;
    if (ontoF->h <= y || y + h < 0 || ontoF->w <= x || x + w < 0)
        return -1;
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (ontoF->w < x + w)
        w = ontoF->w - x;
    if (y < 0) {
        h += y;
        y = 0;
    }
    if (ontoF->h < y + h)
        h = ontoF->h - y;
    if (w > 0 && h > 0)
        Blit_DrawDown(src, srcX, srcY, dst, x, y, (i32)f->pitch, (i32)ontoF->pitch, w, h, clear);
    return 1;
}

/* The port's: the paintings of the title and the Reef Rulers are a pixel short at the right and at the bottom. In
 * Windows 3.1 the window's frame hid that; here it would show what was there before. */
static void Dib_FillEdge(Dib *dib)
{
    i16 y;

    if (dib != g_screenDib || (g_mode != MODE_TITLE && g_mode != MODE_RULERS))
        return;
    for (y = 0; y < WINDOW_H; y++)
        dib->bits[y * SCREEN_W + 511] = dib->bits[y * SCREEN_W + 510];
    memcpy(dib->bits, dib->bits + SCREEN_W, SCREEN_W);        /* the lowest row is the first */
}

/* 2:12a3 */
i16 Dib_Show(u16 dc, Dib *dib, i16 srcX, i16 srcY, i16 x, i16 y, i16 w, i16 h)
{
    i16 lines;
    i16 part;
    i16 rows;
    i16 height;

    Dib_FillEdge(dib);
    height = LOWORD(dib->bmi.biHeight);
    SelectPalette(dc, g_palette, 0);
    RealizePalette(dc);
    if (w == 0)
        w = LOWORD(dib->bmi.biWidth);
    if (h == 0)
        h = LOWORD(dib->bmi.biHeight);
    if (LOWORD(dib->bmi.biWidth) != SCREEN_W)
        lines = StretchDIBits(dc, x, y, w, h, srcX, height - srcY - h, w, h, dib->bits, &dib->bmi, DIB_PAL_COLORS,
            SRCCOPY);
    else {
        y += h;
        srcY = LOWORD(dib->bmi.biHeight) - srcY - h + 4;
        part = srcY >> 7;
        srcY %= 128;
        for (; srcY + h > 128; part++) {
            rows = 128 - srcY;
            y -= rows;
            dib->bmi.biHeight = 128;
            lines = StretchDIBits(dc, x, y, w, rows, srcX, srcY, w, rows, (u8 *)dib + part * 0x10000, &dib->bmi,
                DIB_PAL_COLORS, SRCCOPY);
            h -= rows;
            srcY = 0;
        }
        dib->bmi.biHeight = srcY + h;
        if (h != 0)
            lines = StretchDIBits(dc, x, y - h, w, h, srcX, srcY, w, h, (u8 *)dib + part * 0x10000, &dib->bmi,
                DIB_PAL_COLORS, SRCCOPY);
        dib->bmi.biHeight = height;
    }
    return 0;
}

/* 2:14b8 */
i16 Dib_CreateDC(Dib *dib)
{
    return CreateDC("DIB", NULL, NULL, &dib->bmi);
}

/* 2:14e1 */
Dib *Dib_Create(i16 w, i16 h)
{
    i16 mem;
    Dib *dib;
    i16 i;

    mem = GlobalAlloc(GMEM_ZEROINIT, (i32)h * ((i32)(u16)(w + 3 & -4)) + 2052);
    if (mem != 0) {
        dib = GlobalLock(mem);
        dib->handle = mem;
        dib->bmi.biSize = sizeof(BITMAPINFOHEADER);
        dib->bmi.biPlanes = 1;
        dib->bmi.biBitCount = 8;
        dib->bmi.biCompression = 0;
        dib->bmi.biSizeImage = 0;
        dib->bmi.biXPelsPerMeter = 2835;
        dib->bmi.biYPelsPerMeter = 2835;
        dib->bmi.biClrUsed = 0;
        dib->bmi.biClrImportant = 0;
        dib->bmi.biWidth = (i32)(u16)(w + 3 & -4);
        dib->bmi.biHeight = h;
        for (i = 0; i < 256; i++)
            ((i16 *)dib->colors)[i] = i;
    } else
        return 0;
    return dib;
}

/* 2:15e2 */
void Dib_Free(Dib *dib)
{
    i16 mem;

    mem = dib->handle;
    GlobalUnlock(mem);
    GlobalFree(mem);
}
