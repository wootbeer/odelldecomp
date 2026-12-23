/* w32_gdi.c: the 8-bit screen, its palette, device contexts and rectangles. */
#include "w32_internal.h"
#include "smooth.h"

int w32_screen_w, w32_screen_h;
BYTE *w32_screen;
PALETTEENTRY w32_syspal[256];
int w32_screen_dirty;
BYTE w32_palmap[256];
static HPALETTE realized;          /* the palette in the hardware palette */

/* Windows' 20 static colours */
static const BYTE static_colours[20][3] = {
    {0, 0, 0}, {128, 0, 0}, {0, 128, 0}, {128, 128, 0}, {0, 0, 128}, {128, 0, 128},
    {0, 128, 128}, {192, 192, 192}, {192, 220, 192}, {166, 202, 240}, {255, 251, 240},
    {160, 160, 164}, {128, 128, 128}, {255, 0, 0}, {0, 255, 0}, {255, 255, 0}, {0, 0, 255},
    {255, 0, 255}, {0, 255, 255}, {255, 255, 255}};

static void init_syspal(void)
{
    static int done;
    int i;

    if (done)
        return;
    done = 1;
    for (i = 0; i < 10; i++) {
        w32_syspal[i].peRed = static_colours[i][0];
        w32_syspal[i].peGreen = static_colours[i][1];
        w32_syspal[i].peBlue = static_colours[i][2];
        w32_syspal[246 + i].peRed = static_colours[10 + i][0];
        w32_syspal[246 + i].peGreen = static_colours[10 + i][1];
        w32_syspal[246 + i].peBlue = static_colours[10 + i][2];
    }
}

void w32_screen_resize(int w, int h)
{
    BYTE *s;
    int y;

    init_syspal();
    if (w < 1)
        w = 1;
    if (h < 1)
        h = 1;
    if (w == w32_screen_w && h == w32_screen_h)
        return;
    s = (BYTE *)calloc((size_t)w * h, 1);
    if (w32_screen)
        for (y = 0; y < h && y < w32_screen_h; y++)
            memcpy(s + (size_t)y * w, w32_screen + (size_t)y * w32_screen_w,
                   w < w32_screen_w ? w : w32_screen_w);
    free(w32_screen);
    w32_screen = s;
    w32_screen_w = w;
    w32_screen_h = h;
    w32_screen_dirty = 1;
    smooth_resize(w, h);
}

BYTE w32_nearest(COLORREF c)
{
    int i, best = 0, bd = 1 << 30;

    for (i = 0; i < 256; i++) {
        int dr = w32_syspal[i].peRed - GetRValue(c), dg = w32_syspal[i].peGreen - GetGValue(c),
            db = w32_syspal[i].peBlue - GetBValue(c);
        int d = dr * dr + dg * dg + db * db;
        if (d < bd)
            bd = d, best = i;
    }
    return (BYTE)best;
}

BYTE w32_nearest_logical(COLORREF c)
{
    return realized ? (BYTE)w32_GetNearestPaletteIndex(realized, c) : 0;
}

/* --- palettes ------------------------------------------------------------------------------ */

HPALETTE w32_CreatePalette(const LOGPALETTE *lp)
{
    HPALETTE p = w32_new(OBJ_PALETTE);
    int n = lp->palNumEntries > 256 ? 256 : lp->palNumEntries;

    p->u.pal.count = n;
    memcpy(p->u.pal.entry, lp->palPalEntry, n * sizeof(PALETTEENTRY));
    return p;
}

UINT w32_GetNearestPaletteIndex(HPALETTE p, COLORREF c)
{
    int i, best = 0, bd = 1 << 30;

    for (i = 0; i < p->u.pal.count; i++) {
        int dr = p->u.pal.entry[i].peRed - GetRValue(c), dg = p->u.pal.entry[i].peGreen - GetGValue(c),
            db = p->u.pal.entry[i].peBlue - GetBValue(c);
        int d = dr * dr + dg * dg + db * db;
        if (d < bd)
            bd = d, best = i;
    }
    return (UINT)best;
}

HPALETTE w32_SelectPalette(HDC dc, HPALETTE p, BOOL bg)
{
    HPALETTE old = dc->u.dc.palette;
    (void)bg;
    dc->u.dc.palette = p;
    return old;
}

/* As Windows does it: entries that are one of the 20 static colours, or a repeat, use what is there already, the
 * others get the hardware's free entries in order */
UINT w32_RealizePalette(HDC dc)
{
    HPALETTE p = dc->u.dc.palette;
    int i, k, next = 10;

    init_syspal();
    if (!p || p == realized || p->u.pal.count < 256)
        return 0;
    for (i = 0; i < 256; i++) {
        const PALETTEENTRY *e = &p->u.pal.entry[i];
        for (k = 0; k < 256; k++)
            if ((k < next || k >= 246) && w32_syspal[k].peRed == e->peRed && w32_syspal[k].peGreen == e->peGreen &&
                w32_syspal[k].peBlue == e->peBlue)
                break;
        if (k == 256 && next < 246)
            w32_syspal[k = next++] = *e;
        w32_palmap[i] = k < 256 ? (BYTE)k : w32_nearest(RGB(e->peRed, e->peGreen, e->peBlue));
    }
    realized = p;
    w32_screen_dirty = 1;
    return (UINT)(next - 10);
}

