/* display.c: the program's window. It shows the desktop that the w32_ files draw (8 bits, 640 x 400), enlarged, with
 * the reef's own picture in the game's window when that is on (reefview.c), and fills the sides of a wide display.
 */
#include "w32_internal.h"
#include "smooth.h"
#if !defined _WIN32 && !defined __ANDROID__
#include "icon.h"
#endif

int port_headless;

static SDL_Window *window;
static SDL_Renderer *renderer;
static int fullscreen;          /* always on Android */
static char title[128] = "Odell Down Under";

/* --- the window ---------------------------------------------------------------------------- */

int display_open(int scale, int w, int h, int full)
{
    SDL_DisplayMode dm;

    fullscreen = full;
    if (scale < 1) {            /* the largest whole multiple that fits with room to spare */
        scale = 2;
        if (SDL_GetDesktopDisplayMode(0, &dm) == 0)
            for (scale = 1; 512 * (scale + 1) <= dm.w * 9 / 10 && 362 * (scale + 1) <= dm.h * 9 / 10; scale++)
                ;
    }
    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w ? w : 512 * scale, w ? h : 362 * scale,
                              SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI |
                              (fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
    renderer = window ? SDL_CreateRenderer(window, -1, 0) : NULL;
    if (!renderer)
        return 0;
#if !defined _WIN32 && !defined __ANDROID__     /* these have it from res/odell.rc and the app */
    {
        SDL_Surface *icon = SDL_CreateRGBSurfaceWithFormatFrom((void *)icon_rgba, ICON_SIZE, ICON_SIZE, 32, ICON_SIZE * 4,
                                                               SDL_PIXELFORMAT_RGBA32);
        SDL_SetWindowIcon(window, icon);
        SDL_FreeSurface(icon);
    }
#endif
    return 1;
}

void display_resize(int w, int h)
{
    if (window)
        SDL_SetWindowSize(window, w, h);
}

void port_toggle_fullscreen(void)
{
#ifndef __ANDROID__
    if (!window)
        return;
    fullscreen = !fullscreen;
    SDL_SetWindowFullscreen(window, fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
    port_settings.fullscreen = fullscreen;
    port_reef_changed();                /* saves the settings */
#endif
}

int port_is_fullscreen(void) { return fullscreen; }

void port_set_title(const char *t)
{
    snprintf(title, sizeof title, "%s", t);
    if (window)
        SDL_SetWindowTitle(window, title);
}

/* --- the picture's shape --- */

static const struct { int w, h; } shapes[] = {{0, 0}, {4, 3}, {16, 10}, {16, 9}, {64, 27}, {32, 9}};    /* 64:27 is "21:9" */

/* the part of w by h pixels that has the shape the player chose */
static SDL_Rect canvas(int w, int h)
{
    SDL_Rect r = {0, 0, w, h};
    int a = shapes[port_settings.shape].w, b = shapes[port_settings.shape].h;

    if (!port_settings.wide || !a || SDL_fabsf((float)w * b / ((float)h * a) - 1) < 0.02f)
        return r;               /* displays sold as 21:9 are not all quite the same */
    if ((long long)w * b > (long long)h * a)
        r.w = (int)((long long)h * a / b);
    else
        r.h = (int)((long long)w * b / a);
    r.w = r.w < 1 ? 1 : r.w;
    r.h = r.h < 1 ? 1 : r.h;
    r.x = (w - r.w) / 2;
    r.y = (h - r.h) / 2;
    return r;
}

void display_shape(int centre)
{
    int w, h, a = shapes[port_settings.shape].w, b = shapes[port_settings.shape].h;
    SDL_Rect room;

    if (!window || fullscreen || !a)
        return;
    SDL_GetWindowSize(window, &w, &h);
    w = h * a / b;
    if (SDL_GetDisplayUsableBounds(SDL_GetWindowDisplayIndex(window), &room) == 0 && w > room.w) {
        w = room.w;
        h = w * b / a;
    }
    SDL_RestoreWindow(window);
    SDL_SetWindowSize(window, w, h);
    if (centre)
        SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
}

/* --- where things are ----------------------------------------------------------------------- */

static RECT view;               /* the part of the desktop shown */
static SDL_Rect shown;          /* where, in the renderer's pixels */
static int extra;               /* desktop pixels added at each side on a wide display */
static int tall, split;         /* rows added on a tall one, above this row: the status line stays at the bottom */
static SDL_Rect area;           /* what the player's shape leaves of it */
static RECT game, inside;       /* the game's window, and without its menu bar */

static int widest_texture(void)
{
    static int most;
    SDL_RendererInfo info;

    if (!most)
        most = SDL_GetRendererInfo(renderer, &info) == 0 && info.max_texture_width > 0 ? info.max_texture_width : 2048;
    return most;
}

static void layout(void)
{
    int vw, vh, w, h, most;
    SDL_Rect c;

    w32_view(&view);
    vw = view.right - view.left;
    vh = view.bottom - view.top;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    c = canvas(w, h);
    w = c.w;
    h = c.h;
    if ((long long)w * vh > (long long)h * vw) {
        shown.h = h;
        shown.w = (int)((long long)h * vw / vh);
    } else {
        shown.w = w;
        shown.h = (int)((long long)w * vh / vw);
    }
    if (shown.w < 1)
        shown.w = 1;
    if (shown.h < 1)
        shown.h = 1;
    if (port_settings.scaling == 2 && shown.h >= vh) {
        shown.w = shown.h / vh * vw;
        shown.h = shown.h / vh * vh;
    }
    if (w32_main_window) {
        w32_window_rect_buffer(w32_main_window, &game);
        w32_client_rect_screen(w32_main_window, &inside);
    }
    split = inside.top + 320;
    tall = 0;
    if (port_settings.wide && reef_wide && Game_Running() && view.bottom == game.bottom && view.left == game.left &&
        view.right == game.right) {
        tall = (int)((long long)h * vw / shown.w) - vh;
        most = Reef_MoreRows();
        tall = tall > most ? most : tall < 0 ? 0 : tall;
        shown.h = (int)((long long)(vh + tall) * shown.w / vw);
    }
    reef_tall = tall;
    shown.x = (w - shown.w) / 2;
    shown.y = c.y + (h - shown.h) / 2;
    extra = 0;
    if (port_settings.wide && w32_main_window && shown.x > 1) {
        extra = (int)(((long long)shown.x * vw + shown.w - 1) / shown.w);
        if (extra > (widest_texture() - vw) / 2)
            extra = (widest_texture() - vw) / 2;
        if (extra < 0)
            extra = 0;
    }
    shown.x += c.x;
    area = c;
    reef_side = extra + (game.left - view.left > view.right - game.right ? game.left - view.left : view.right - game.right);
    if (!extra)
        reef_side = 0;
}

/* The rows of a tall display have places for the pointer below the game's window, where nothing else is. */
int port_beyond(int x, int y)
{
    return reef_wide && Game_Running() && x >= inside.left - reef_side && x < inside.left + 512 + reef_side &&
           ((y >= inside.top && y < split) || (y >= game.bottom && y < game.bottom + tall));
}

static int covered(const RECT *over, int n, int x, int y)
{
    int i;

    for (i = 0; i < n; i++)
        if (x >= over[i].left && x < over[i].right && y >= over[i].top && y < over[i].bottom)
            return 1;
    return 0;
}

int port_row(int y)
{
    return !tall || y < split ? y : y < game.bottom ? y + tall : y - game.bottom + split;
}

int port_row_back(int x, int row)
{
    RECT over[16];

    if (!tall || row < split || covered(over, w32_overlays(over, 16), x, row))
        return row;             /* a menu or a dialog isn't cut where the rows are added */
    return row < split + tall ? game.bottom + row - split : row - tall;
}

/* the window's coordinates can be larger units than the renderer's pixels, on high-density displays */
void port_mouse(int wx, int wy, int *x, int *y)
{
    int ww, wh, pw, ph;

    SDL_GetWindowSize(window, &ww, &wh);
    SDL_GetRendererOutputSize(renderer, &pw, &ph);
    if (!ww || !wh || !shown.w || !shown.h)
        return;
    *x = view.left + (int)SDL_floorf((float)((wx + 0.5f) * pw / ww - shown.x) * (view.right - view.left) / shown.w);
    *y = view.top + (int)SDL_floorf((float)((wy + 0.5f) * ph / wh - shown.y) * (view.bottom - view.top + tall) / shown.h);
    *y = port_row_back(*x, *y);
}

void port_from_pixels(float px, float py, int *x, int *y)
{
    *x = view.left + (int)SDL_floorf((px - shown.x) * (view.right - view.left) / shown.w);
    *y = port_row_back(*x, view.top + (int)SDL_floorf((py - shown.y) * (view.bottom - view.top + tall) / shown.h));
}

void port_warp_mouse(int x, int y)
{
    int ww, wh, pw, ph;

    if (!window || !shown.w)
        return;
    SDL_GetWindowSize(window, &ww, &wh);
    SDL_GetRendererOutputSize(renderer, &pw, &ph);
    SDL_WarpMouseInWindow(window, (int)((shown.x + (x - view.left + 0.5f) * shown.w / (view.right - view.left)) * ww / pw),
                          (int)((shown.y + (port_row(y) - view.top + 0.5f) * shown.h / (view.bottom - view.top + tall)) *
                                wh / ph));
}

/* --- the pictures -------------------------------------------------------------------------- */

static Uint32 palette[256];     /* of the desktop, as ARGB */

static void read_palette(void)
{
    int i;

    for (i = 0; i < 256; i++)
        palette[i] = 0xff000000u | (Uint32)w32_syspal[i].peRed << 16 | (Uint32)w32_syspal[i].peGreen << 8 | w32_syspal[i].peBlue;
}

/* the reef's picture (Reef_Frame) */
static struct {
    const uint8_t *pix;
    const int8_t *shade;
    int w, h;                   /* of the view; pix is one more each way */
    int base;                   /* how much of w the window's 512 pixels show */
    float fx, fy;
    RECT hole;                  /* where, on the desktop */
} reef;

static int read_reef(void)
{
    RECT c;

    if (!w32_main_window || !Reef_Frame(&reef.pix, &reef.shade, &reef.w, &reef.h, &reef.base, &reef.fx, &reef.fy))
        return 0;
    w32_client_rect_screen(w32_main_window, &c);
    reef.hole = c;
    reef.hole.right = c.left + 512;
    reef.hole.bottom = c.top + 320;
    return 1;
}

/* the desktop as ARGB; transparent where the reef goes, and without its text if `smooth` (prepare_text has that) */
static void to_rgb(Uint32 *out, int pitch, const RECT *v, int hole, int smooth)
{
    RECT over[16];
    BYTE key = w32_palmap[reef_hole];
    int x, y, n;

    for (y = v->top; y < v->bottom; y++) {
        Uint32 *o = out + (port_row(y) - v->top) * (pitch / 4);
        const BYTE *s = w32_screen + (size_t)y * w32_screen_w;
        for (x = v->left; x < v->right; x++)
            o[x - v->left] = palette[s[x]];
        if (smooth) {
            const SmoothCell *c = smooth_cells + (size_t)y * w32_screen_w;
            for (x = v->left; x < v->right; x++)
                if (c[x].on)
                    o[x - v->left] = palette[c[x].under];
        }
    }
    if (!hole)
        return;
    n = w32_overlays(over, 16);
    for (y = reef.hole.top; y < reef.hole.bottom; y++) {
        Uint32 *o = out + (y - v->top) * (pitch / 4);
        const BYTE *s = w32_screen + (size_t)y * w32_screen_w;
        if (y < v->top || y >= v->bottom)
            continue;
        for (x = reef.hole.left; x < reef.hole.right; x++) {
            const SmoothCell *c = smooth ? &smooth_cells[(size_t)y * w32_screen_w + x] : NULL;
            if ((c && c->on ? c->under : s[x]) != key || x < v->left || x >= v->right)
                continue;
            if (!covered(over, n, x, y))
                o[x - v->left] = 0;
        }
    }
}

static Uint32 darker(Uint32 c, int part)
{
    return 0xff000000u | (c >> 16 & 255) * part / 255 << 16 | (c >> 8 & 255) * part / 255 << 8 | (c & 255) * part / 255;
}

/* Fills what is beside the game's window. The menu bar and the status line continue, and between them is the reef
 * (transparent here: draw_reef draws it) or what Game_Beside gives. `out` has `extra` more pixels at each side than v. */
static void draw_sides(Uint32 *out, int pitch, const RECT *v, int reef_on)
{
    const Uint32 black = 0xff000000u;
    static BYTE bar_colour[512], beside[8192];  /* kept, for when a dialog covers the place it is read from */
    RECT over[16];
    int x, y, side, n = w32_overlays(over, 16), reach[2];

    reach[0] = extra + game.left - v->left;
    reach[1] = extra + v->right - game.right;
    for (side = 0; side < 2; side++)
        if (reach[side] > (int)sizeof beside)
            reach[side] = sizeof beside;
    for (y = v->top; y < v->bottom; y++) {
        Uint32 *o = out + (port_row(y) - v->top) * (pitch / 4) + extra - v->left;
        int row = y - inside.top, line = y - game.top;
        int bar = row < 0 || (row >= 320 && Game_Ready() && Game_Running());
        int empty = game.left + (row < 0 ? 300 : 84);   /* where a bar has nothing on it */

        if (line < 0 || y >= game.bottom || line >= (int)sizeof bar_colour) {
            for (x = 1; x <= extra; x++)
                o[v->left - x] = o[v->right + x - 1] = black;
            continue;
        }
        if (!covered(over, n, empty, y))
            bar_colour[line] = w32_screen[(size_t)y * w32_screen_w + empty];
        for (side = 0; side < 2; side++) {
            int fade = 1, light = bar || reef_on ? 0 : Game_Beside(row, side, beside, reach[side], &fade);

            for (x = 0; x < reach[side]; x++) {
                int at = side ? game.right + x : game.left - 1 - x;

                if (covered(over, n, at, y))
                    continue;
                if (bar)
                    o[at] = palette[bar_colour[line]];
                else if (reef_on)
                    o[at] = 0;
                else
                    o[at] = light && x < fade ? darker(palette[w32_palmap[beside[x]]], light * (fade - x) / fade) : black;
            }
        }
    }
}

/* The added rows show the reef (transparent), except where a menu or a dialog reaches into them: it goes on there, and
 * the status line is empty behind it. */
static void draw_rows(Uint32 *out, int pitch, const RECT *v, int smooth)
{
    RECT over[16];
    int x, y, n = w32_overlays(over, 16);

    for (y = split; y < split + tall; y++)
        memset(out + (y - v->top) * (pitch / 4), 0, (size_t)(v->right - v->left + 2 * extra) * 4);
    out += extra - v->left;
    for (y = split; y < v->bottom; y++)
        for (x = v->left; x < v->right; x++)
            if (covered(over, n, x, y)) {
                Uint32 *from = out + (y + tall - v->top) * (pitch / 4) + x;
                size_t at = (size_t)y * w32_screen_w;

                out[(y - v->top) * (pitch / 4) + x] =
                    palette[smooth && smooth_cells[at + x].on ? smooth_cells[at + x].under : w32_screen[at + x]];
                *from = palette[w32_screen[at + game.left + 84]];
            }
}

void port_colour(int i, int rgb[3])
{
    const PALETTEENTRY *p = &w32_syspal[w32_palmap[i]];

    rgb[0] = p->peRed;
    rgb[1] = p->peGreen;
    rgb[2] = p->peBlue;
}

static Uint32 shaded(Uint32 c, const int8_t *add)
{
    static const int8_t none[4];
    int r, g, b;

    if (!add || !memcmp(add, none, 4))
        return c;
    r = (int)(c >> 16 & 255) + add[0];
    g = (int)(c >> 8 & 255) + add[1];
    b = (int)(c & 255) + add[2];
    r = r < 0 ? 0 : r > 255 ? 255 : r;
    g = g < 0 ? 0 : g > 255 ? 255 : g;
    b = b < 0 ? 0 : b > 255 ? 255 : b;
    return 0xff000000u | (Uint32)r << 16 | (Uint32)g << 8 | (Uint32)b;
}

/* a screenshot of the picture alone: no sides, touch buttons or filter */
int display_save(const char *path)
{
    SDL_Surface *s;
    RECT v;
    Uint32 *flat;
    int ok, x, y, w, h, reef_on, k;

    extra = reef_side = tall = reef_tall = 0;
    reef_on = read_reef();
    k = reef_on ? 3 : 1;
    w32_view(&v);
    w = v.right - v.left;
    h = v.bottom - v.top;
    s = SDL_CreateRGBSurfaceWithFormat(0, w * k, h * k, 32, SDL_PIXELFORMAT_ARGB8888);
    flat = (Uint32 *)malloc((size_t)w * h * 4);
    if (!s || !flat) {
        SDL_FreeSurface(s);
        free(flat);
        return 0;
    }
    read_palette();
    to_rgb(flat, w * 4, &v, reef_on, 0);
    SDL_LockSurface(s);
    for (y = 0; y < h * k; y++)
        for (x = 0; x < w * k; x++) {
            Uint32 c = flat[y / k * w + x / k];
            if (!c) {
                int rx = (int)((x - (reef.hole.left - v.left) * k + 0.5f) * reef.w / (512 * k) + reef.fx);
                int ry = (int)((y - (reef.hole.top - v.top) * k + 0.5f) * reef.h / (320 * k) + reef.fy);
                c = palette[w32_palmap[reef.pix[ry * (reef.w + 1) + rx]]];
                c = shaded(c, reef.shade ? reef.shade + (ry * (reef.w + 1) + rx) * 4 : NULL);
            }
            ((Uint32 *)((char *)s->pixels + y * s->pitch))[x] = c;
        }
    SDL_UnlockSurface(s);
    free(flat);
    ok = SDL_SaveBMP(s, path) == 0;
    SDL_FreeSurface(s);
    return ok;
}

/* a texture that is made again when its size changes */
static SDL_Texture **made[8];
static int nmade, made_h, made_w;

static SDL_Texture *fit(SDL_Texture **t, int access, int w, int h)
{
    int tw = 0, th = 0, i;

    if (*t)
        SDL_QueryTexture(*t, NULL, NULL, &tw, &th);
    if (!*t || tw != w || th != h) {
        for (i = 0; i < nmade && made[i] != t; i++)
            ;
        if (i == nmade && nmade < 8)
            made[nmade++] = t;
        if (*t)
            SDL_DestroyTexture(*t);
        *t = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, access, w, h);
    }
    return *t;
}

/* a phone can lose its textures while another app is in front */
void port_textures_lost(void)
{
    int i;

    for (i = 0; i < nmade; i++) {
        if (*made[i])
            SDL_DestroyTexture(*made[i]);
        *made[i] = NULL;
    }
    made_h = made_w = 0;
    touch_forget();
}

static void draw_reef(int k)
{
    static SDL_Texture *tex;
    void *pixels;
    int pitch, x, y;
    SDL_Rect hole;
    SDL_FRect at;
    float zoom = 512.0f * k / reef.base, left;
    Uint32 pal[256];

    if (!fit(&tex, SDL_TEXTUREACCESS_STREAMING, reef.w + 1, reef.h + 1) || SDL_LockTexture(tex, NULL, &pixels, &pitch) != 0)
        return;
    for (x = 0; x < 256; x++)
        pal[x] = palette[w32_palmap[x]];
    for (y = 0; y <= reef.h; y++) {
        const uint8_t *s = reef.pix + y * (reef.w + 1);
        Uint32 *o = (Uint32 *)((char *)pixels + y * pitch);
        if (reef.shade)
            for (x = 0; x <= reef.w; x++)
                o[x] = shaded(pal[s[x]], reef.shade + (y * (reef.w + 1) + x) * 4);
        else
            for (x = 0; x <= reef.w; x++)
                o[x] = pal[s[x]];
    }
    SDL_UnlockTexture(tex);
    SDL_SetTextureScaleMode(tex, port_settings.scaling != 1 && zoom == (int)zoom ? SDL_ScaleModeNearest : SDL_ScaleModeLinear);
    hole.x = 0;
    hole.y = (reef.hole.top - view.top) * k;
    hole.w = (view.right - view.left + 2 * extra) * k;
    hole.h = (320 + tall) * k;
    left = (reef.hole.left - view.left + extra + 256) * k - reef.w * zoom / 2;
    at.x = left - reef.fx * zoom;
    at.y = hole.y - reef.fy * zoom;
    at.w = (reef.w + 1) * zoom;
    at.h = (reef.h + 1) * zoom;
    SDL_RenderSetClipRect(renderer, &hole);
    SDL_RenderCopyF(renderer, tex, NULL, &at);
    if (left > 0.5f && reef.w == 1536) {        /* room beyond the whole reef: it repeats there, darker */
        SDL_Rect dark;
        float all = reef.w * zoom, x0 = at.x;
        for (x = 1; x * all < left + all; x++) {
            at.x = x0 - x * all;
            SDL_RenderCopyF(renderer, tex, NULL, &at);
            at.x = x0 + x * all;
            SDL_RenderCopyF(renderer, tex, NULL, &at);
        }
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 130);
        dark = hole;
        dark.w = (int)(left + 0.5f);
        SDL_RenderFillRect(renderer, &dark);
        dark.x = (int)(left + all + 0.5f);
        dark.w = hole.w - dark.x;
        SDL_RenderFillRect(renderer, &dark);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
    }
    SDL_RenderSetClipRect(renderer, NULL);
}

