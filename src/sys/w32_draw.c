/* w32_draw.c: device contexts, clipping, lines, rectangles, blits, icons and text.
 *
 * A window DC draws into the 8-bit screen buffer, clipped through the owner map; a memory DC
 * into its bitmap. Text uses the faces in font_data.h, which tools/mkfont.py draws.
 */
#include "w32_internal.h"
#include "ne.h"
#include "smooth.h"

typedef struct Target {
    BYTE *pix;
    int stride, height, bottom_up;
    int ox, oy;                /* the DC's origin in the target */
    RECT clip;                 /* in target pixels */
    const BYTE *owner;         /* screen DCs of windows: the owner map */
    BYTE allowed[256];
    int reading;
} Target;

static int target(HDC dc, Target *t)
{
    HWND h;

    memset(t, 0, sizeof *t);
    if (!dc)
        return 0;
    if (!dc->u.dc.hwnd && dc->u.dc.bitmap) {
        HBITMAP b = dc->u.dc.bitmap;
        if (b->u.bmp.bpp != 8 || !b->u.bmp.bits)
            return 0;
        t->pix = b->u.bmp.bits;
        t->stride = (b->u.bmp.width + 3) & ~3;
        t->height = b->u.bmp.height;
        t->bottom_up = 1;
        t->clip.right = b->u.bmp.width;
        t->clip.bottom = b->u.bmp.height;
        return 1;
    }
    if (!w32_screen)
        return 0;
    t->pix = w32_screen;
    t->stride = w32_screen_w;
    t->height = w32_screen_h;
    h = dc->u.dc.hwnd;
    if (!h) {
        t->clip.right = w32_screen_w;
        t->clip.bottom = w32_screen_h;
        return 1;
    }
    if (!w32_IsWindow(h))
        return 0;
    if (dc->u.dc.whole)
        w32_window_rect_buffer(h, &t->clip);
    else
        w32_client_rect_screen(h, &t->clip);
    t->ox = t->clip.left;
    t->oy = t->clip.top;
    if (t->clip.left < 0) t->clip.left = 0;
    if (t->clip.top < 0) t->clip.top = 0;
    if (t->clip.right > w32_screen_w) t->clip.right = w32_screen_w;
    if (t->clip.bottom > w32_screen_h) t->clip.bottom = w32_screen_h;
    t->owner = w32_owner_map();
    w32_dc_slots(dc, t->allowed);
    w32_screen_dirty = 1;
    return 1;
}

static BYTE *at(Target *t, int x, int y)
{
    x += t->ox;
    y += t->oy;
    if (x < t->clip.left || y < t->clip.top || x >= t->clip.right || y >= t->clip.bottom)
        return NULL;
    if (t->owner && !t->allowed[t->owner[(size_t)y * w32_screen_w + x]])
        return NULL;
    if (t->bottom_up)
        y = t->height - 1 - y;
    if (t->pix == w32_screen && !t->reading)
        smooth_clear((size_t)y * t->stride + x, y);
    return t->pix + (size_t)y * t->stride + x;
}

/* the screen buffer and bitmaps hold hardware palette indices */
static BYTE index_of(HDC dc, COLORREF c)
{
    if (!dc->u.dc.hwnd && dc->u.dc.bitmap) {    /* a picture has the game's own colour numbers */
        /* PALETTEINDEX counts in the selected palette. The game selects none here, so it is Windows' default one with
         * 20 colours, and a number past its end gives colour 0: white in the game's pictures */
        if ((c >> 24) == 1)
            return dc->u.dc.palette || (BYTE)c < 20 ? (BYTE)c : 0;
        return w32_nearest_logical(c);
    }
    if ((c >> 24) == 1) /* PALETTEINDEX */
        return w32_palmap[(BYTE)c];
    return w32_nearest(c);
}

/* --- device contexts ----------------------------------------------------------------------- */