/* --- device contexts ----------------------------------------------------------------------- */

static HGDIOBJ stock[20];

int w32_is_stock(HGDIOBJ o)
{
    int i;

    for (i = 0; i < 20; i++)
        if (o && stock[i] == o)
            return 1;
    return 0;
}

HGDIOBJ w32_GetStockObject(int what)
{
    if (what < 0 || what >= 20)
        return NULL;
    if (!stock[what]) {
        if (what == DEFAULT_PALETTE) {
            int i;
            stock[what] = w32_new(OBJ_PALETTE);
            stock[what]->u.pal.count = 20;
            for (i = 0; i < 20; i++) {
                stock[what]->u.pal.entry[i].peRed = static_colours[i][0];
                stock[what]->u.pal.entry[i].peGreen = static_colours[i][1];
                stock[what]->u.pal.entry[i].peBlue = static_colours[i][2];
            }
        } else if (what <= NULL_BRUSH) {
            static const BYTE grey[5] = {255, 192, 128, 64, 0};
            stock[what] = w32_new(OBJ_BRUSH);
            if (what == NULL_BRUSH)
                stock[what]->u.brush.null = 1;
            else
                stock[what]->u.brush.colour = RGB(grey[what], grey[what], grey[what]);
        } else if (what == WHITE_PEN || what == BLACK_PEN || what == NULL_PEN) {
            stock[what] = w32_new(OBJ_PEN);
            stock[what]->u.pen.colour = what == WHITE_PEN ? RGB(255, 255, 255) : 0;
            stock[what]->u.pen.style = what == NULL_PEN ? PS_NULL : PS_SOLID;
        } else
            stock[what] = w32_new(OBJ_FONT);
    }
    return stock[what];
}

BOOL w32_DeleteObject(HGDIOBJ o)
{
    if (!o || o == realized || w32_is_stock(o))
        return FALSE;
    if (o->type == OBJ_BITMAP)
        free(o->u.bmp.bits);
    if (o->type == OBJ_PALETTE || o->type == OBJ_BITMAP || o->type == OBJ_BRUSH ||
        o->type == OBJ_PEN || o->type == OBJ_FONT)
        free(o);
    return TRUE;
}

int w32_SetBkMode(HDC dc, int mode)
{
    int old = dc->u.dc.bkmode;
    dc->u.dc.bkmode = mode;
    return old;
}

COLORREF w32_SetTextColor(HDC dc, COLORREF c)
{
    COLORREF old = dc->u.dc.text;
    dc->u.dc.text = c;
    return old;
}

/* --- rectangles ---------------------------------------------------------------------------- */

BOOL w32_IntersectRect(RECT *d, const RECT *a, const RECT *b)
{
    RECT r;

    r.left = a->left > b->left ? a->left : b->left;
    r.top = a->top > b->top ? a->top : b->top;
    r.right = a->right < b->right ? a->right : b->right;
    r.bottom = a->bottom < b->bottom ? a->bottom : b->bottom;
    if (r.left >= r.right || r.top >= r.bottom) {
        memset(d, 0, sizeof *d);
        return FALSE;
    }
    *d = r;
    return TRUE;
}

BOOL w32_UnionRect(RECT *d, const RECT *a, const RECT *b)
{
    int ea = a->left >= a->right || a->top >= a->bottom;
    int eb = b->left >= b->right || b->top >= b->bottom;
    RECT r;

    if (ea && eb) {
        memset(d, 0, sizeof *d);
        return FALSE;
    }
    if (ea) {
        *d = *b;
        return TRUE;
    }
    if (eb) {
        *d = *a;
        return TRUE;
    }
    r.left = a->left < b->left ? a->left : b->left;
    r.top = a->top < b->top ? a->top : b->top;
    r.right = a->right > b->right ? a->right : b->right;
    r.bottom = a->bottom > b->bottom ? a->bottom : b->bottom;
    *d = r;
    return TRUE;
}

BOOL w32_OffsetRect(RECT *r, int dx, int dy)
{
    r->left += dx;
    r->right += dx;
    r->top += dy;
    r->bottom += dy;
    return TRUE;
}

/* --- colours ------------------------------------------------------------------------------- */

HBRUSH w32_CreateSolidBrush(COLORREF c)
{
    HBRUSH b = w32_new(OBJ_BRUSH);
    b->u.brush.colour = c;
    return b;
}

DWORD w32_GetSysColor(int what)
{
    switch (what) {             /* Windows 3.1's own */
    case 5: case 9: case 14: case 20:   /* window, caption text, selected text, button highlight */
        return RGB(255, 255, 255);
    case 6: case 7: case 8: case 18:        /* window frame, the texts of menus, windows and buttons */
        return RGB(0, 0, 0);
    case 2: case 13:                        /* caption, selection */
        return RGB(0, 0, 128);
    case 16: case 17:                       /* button shadow, greyed text */
        return RGB(128, 128, 128);
    }
    return RGB(192, 192, 192);
}