/* scanlines, and an old monitor's stripes, multiplied over the picture */
static void draw_filter(int vh, const SDL_Rect *full)
{
    static SDL_Texture *rows, *columns;
    void *pixels;
    int pitch, i;

    if (shown.h < vh * 2)
        return;                 /* no room for them */
    if (made_h != shown.h && fit(&rows, SDL_TEXTUREACCESS_STREAMING, 1, shown.h) && !SDL_LockTexture(rows, NULL, &pixels, &pitch)) {
        for (i = 0; i < shown.h; i++) {
            float at = (i + 0.5f) * vh / shown.h, b = SDL_sinf((at - SDL_floorf(at)) * 3.14159f);
            Uint32 c = (Uint32)(255 * (0.62f + 0.38f * SDL_sqrtf(b)));
            *(Uint32 *)((char *)pixels + i * pitch) = 0xff000000u | c << 16 | c << 8 | c;
        }
        SDL_UnlockTexture(rows);
        made_h = shown.h;
    }
    SDL_SetTextureBlendMode(rows, SDL_BLENDMODE_MOD);
    SDL_RenderCopy(renderer, rows, NULL, full);
    if (port_settings.filter != 2)
        return;
    if (made_w != full->w && fit(&columns, SDL_TEXTUREACCESS_STREAMING, full->w, 1) && !SDL_LockTexture(columns, NULL, &pixels, &pitch)) {
        for (i = 0; i < full->w; i++)
            ((Uint32 *)pixels)[i] = i % 3 == 0 ? 0xffffd0d0u : i % 3 == 1 ? 0xffd0ffd0u : 0xffd0d0ffu;
        SDL_UnlockTexture(columns);
        made_w = full->w;
    }
    SDL_SetTextureBlendMode(columns, SDL_BLENDMODE_MOD);
    SDL_RenderCopy(renderer, columns, NULL, full);
}