HDC w32_new_dc(HWND hwnd)
{
    HDC dc = w32_new(OBJ_DC);

    dc->u.dc.hwnd = hwnd;
    dc->u.dc.text = RGB(0, 0, 0);
    dc->u.dc.bk = RGB(255, 255, 255);
    dc->u.dc.bkmode = OPAQUE;
    dc->u.dc.brush = w32_GetStockObject(WHITE_BRUSH);
    dc->u.dc.pen = w32_GetStockObject(BLACK_PEN);
    if (hwnd && hwnd->u.win.font && w32_is_control_class(hwnd->u.win.cls))
        dc->u.dc.font = hwnd->u.win.font;
    return dc;
}

HDC w32_GetDC(HWND hwnd) { return w32_new_dc(hwnd); }

HDC w32_GetWindowDC(HWND hwnd)
{
    HDC dc = w32_new_dc(hwnd);
    dc->u.dc.whole = 1;
    return dc;
}

int w32_ReleaseDC(HWND hwnd, HDC dc)
{
    (void)hwnd;
    w16_forget(dc);
    free(dc);
    return 1;
}

HDC w32_CreateCompatibleDC(HDC dc)
{
    (void)dc;
    return w32_new_dc(NULL);
}

BOOL w32_DeleteDC(HDC dc)
{
    w16_forget(dc);
    free(dc);
    return TRUE;
}

HGDIOBJ w32_SelectObject(HDC dc, HGDIOBJ o)
{
    HGDIOBJ old = NULL;

    if (!dc || !o)
        return NULL;
    switch (o->type) {
    case OBJ_BITMAP:
        old = dc->u.dc.bitmap;
        dc->u.dc.bitmap = o;
        break;
    case OBJ_BRUSH:
        old = dc->u.dc.brush;
        dc->u.dc.brush = o;
        break;
    case OBJ_PEN:
        old = dc->u.dc.pen;
        dc->u.dc.pen = o;
        break;
    case OBJ_FONT:
        old = dc->u.dc.font;
        dc->u.dc.font = o;
        if (!old)
            old = w32_GetStockObject(SYSTEM_FONT);
        break;
    case OBJ_PALETTE:
        old = dc->u.dc.palette;
        dc->u.dc.palette = o;
        break;
    }
    return old;
}

COLORREF w32_SetBkColor(HDC dc, COLORREF c)
{
    COLORREF old = dc->u.dc.bk;
    dc->u.dc.bk = c;
    return old;
}

int w32_SetMapMode(HDC dc, int mode)
{
    (void)dc;
    (void)mode;
    return MM_TEXT;
}

BOOL w32_GetBrushOrgEx(HDC dc, POINT *p)
{
    (void)dc;
    if (p)
        p->x = p->y = 0;
    return TRUE;
}

BOOL w32_SetBrushOrgEx(HDC dc, int x, int y, POINT *old)
{
    (void)dc, (void)x, (void)y;
    if (old)
        old->x = old->y = 0;
    return TRUE;
}

HPEN w32_CreatePen(int style, int width, COLORREF c)
{
    HPEN p = w32_new(OBJ_PEN);
    p->u.pen.style = style;
    p->u.pen.width = width;
    p->u.pen.colour = c;
    return p;
}

HBRUSH w32_CreatePatternBrush(HBITMAP bmp)
{
    HBRUSH b = w32_new(OBJ_BRUSH);
    b->u.brush.colour = RGB(192, 192, 192);
    b->u.brush.pattern = bmp;
    return b;
}

HFONT w32_CreateFont(int height, int width, int esc, int orient, int weight, DWORD italic,
                     DWORD underline, DWORD strike, DWORD charset, DWORD out, DWORD clip,
                     DWORD quality, DWORD pitch, LPCSTR face)
{
    HFONT f = w32_new(OBJ_FONT);

    (void)width, (void)esc, (void)orient, (void)underline, (void)strike;
    (void)charset, (void)out, (void)clip, (void)quality, (void)pitch, (void)face;
    f->u.font.height = height;
    f->u.font.weight = weight;
    f->u.font.italic = italic != 0;
    return f;
}

/* --- filling ------------------------------------------------------------------------------- */

static void fill_index(HDC dc, const RECT *r, BYTE c)
{
    Target t;
    int x, y;

    if (!target(dc, &t))
        return;
    for (y = r->top; y < r->bottom; y++)
        for (x = r->left; x < r->right; x++) {
            BYTE *p = at(&t, x, y);
            if (p)
                *p = c;
        }
}

