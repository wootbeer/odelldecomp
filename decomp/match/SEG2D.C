#include "ODELL.H"

int g_selectorStep = 8;

/* 2:0c96 */
void far * far Res_Lock(unsigned inst, char far *id, char far *type)
{
    int found;
    int res;

    found = FindResource(inst, id, type);
    if (found != 0) {
        res = LoadResource(inst, found);
        if (res != 0)
            return LockResource(res);
    }
    return 0;
}

/* 2:0ce2 */
void far Res_Free(void far *p)
{
    GlobalUnlock(HIWORD(p) - 1);
    FreeResource(HIWORD(p) - 1);
}

/* 2:0d0e */
int far Img_CellHeight(Image far *img, int cell)
{
    ImgFrame far *f;

    f = &img[0].frame[cell];
    return f->height;
}

/* 2:0d40 */
int far Img_CellWidth(Image far *img, int cell)
{
    ImgFrame far *f;

    f = &img[0].frame[cell];
    return f->width;
}

/* 2:0d73 */
void far Img_GetOrigin(Image far *img, int cell, int far *origin)
{
    ImgFrame far *f;

    f = &img[0].frame[cell];
    *origin = f->x;
    origin[1] = f->y;
}

/* 2:0db8 */
void far Img_GetRect(Image far *img, int cell, int far *rect)
{
    ImgFrame far *f;

    f = &img[0].frame[cell];
    rect[1] = f->top;
    rect[3] = f->h;
    *rect = f->left;
    rect[2] = f->w;
}

/* 2:0e19 */
int far Img_Draw(Dib far *dib, Image far *img, int cell, int srcX, int srcY, int w, int h, int x, int y, int clear,
    int flip)
{
    ImgFrame far *f;
    char far *src;
    unsigned char far *dst;
    unsigned row;

    if (srcX < 0 || srcX > 512 || srcY < 0 || srcY > 342)
        return;
    f = &img[0].frame[cell];
    src = (char huge *)img + f->bits;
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
    if ((long)y >= dib->bmi.biHeight || y + h < 0 || (long)x >= dib->bmi.biWidth || x + w < 0)
        return -1;
    if (x < 0) {
        w += x;
        x = 0;
    }
    if ((long)(x + w) > dib->bmi.biWidth)
        w = LOWORD(dib->bmi.biWidth) - x;
    if (y < 0) {
        h += y;
        y = 0;
    }
    if ((long)(y + h) > dib->bmi.biHeight)
        h = LOWORD(dib->bmi.biHeight) - y;
    row = (int)dib->bmi.biHeight - (y + h);
    dst = dib->bits;
    if (w > 0 && h > 0) {
        if (clear >= 0) {
            if (flip != 0)
                Blit_DrawFlipped(src, srcX, srcY, dst, x, (long)row, f->pitch, dib->bmi.biWidth, w, h, clear);
            else
                Blit_Draw(src, srcX, srcY, dst, x, (long)row, f->pitch, dib->bmi.biWidth, w, h, clear);
        } else
            Blit_Copy(src, srcX, srcY, dst, x, (long)row, f->pitch, dib->bmi.biWidth, w, h);
    }
    return 1;
}

/* 2:10cd */
int far Img_DrawOnImage(Image far *onto, int ontoCell, Image far *img, int cell, int srcX, int srcY, int w, int h,
    int x, int y, int clear, int flip)
{
    ImgFrame far *f;
    ImgFrame far *ontoF;
    char far *src;
    char far *dst;

    f = &img[0].frame[cell];
    src = (char huge *)img + f->bits;
    ontoF = &onto[0].frame[ontoCell];
    dst = (char huge *)((char huge *)onto + ontoF->bits) + 4;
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
        Blit_DrawDown(src, srcX, srcY, dst, x, y, (long)f->pitch, (long)ontoF->pitch, w, h, clear);
    return 1;
}

/* 2:12a3 */
int far Dib_Show(unsigned dc, Dib far *dib, int srcX, int srcY, int x, int y, int w, int h)
{
    int lines;
    int part;
    int rows;
    int height;

    height = LOWORD(dib->bmi.biHeight);
    SelectPalette(dc, g_palette, 0);
    RealizePalette(dc);
    if (w == 0)
        w = LOWORD(dib->bmi.biWidth);
    if (h == 0)
        h = LOWORD(dib->bmi.biHeight);
    if (LOWORD(dib->bmi.biWidth) != 512)
        lines = StretchDIBits(dc, x, y, w, h, srcX, height - srcY - h, w, h, dib->bits, &dib->bmi, 1, 0xcc0020);
    else {
        y += h;
        srcY = LOWORD(dib->bmi.biHeight) - srcY - h + 4;
        part = srcY >> 7;
        srcY %= 128;
        for (; srcY + h > 128; part++) {
            rows = 128 - srcY;
            y -= rows;
            dib->bmi.biHeight = 128;
            lines = StretchDIBits(dc, x, y, w, rows, srcX, srcY, w, rows, MAKELONG(0,
                HIWORD(dib->bits) + part * g_selectorStep), &dib->bmi, 1, 0xcc0020);
            h -= rows;
            srcY = 0;
        }
        dib->bmi.biHeight = srcY + h;
        if (h != 0)
            lines = StretchDIBits(dc, x, y - h, w, h, srcX, srcY, w, h, MAKELONG(0,
                HIWORD(dib->bits) + part * g_selectorStep), &dib->bmi, 1, 0xcc0020);
        dib->bmi.biHeight = height;
    }
    return 0;
}

/* 2:14b8 */
int far Dib_CreateDC(Dib far *dib)
{
    return CreateDC("DIB", NULL, NULL, &dib->bmi);
}

/* 2:14e1 */
Dib far * far Dib_Create(int w, int h)
{
    int mem;
    void far *dib;
    int i;

    mem = GlobalAlloc(64, (long)h * ((long)(unsigned)(w + 3 & -4)) + 0x804);
    if (mem != 0) {
        dib = GlobalLock(mem);
        *(int far *)((char far *)dib + 982) = mem;
        *(long far *)((char far *)dib + 984) = 40;
        *(int far *)((char far *)dib + 996) = 1;
        *(int far *)((char far *)dib + 998) = 8;
        *(long far *)((char far *)dib + 1000) = 0;
        *(long far *)((char far *)dib + 1004) = 0;
        *(long far *)((char far *)dib + 1008) = 0xb13;
        *(long far *)((char far *)dib + 1012) = 0xb13;
        *(long far *)((char far *)dib + 1016) = 0;
        *(long far *)((char far *)dib + 1020) = 0;
        *(long far *)((char far *)dib + 988) = (long)(unsigned)(w + 3 & -4);
        *(long far *)((char far *)dib + 992) = h;
        for (i = 0; i < 256; i++)
            *(int far *)((char far *)dib + 1024 + i * 2) = i;
    } else
        return 0;
    return dib;
}

/* 2:15e2 */
void far Dib_Free(Dib far *dib)
{
    int mem;

    mem = dib->handle;
    GlobalUnlock(mem);
    GlobalFree(mem);
}