/* the smooth text (smooth.c); only the rows that have changed are made again */
static SDL_Texture *text_tex;

static void draw_text(const SDL_Rect *from_rows, int to_row)
{
    int vw = view.right - view.left, vh = view.bottom - view.top + tall;
    SDL_Rect src = {from_rows->x * SMOOTH, from_rows->y * SMOOTH, from_rows->w * SMOOTH, from_rows->h * SMOOTH};
    SDL_FRect dst;

    dst.x = shown.x + (float)from_rows->x * shown.w / vw;
    dst.y = shown.y + (float)to_row * shown.h / vh;
    dst.w = (float)from_rows->w * shown.w / vw;
    dst.h = (float)from_rows->h * shown.h / vh;
    if (src.w > 0 && src.h > 0)
        SDL_RenderCopyF(renderer, text_tex, &src, &dst);
}

/* all of it; with added rows, in parts as in draw_rows */
static void draw_texts(void)
{
    RECT over[16];
    SDL_Rect r = {0, 0, view.right - view.left, view.bottom - view.top};
    int i, n, low = split - view.top, left = r.w, right = 0;

    if (!tall) {
        draw_text(&r, 0);
        return;
    }
    r.h = low;
    draw_text(&r, 0);
    n = w32_overlays(over, 16);
    r.y = low;
    for (i = 0; i < n; i++)
        if (over[i].bottom > split) {
            r.x = SDL_max(over[i].left - view.left, 0);
            r.w = SDL_min(over[i].right, view.right) - view.left - r.x;
            r.h = SDL_min(over[i].bottom, view.bottom) - split;
            draw_text(&r, low);
            left = SDL_min(left, r.x);
            right = SDL_max(right, r.x + r.w);
        }
    r.x = 0;
    r.w = left;
    r.h = view.bottom - split;
    draw_text(&r, low + tall);
    r.x = SDL_max(right, left);
    r.w = view.right - view.left - r.x;
    draw_text(&r, low + tall);
}