void w32_fill(HDC dc, const RECT *r, COLORREF c) { fill_index(dc, r, index_of(dc, c)); }

static void fill_brush(HDC dc, const RECT *r, HBRUSH b, int invert)
{
    Target t;
    int x, y;
    HBITMAP pat;
    BYTE c;

    if (!b || b->u.brush.null || !target(dc, &t))
        return;
    pat = b->u.brush.pattern;
    if (pat && (pat->u.bmp.bpp != 8 || !pat->u.bmp.bits || pat->u.bmp.width <= 0))
        pat = NULL;
    c = index_of(dc, b->u.brush.colour);
    for (y = r->top; y < r->bottom; y++)
        for (x = r->left; x < r->right; x++) {
            BYTE *p = at(&t, x, y), v = c;
            if (!p)
                continue;
            if (pat) {
                int px = (x + t.ox) % pat->u.bmp.width, py = (y + t.oy) % pat->u.bmp.height;
                int stride = (pat->u.bmp.width + 3) & ~3;
                v = pat->u.bmp.bits[(size_t)(pat->u.bmp.height - 1 - py) * stride + px];
            }
            *p = invert ? (BYTE)(*p ^ v) : v;
        }
}

int w32_FillRect(HDC dc, const RECT *r, HBRUSH b)
{
    fill_brush(dc, r, b, 0);
    return 1;
}

static void invert(HDC dc, const RECT *r)
{
    Target t;
    int x, y;

    if (!target(dc, &t))
        return;
    for (y = r->top; y < r->bottom; y++)
        for (x = r->left; x < r->right; x++) {
            BYTE *p = at(&t, x, y);
            if (p)
                *p = (BYTE)~*p; /* the static colours are placed so that this inverts them */
        }
}

BOOL w32_PatBlt(HDC dc, int x, int y, int w, int h, DWORD rop)
{
    RECT r;

    r.left = w < 0 ? x + w : x;
    r.right = w < 0 ? x : x + w;
    r.top = h < 0 ? y + h : y;
    r.bottom = h < 0 ? y : y + h;
    switch (rop) {
    case PATCOPY: fill_brush(dc, &r, dc->u.dc.brush, 0); break;
    case PATINVERT: fill_brush(dc, &r, dc->u.dc.brush, 1); break;
    case DSTINVERT: invert(dc, &r); break;
    case BLACKNESS: w32_fill(dc, &r, RGB(0, 0, 0)); break;
    case WHITENESS: w32_fill(dc, &r, RGB(255, 255, 255)); break;
    }
    return TRUE;
}

BOOL w32_DrawFocusRect(HDC dc, const RECT *r)
{
    Target t;
    int x, y;

    if (!target(dc, &t))
        return FALSE;
    for (x = r->left; x < r->right; x += 2) {
        BYTE *p = at(&t, x, r->top), *q = at(&t, x, r->bottom - 1);
        if (p) *p = (BYTE)~*p;
        if (q && r->bottom - 1 > r->top) *q = (BYTE)~*q;
    }
    for (y = r->top + 2; y < r->bottom - 1; y += 2) {
        BYTE *p = at(&t, r->left, y), *q = at(&t, r->right - 1, y);
        if (p) *p = (BYTE)~*p;
        if (q && r->right - 1 > r->left) *q = (BYTE)~*q;
    }
    return TRUE;
}

COLORREF w32_SetPixel(HDC dc, int x, int y, COLORREF c)
{
    Target t;
    BYTE *p;

    if (target(dc, &t) && (p = at(&t, x, y)) != NULL)
        *p = index_of(dc, c);
    return c;
}

/* --- lines --------------------------------------------------------------------------------- */

BOOL w32_MoveToEx(HDC dc, int x, int y, POINT *old)
{
    if (old) {
        old->x = dc->u.dc.x;
        old->y = dc->u.dc.y;
    }
    dc->u.dc.x = x;
    dc->u.dc.y = y;
    return TRUE;
}