static int prepare_text(int vw, int vh)
{
    static Uint32 was_palette[256], *line;
    static RECT was_view;
    static int line_w, premultiplied;
    SDL_Texture *before = text_tex;
    int x, y, i, k, w = vw * SMOOTH;

    if (!fit(&text_tex, SDL_TEXTUREACCESS_STREAMING, w, vh * SMOOTH))
        return 0;
    if (text_tex != before || memcmp(was_palette, palette, sizeof palette) || memcmp(&was_view, &view, sizeof view)) {
        premultiplied = SDL_SetTextureBlendMode(text_tex, SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD,
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD)) == 0;
        if (!premultiplied)
            SDL_SetTextureBlendMode(text_tex, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(text_tex, SDL_ScaleModeLinear);
        memcpy(was_palette, palette, sizeof palette);
        was_view = view;
        memset(smooth_rows, 1, (size_t)w32_screen_h);
    }
    if (line_w < w) {
        free(line);
        line = (Uint32 *)malloc((size_t)w * SMOOTH * 4);
        line_w = line ? w : 0;
        if (!line)
            return 0;
    }
    for (y = view.top; y < view.bottom; y++) {
        const SmoothCell *c = smooth_cells + (size_t)y * w32_screen_w + view.left;
        SDL_Rect r;
        if (!smooth_rows[y])
            continue;
        smooth_rows[y] = 0;
        memset(line, 0, (size_t)w * SMOOTH * 4);
        for (x = 0; x < vw; x++, c++)
            for (i = 0; c->on && i < SMOOTH * SMOOTH; i++) {
                Uint32 a = c->cover[i], p = palette[c->colour];
                k = i / SMOOTH * w + x * SMOOTH + i % SMOOTH;
                if (premultiplied)
                    p = (p >> 16 & 255) * a / 255 << 16 | (p >> 8 & 255) * a / 255 << 8 | (p & 255) * a / 255;
                line[k] = a << 24 | (p & 0xffffff);
            }
        r.x = 0;
        r.y = (y - view.top) * SMOOTH;
        r.w = w;
        r.h = SMOOTH;
        SDL_UpdateTexture(text_tex, &r, line, w * 4);
    }
    return 1;
}

/* How many times to enlarge before the final fit to the window. The reef needs a multiple at which its own pixels come
 * out whole too. */
static int enlargement(int w, int h, int reef_on)
{
    int k = (shown.h + h - 1) / h;

    if (reef_on) {
        int step = 1, least = k;
        while (512 * step % reef.base && step < 6)
            step++;
        if (reef.base == 1536)
            step = 3;
        for (k = step; k < least && k + step <= 8; k += step)
            ;
    }
    while (k > 1 && (w * k > widest_texture() || h * k > widest_texture()))
        k--;
    return k;
}

/* The picture is first enlarged a whole number of times with sharp pixels, then smoothly to the window's size. That
 * keeps the pixels crisp and even at any size. */
void port_present(void)
{
    static SDL_Texture *texture, *big;
    static Uint32 last;
    Uint32 now = SDL_GetTicks();
    void *pixels;
    int pitch, vw, vh, w, rows, k, reef_on, direct, smooth;
    SDL_FRect at;
#ifdef __ANDROID__
    const Uint32 pause = 15;            /* 60 a second, to save the battery */
#else
    const Uint32 pause = port_headless ? 50 : 7;
#endif

    if (now - last < pause || !w32_screen)
        return;
    last = now;
    if (!window) {
        read_reef();                    /* so that tests run its code */
        return;
    }
    layout();
    reef_on = read_reef();
    read_palette();
    vw = view.right - view.left;
    vh = view.bottom - view.top;
    w = vw + 2 * extra;
    rows = vh + tall;
    w16_cursor_scale((float)shown.h / rows);
    smooth = port_settings.text && smooth_cells && shown.h >= rows * 2 && prepare_text(vw, vh);
    if (!fit(&texture, SDL_TEXTUREACCESS_STREAMING, w, rows))
        return;
    if (SDL_LockTexture(texture, NULL, &pixels, &pitch) == 0) {
        to_rgb((Uint32 *)pixels + extra, pitch, &view, reef_on, smooth);
        draw_sides((Uint32 *)pixels, pitch, &view, reef_on);
        if (tall)
            draw_rows((Uint32 *)pixels, pitch, &view, smooth);
        SDL_UnlockTexture(texture);
    }
    k = enlargement(w, rows, reef_on);
    at.w = (float)shown.w * w / vw;
    at.x = shown.x - (float)shown.w * extra / vw;
    at.y = (float)shown.y;
    at.h = (float)shown.h;
    direct = !reef_on && (port_settings.scaling == 1 || (shown.w % vw == 0 && shown.h % rows == 0));
    SDL_SetTextureScaleMode(texture, port_settings.scaling == 1 ? SDL_ScaleModeLinear : SDL_ScaleModeNearest);
    SDL_SetTextureBlendMode(texture, reef_on ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    if (!direct && fit(&big, SDL_TEXTUREACCESS_TARGET, w * k, rows * k) && SDL_SetRenderTarget(renderer, big) == 0) {
        SDL_RenderClear(renderer);
        if (reef_on)
            draw_reef(k);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_SetRenderTarget(renderer, NULL);
        SDL_SetTextureScaleMode(big, SDL_ScaleModeLinear);
    } else
        direct = 1;
    SDL_RenderClear(renderer);
    SDL_RenderSetClipRect(renderer, &area);
    SDL_RenderCopyF(renderer, direct ? texture : big, NULL, &at);
    if (smooth)
        draw_texts();
    if (port_settings.filter) {
        SDL_Rect full = shown;
        if (extra) {
            full.x = (int)at.x;
            full.w = (int)at.w;
        }
        draw_filter(rows, &full);
    }
    SDL_RenderSetClipRect(renderer, NULL);
    touch_draw(renderer, &shown);
    SDL_RenderPresent(renderer);
}

/* for when the game waits in a loop of its own, without looking at its messages */
void port_idle(void)
{
    port_present();
    if (window)
        SDL_PumpEvents();
    SDL_Delay(5);
}