/* from the current position to (x, y), the last point not drawn */
BOOL w32_LineTo(HDC dc, int x1, int y1)
{
    Target t;
    HPEN pen = dc->u.dc.pen;
    int x0 = dc->u.dc.x, y0 = dc->u.dc.y;
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1, dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    BYTE c;

    dc->u.dc.x = x1;
    dc->u.dc.y = y1;
    if ((pen && pen->u.pen.style == PS_NULL) || !target(dc, &t))
        return TRUE;
    c = index_of(dc, pen ? pen->u.pen.colour : 0);
    while (x0 != x1 || y0 != y1) {
        BYTE *p = at(&t, x0, y0);
        int e2 = 2 * err;
        if (p)
            *p = c;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
    return TRUE;
}

/* --- blits --------------------------------------------------------------------------------- */

int w32_StretchDIBits(HDC dc, int xd, int yd, int wd, int hd, int xs, int ys, int ws, int hs,
                      const void *bits, const BITMAPINFO *bi, UINT usage, DWORD rop)
{
    const BITMAPINFOHEADER *h;
    BYTE map[256];
    Target t;
    int x, y, i, stride, height, ncol;

    (void)rop;
    if (!bits || !bi)
        return 0;
    h = &bi->bmiHeader;
    if (h->biBitCount != 8 || wd <= 0 || hd <= 0 || ws <= 0 || hs <= 0 || !target(dc, &t))
        return 0;
    ncol = h->biClrUsed ? (int)h->biClrUsed : 256;
    for (i = 0; i < 256; i++) {
        if (i >= ncol)
            map[i] = 0;
        else if (usage == DIB_PAL_COLORS) {
            WORD k = ((const WORD *)bi->bmiColors)[i];
            map[i] = w32_palmap[(BYTE)k];
        } else if (usage == DIB_PAL_INDICES)
            map[i] = (BYTE)i;
        else {
            const RGBQUAD *q = &bi->bmiColors[i];
            map[i] = w32_nearest(RGB(q->rgbRed, q->rgbGreen, q->rgbBlue));
        }
    }
    stride = (h->biWidth + 3) & ~3;
    height = h->biHeight < 0 ? -h->biHeight : h->biHeight;
    for (y = 0; y < hd; y++) {
        int sy = ys + hs - 1 - (y * hs / hd); /* DIB rows go up from ys */
        const BYTE *row;
        if (sy < 0 || sy >= height)
            continue;
        row = (const BYTE *)bits + (size_t)(h->biHeight < 0 ? height - 1 - sy : sy) * stride;
        for (x = 0; x < wd; x++) {
            int sx = xs + x * ws / wd;
            BYTE *p;
            if (sx < 0 || sx >= h->biWidth)
                continue;
            p = at(&t, xd + x, yd + y);
            if (p)
                *p = map[row[sx]];
        }
    }
    return hd;
}

/* from a memory DC's 8-bit bitmap or from a window */
static int source_pixel(Target *st, int x, int y, BYTE *v)
{
    BYTE *p;
    Target copy = *st;

    copy.reading = 1;
    copy.owner = NULL; /* reading: no clipping by windows above */
    p = at(&copy, x, y);
    if (!p)
        return 0;
    *v = *p;
    return 1;
}

BOOL w32_StretchBlt(HDC d, int x, int y, int w, int h, HDC s, int xs, int ys, int ws, int hs,
                    DWORD rop)
{
    Target dt, st;
    int i, j;

    if (w <= 0 || h <= 0 || ws <= 0 || hs <= 0)
        return FALSE;
    if (!s)
        return w32_PatBlt(d, x, y, w, h, rop);
    if (!target(d, &dt) || !target(s, &st))
        return FALSE;
    for (j = 0; j < h; j++)
        for (i = 0; i < w; i++) {
            BYTE v, *p = at(&dt, x + i, y + j);
            if (!p || !source_pixel(&st, xs + i * ws / w, ys + j * hs / h, &v))
                continue;
            switch (rop) {
            case NOTSRCCOPY: *p = (BYTE)~v; break;
            case SRCINVERT: *p ^= v; break;
            case SRCAND: *p &= v; break;
            case SRCPAINT: *p |= v; break;
            default: *p = v; break;
            }
        }
    return TRUE;
}

BOOL w32_BitBlt(HDC d, int x, int y, int w, int h, HDC s, int xs, int ys, DWORD rop)
{
    return w32_StretchBlt(d, x, y, w, h, s, xs, ys, w, h, rop);
}

/* The program has no BITMAP resources: LoadBitmap finds none, as Windows would */
HBITMAP w32_LoadBitmap(HINSTANCE inst, LPCSTR name)
{
    uint32_t size;
    const BITMAPINFOHEADER *h;
    HBITMAP b;
    int ncol, stride, y;
    const BYTE *bits;

    (void)inst;
    h = (const BITMAPINFOHEADER *)exe_resource(RT_BITMAP, name, &size);
    if (!h || h->biBitCount != 8)
        return NULL;
    ncol = h->biClrUsed ? (int)h->biClrUsed : 256;
    bits = (const BYTE *)h + h->biSize + ncol * 4;
    b = w32_CreateBitmap(h->biWidth, h->biHeight, 1, 8, NULL);
    stride = (h->biWidth + 3) & ~3;
    for (y = 0; y < h->biHeight * stride; y++) {
        const RGBQUAD *q = (const RGBQUAD *)((const BYTE *)h + h->biSize) + bits[y];
        b->u.bmp.bits[y] = w32_nearest(RGB(q->rgbRed, q->rgbGreen, q->rgbBlue));
    }
    return b;
}

/* --- icons --------------------------------------------------------------------------------- */

#define RT_ICON_ MAKEINTRESOURCE(3)
#define RT_GROUP_ICON_ MAKEINTRESOURCE(14)

HICON w32_LoadIcon(HINSTANCE inst, LPCSTR name)
{
    uint32_t size, isize;
    const BYTE *g;
    HICON icon = w32_new(OBJ_ICON);
    int n, i, best = -1, bestw = 0;

    (void)inst;
    if (!name)
        return icon;
    g = (const BYTE *)exe_resource(RT_GROUP_ICON_, name, &size);
    if (!g || size < 6)
        return icon;
    n = g[4] | g[5] << 8;
    for (i = 0; i < n && 6 + 14 * (i + 1) <= (int)size; i++) {
        const BYTE *e = g + 6 + 14 * i;
        int w = e[0] ? e[0] : 256, bpp = e[6] | e[7] << 8;
        /* the 32 x 32 one, as many colours as there are */
        int score = (w == 32 ? 1000 : w) + bpp;
        if (score > bestw) {
            bestw = score;
            best = i;
        }
    }
    if (best >= 0) {
        const BYTE *e = g + 6 + 14 * best;
        unsigned id = e[12] | e[13] << 8;
        icon->u.rsrc.data = exe_resource(RT_ICON_, MAKEINTRESOURCE(id), &isize);
        icon->u.rsrc.size = isize;
    }
    return icon;
}

BOOL w32_DrawIcon(HDC dc, int x, int y, HICON icon)
{
    const BITMAPINFOHEADER *h;
    const RGBQUAD *pal;
    const BYTE *xor_bits, *and_bits;
    int w, ht, bpp, ncol, xstride, astride, i, j;
    Target t;
    BYTE map[256];

    if (!icon || icon->type != OBJ_ICON || !icon->u.rsrc.data || !target(dc, &t))
        return FALSE;
    h = (const BITMAPINFOHEADER *)icon->u.rsrc.data;
    w = h->biWidth;
    ht = h->biHeight / 2;
    bpp = h->biBitCount;
    if (bpp != 1 && bpp != 4 && bpp != 8)
        return FALSE;
    ncol = h->biClrUsed ? (int)h->biClrUsed : 1 << bpp;
    pal = (const RGBQUAD *)((const BYTE *)h + h->biSize);
    for (i = 0; i < ncol && i < 256; i++)
        map[i] = w32_nearest(RGB(pal[i].rgbRed, pal[i].rgbGreen, pal[i].rgbBlue));
    xor_bits = (const BYTE *)(pal + ncol);
    xstride = ((w * bpp + 31) / 32) * 4;
    astride = ((w + 31) / 32) * 4;
    and_bits = xor_bits + xstride * ht;
    for (j = 0; j < ht; j++) {
        const BYTE *xr = xor_bits + (size_t)(ht - 1 - j) * xstride;
        const BYTE *ar = and_bits + (size_t)(ht - 1 - j) * astride;
        for (i = 0; i < w; i++) {
            int v;
            BYTE *p;
            if (ar[i >> 3] & (0x80 >> (i & 7)))
                continue; /* transparent */
            if (bpp == 8)
                v = xr[i];
            else if (bpp == 4)
                v = (xr[i >> 1] >> ((i & 1) ? 0 : 4)) & 15;
            else
                v = (xr[i >> 3] >> (7 - (i & 7))) & 1;
            p = at(&t, x + i, y + j);
            if (p)
                *p = map[v & 255];
        }
    }
    return TRUE;
}

/* --- text ---------------------------------------------------------------------------------- */

#include "font_data.h"

/* the drawn face nearest to a font */
static const Face *face_of(HDC dc)
{
    HFONT f = dc ? dc->u.dc.font : NULL;
    const Face *best = &faces[0];
    int height, bold, i, bd = 1 << 30;

    if (!f || !f->u.font.height)
        return &faces[1 + 1];           /* the System font */
    height = f->u.font.height;
    if (height < 0)
        height = -height * 13 / 11;     /* the letters' height alone was asked for */
    bold = f->u.font.weight >= 600;
    for (i = 0; i < (int)(sizeof faces / sizeof faces[0]); i++) {
        int d = abs(faces[i].height - height) * 4 + (faces[i].bold != bold) * 3 +
                (faces[i].italic != f->u.font.italic) * 5;
        if (d < bd)
            bd = d, best = &faces[i];
    }
    return best;
}

int w32_line_height(HDC dc) { return face_of(dc)->height; }

static const Glyph *glyph(const Face *f, int c)
{
    c &= 255;
    return &f->glyph[c < 32 ? 0 : c - 32];
}

/* the width of text, '&' prefixes taken out unless noprefix */
static int measure(const Face *f, const char *s, int n, int prefix)
{
    int w = 0, i;

    for (i = 0; i < n; i++) {
        if (prefix && s[i] == '&') {
            if (i + 1 < n && s[i + 1] == '&')
                i++;
            else
                continue;
        }
        w += glyph(f, s[i])->advance;
    }
    return w;
}

/* a word in the System font's letters, 1 where they are, for the touch buttons; its width */
int w32_text_mask(const char *s, uint8_t *out, int w, int h)
{
    const Face *f = face_of(NULL);
    int x = 0, row, col;

    memset(out, 0, (size_t)w * h);
    for (; *s; s++) {
        const Glyph *g = glyph(f, *s);
        for (row = 0; row < f->height && row < h; row++)
            for (col = 0; col < g->width; col++)
                if (font_rows[g->at + row] >> col & 1 && x + g->left + col >= 0 && x + g->left + col < w)
                    out[row * w + x + g->left + col] = 1;
        x += g->advance;
    }
    return x < w ? x : w;
}

int w32_text_width(HDC dc, const char *text, int n)
{
    return measure(face_of(dc), text, n < 0 ? (int)strlen(text) : n, 0);
}

static void draw_glyph(Target *t, const Face *f, int x, int y, int c, BYTE colour)
{
    const Glyph *g = glyph(f, c);
    int row, col;

    for (row = 0; row < f->height; row++)
        for (col = 0; col < g->width; col++)
            if (font_rows[g->at + row] >> col & 1) {
                BYTE *p = at(t, x + g->left + col, y + row);
                if (p)
                    *p = colour;
            }
}

/* The line again, finer, over the pixels that have just been drawn; `under` is what was there before, from a pixel
 * left of the text to one right of it. */
static void smooth_line(Target *t, const Face *f, int x, int y, const char *s, int n, int prefix, int w, BYTE fg,
                        const SmoothCell *under)
{
    int fw = (w + 2) * SMOOTH, fh = f->height * SMOOTH, i, k, cx, cy, last = 0, small = f->height <= 13;
    int heavier = small && f->outline != 1;
    uint8_t *fine = (uint8_t *)calloc((size_t)fw * fh, 1);
    float full = 0, at_x = SMOOTH, stretch;

    if (!fine)
        return;
    for (i = 0; i < n; i++)
        if (!(prefix && s[i] == '&' && (i + 1 >= n || s[i + 1] != '&' || ++i < 0)))
            full += smooth_advance(s[i], f->em, f->outline);
    stretch = full > 0 ? w * SMOOTH / full : 1;     /* as wide as the text on the screen */
    for (i = 0; i < n; i++) {
        float adv;
        if (prefix && s[i] == '&') {
            if (i + 1 < n && s[i + 1] == '&')
                i++;
            else {
                last = 1;
                continue;
            }
        }
        adv = smooth_advance(s[i], f->em, f->outline);
        smooth_letter(fine, fw, fh, at_x + adv * (stretch - 1) / 2, f->base * SMOOTH, s[i], f->em, f->outline, heavier);
        if (last)                                   /* the line below a menu's letter */
            for (cy = fh - SMOOTH; cy < fh - 1; cy++)
                for (k = (int)at_x; k < (int)(at_x + adv * stretch) - 1 && k < fw; k++)
                    fine[cy * fw + k] = 255;
        last = 0;
        at_x += adv * stretch;
    }
    for (cy = 0; cy < f->height; cy++)
        for (cx = 0; cx < w + 2; cx++) {
            const SmoothCell *was = &under[cy * (w + 2) + cx];
            BYTE *p;
            SmoothCell *c;
            int any = was->on && was->colour == fg;
            for (k = 0; k < SMOOTH && !any; k++)
                any = memcmp(fine + (cy * SMOOTH + k) * fw + cx * SMOOTH, "\0\0\0\0", SMOOTH) != 0;
            t->reading = 1;
            p = at(t, x - 1 + cx, y + cy);
            t->reading = 0;
            if (!p || (!any && *p == was->under))
                continue;
            c = &smooth_cells[p - w32_screen];
            c->on = 1;
            c->colour = fg;
            c->under = was->under;
            for (k = 0; k < SMOOTH * SMOOTH; k++) {
                uint8_t v = fine[(cy * SMOOTH + k / SMOOTH) * fw + cx * SMOOTH + k % SMOOTH];
                c->cover[k] = was->on && was->colour == fg && was->cover[k] > v ? was->cover[k] : v;
            }
            smooth_rows[(p - w32_screen) / w32_screen_w] = 1;
        }
    free(fine);
}

/* one line of text at (x, y): the cell's top left */
static void draw_line(HDC dc, int x, int y, const char *s, int n, int prefix)
{
    Target t;
    BYTE fg, bk;
    const Face *f = face_of(dc);
    int i, lh = f->height, x0 = x, w = measure(f, s, n, prefix);
    int underline_next = 0;
    SmoothCell *under = NULL;

    if (!target(dc, &t))
        return;
    fg = index_of(dc, dc->u.dc.text);
    bk = index_of(dc, dc->u.dc.bk);
    if (dc->u.dc.bkmode != TRANSPARENT) {
        RECT r;
        r.left = x;
        r.top = y;
        r.right = x + w;
        r.bottom = y + lh;
        fill_index(dc, &r, bk);
    }
    if (smooth_cells && t.pix == w32_screen && w > 0 && w < 4096)
        under = (SmoothCell *)calloc((size_t)(w + 2) * lh, sizeof *under);
    if (under) {
        t.reading = 1;
        for (i = 0; i < (w + 2) * lh; i++) {
            const BYTE *p = at(&t, x - 1 + i % (w + 2), y + i / (w + 2));
            if (!p)
                continue;
            under[i] = smooth_cells[p - w32_screen];
            if (!under[i].on)
                under[i].under = *p;
        }
        t.reading = 0;
    }
    for (i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        int adv;
        if (prefix && c == '&') {
            if (i + 1 < n && s[i + 1] == '&')
                i++;
            else {
                underline_next = 1;
                continue;
            }
        }
        adv = glyph(f, c)->advance;
        draw_glyph(&t, f, x, y, c, fg);
        if (underline_next) {
            int k, uy = y + lh - 1;
            for (k = 0; k < adv - 1; k++) {
                BYTE *p = at(&t, x + k, uy);
                if (p)
                    *p = fg;
            }
            underline_next = 0;
        }
        x += adv;
    }
    if (under)
        smooth_line(&t, f, x0, y, s, n, prefix, w, fg, under);
    free(under);
}

BOOL w32_GetTextExtentPoint32(HDC dc, LPCSTR text, int n, SIZE *sz)
{
    sz->cx = w32_text_width(dc, text, n);
    sz->cy = w32_line_height(dc);
    return TRUE;
}

BOOL w32_TextOut(HDC dc, int x, int y, LPCSTR text, int n)
{
    draw_line(dc, x, y, text, n < 0 ? (int)strlen(text) : n, 0);
    return TRUE;
}

/* break text into lines that fit width (word wrap), or at line feeds only */
typedef struct Line {
    int start, len;
} Line;

static int break_lines(const Face *f, const char *s, int n, int width, int wrap, int prefix, Line *out,
                       int max)
{
    int nl = 0, i = 0;

    while (i <= n && nl < max) {
        int start = i, end = i, last_space = -1, w = 0;
        while (end < n && s[end] != '\n' && s[end] != '\r') {
            int cw = measure(f, s + end, 1, prefix);
            if (wrap && w + cw > width && end > start) {
                if (last_space > start)
                    end = last_space;
                break;
            }
            if (s[end] == ' ')
                last_space = end;
            w += cw;
            end++;
        }
        out[nl].start = start;
        out[nl].len = end - start;
        /* no trailing spaces */
        while (out[nl].len > 0 && s[start + out[nl].len - 1] == ' ')
            out[nl].len--;
        nl++;
        i = end;
        if (i < n && s[i] == '\r') {       /* CR, LF, CR LF and LF CR are each one break */
            i++;
            if (i < n && s[i] == '\n')
                i++;
        } else if (i < n && s[i] == '\n') {
            i++;
            if (i < n && s[i] == '\r')
                i++;
        }
        else if (i < n && s[i] == ' ')
            while (i < n && s[i] == ' ')
                i++;
        else if (i >= n)
            break;
    }
    return nl;
}

int w32_DrawText(HDC dc, LPCSTR text, int n, RECT *r, UINT fmt)
{
    static Line lines[256];
    const Face *f = face_of(dc);
    int len = n < 0 ? (int)strlen(text) : n;
    int prefix = !(fmt & DT_NOPREFIX);
    int width = r->right - r->left, lh = w32_line_height(dc), nl, i, y, maxw = 0;

    if (fmt & DT_SINGLELINE) {
        nl = 1;
        lines[0].start = 0;
        lines[0].len = len;
    } else
        nl = break_lines(f, text, len, width, (fmt & DT_WORDBREAK) != 0, prefix, lines, 256);
    for (i = 0; i < nl; i++) {
        int w = measure(f, text + lines[i].start, lines[i].len, prefix);
        if (w > maxw)
            maxw = w;
    }
    if (fmt & DT_CALCRECT) {
        if (!(fmt & DT_WORDBREAK) || maxw < width || width <= 0)
            r->right = r->left + maxw;
        r->bottom = r->top + nl * lh;
        return nl * lh;
    }
    y = r->top;
    if (fmt & DT_SINGLELINE) {
        if (fmt & DT_VCENTER)
            y = (r->top + r->bottom - lh) / 2;
        else if (fmt & DT_BOTTOM)
            y = r->bottom - lh;
    }
    for (i = 0; i < nl; i++, y += lh) {
        int w = measure(f, text + lines[i].start, lines[i].len, prefix), x = r->left;
        if (fmt & DT_CENTER)
            x = (r->left + r->right - w) / 2;
        else if (fmt & DT_RIGHT)
            x = r->right - w;
        draw_line(dc, x, y, text + lines[i].start, lines[i].len, prefix);
    }
    return nl * lh;
}
