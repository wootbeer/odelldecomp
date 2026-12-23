/* port_main.c: the port's main. Finds the game's files, checks them, opens the SDL
 * window and runs the game's own WinMain. The game draws into one 8-bit screen with a hardware
 * palette (w32_gdi.c); this file shows it.
 *
 *   odell [--game DIR] [--fullscreen] [--headless] [--scale N] [--screenshot FILE.bmp] [--after MS]
 *            [--press KEY@MS] [--hold KEY@MS] [--release KEY@MS] [--shot FILE.bmp@MS]
 *            [--click X,Y@MS] [--rclick X,Y@MS] [--down X,Y@MS] [--move X,Y@MS] [--type TEXT@MS]
 *            [--menu ID@MS] [--pad N@MS] [--size WxH@MS] [--focus in|out@MS] [--close MS] [--quit MS]
 *
 * DIR holds the game's files; without --game, ODELL_DIR, then the
 * current folder and the program's folder, or a gamefiles folder in them.
 * --fullscreen starts in full screen (always on the Steam Deck); F11 or Alt+Enter switches.
 * --headless opens no window, for tests. --screenshot saves the screen after MS
 * milliseconds (default 3000) and quits.
 * --set NAME=VALUE changes a setting of port.ini, for this time (port.c has their names).
 * --speed N runs the game's clock N times as fast. --random SEED plays by itself, clicking anywhere, for tests.
 * The rest script a test, MS milliseconds after the start: keys are F1-F12, LEFT, RIGHT, UP,
 * DOWN, RETURN, ESCAPE, SPACE, TAB, BACK, DELETE, ALT, or a letter or digit. --shot saves the
 * window's inside and goes on, X,Y are pixels of the game's window, menu bar included, --menu sends a menu command (its IDM_ number),
 * --pad presses a gamepad's button (its SDL number), --focus makes the window
 * lose or regain the focus, --close presses the window's close button.
 */
#include <ctype.h>

#include <SDL.h>

#include "w32_internal.h"
#include "ne.h"
#include "sound.h"
#include "smooth.h"
#if !defined _WIN32 && !defined __ANDROID__
#include "icon.h"
#endif

int16_t game_WinMain(uint16_t, uint16_t, char *, int16_t);
uint16_t w16_LoadLibrary(const char *);

static SDL_Window *window;
static SDL_Renderer *renderer;
static int headless;
static int monkey;
static unsigned monkey_seed;
static const char *shot_file;
static Uint32 shot_at = 3000, start;
static int scale;               /* the window's size at the start, in times the game's */
static int fullscreen;          /* the game's screen is scaled to the display (always on Android) */
static char title[128] = "Odell Down Under";

enum { EV_KEY, EV_SHOT, EV_CLICK, EV_RCLICK, EV_DOWN, EV_MOVE, EV_FDOWN, EV_FMOVE, EV_FUP, EV_GDOWN, EV_GMOVE, EV_GUP, EV_TYPE, EV_MENU, EV_SIZE, EV_FOCUS, EV_HOLD, EV_RELEASE, EV_CLOSE, EV_PAD, EV_QUIT };
#define MAX_EVENTS 256
static struct {
    int kind;
    Uint32 at;
    int done;
    WPARAM vk;            /* EV_KEY; EV_MENU: the command */
    int x, y;             /* EV_CLICK, EV_RCLICK; EV_SIZE: width, height */
    char text[256];       /* EV_TYPE: the characters; EV_SHOT: the file */
} events[MAX_EVENTS];
static int nevents;

static int add_event(int kind, const char *arg)
{
    static const struct { const char *name; WPARAM vk; } names[] = {
        {"LEFT", VK_LEFT}, {"RIGHT", VK_RIGHT}, {"UP", VK_UP}, {"DOWN", VK_DOWN},
        {"RETURN", VK_RETURN}, {"ESCAPE", VK_ESCAPE}, {"SPACE", VK_SPACE}, {"TAB", VK_TAB},
        {"BACK", VK_BACK}, {"DELETE", VK_DELETE}, {"ALT", VK_MENU}};
    int bare = kind == EV_QUIT || kind == EV_CLOSE;   /* the time alone, no '@' */
    const char *at = strrchr(arg, '@');
    size_t len, i;
    WPARAM vk = 0;

    if ((!bare && !at) || nevents == MAX_EVENTS)
        return 0;
    len = bare ? 0 : (size_t)(at - arg);
    memset(&events[nevents], 0, sizeof events[0]);
    events[nevents].kind = kind;
    events[nevents].at = (Uint32)atoi(bare ? arg : at + 1);
    switch (kind) {
    case EV_KEY:
    case EV_HOLD:
    case EV_RELEASE:
        if ((arg[0] == 'F' || arg[0] == 'f') && len >= 2 && len <= 3 && atoi(arg + 1) >= 1 &&
            atoi(arg + 1) <= 12)
            vk = VK_F1 + atoi(arg + 1) - 1;
        else if (len == 1 && isalnum((unsigned char)arg[0]))
            vk = (WPARAM)toupper((unsigned char)arg[0]);
        for (i = 0; !vk && i < sizeof names / sizeof names[0]; i++)
            if (strlen(names[i].name) == len && !strncasecmp(arg, names[i].name, len))
                vk = names[i].vk;
        if (!vk)
            return 0;
        events[nevents].vk = vk;
        break;
    case EV_CLICK:
    case EV_RCLICK:
    case EV_DOWN:
    case EV_MOVE:
    case EV_FDOWN: case EV_FMOVE: case EV_FUP:
    case EV_GDOWN: case EV_GMOVE: case EV_GUP:
    case EV_SIZE:
        if (sscanf(arg, kind == EV_SIZE ? "%dx%d" : "%d,%d", &events[nevents].x,
                   &events[nevents].y) != 2)
            return 0;
        break;
    case EV_MENU:
    case EV_PAD:
        events[nevents].vk = (WPARAM)atoi(arg);
        break;
    case EV_FOCUS:            /* in or out */
        if (len == 2 && !strncasecmp(arg, "in", 2))
            events[nevents].x = 1;
        else if (!(len == 3 && !strncasecmp(arg, "out", 3)))
            return 0;
        break;
    case EV_SHOT:
    case EV_TYPE:
        if (len >= sizeof events[0].text)
            return 0;
        memcpy(events[nevents].text, arg, len);
        break;
    }
    nevents++;
    return 1;
}

/* --- showing the desktop's part in the window --- */

static RECT view;               /* the part of the desktop shown */
static SDL_Rect shown;          /* where, in the renderer's pixels */
static int extra;               /* how much more there is at each side on a wide display, in the desktop's pixels */
static RECT game;               /* the game's window, and its inside */
static RECT inside;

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
    int w, h, vw, vh;

    w32_view(&view);
    vw = view.right - view.left;
    vh = view.bottom - view.top;
    SDL_GetRendererOutputSize(renderer, &w, &h);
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
    shown.x = (w - shown.w) / 2;
    shown.y = (h - shown.h) / 2;
    extra = 0;
    if (port_settings.wide && w32_main_window && shown.x > 1) {
        extra = (int)(((long long)shown.x * vw + shown.w - 1) / shown.w);
        if (extra > (widest_texture() - vw) / 2)
            extra = (widest_texture() - vw) / 2;
        if (extra < 0)
            extra = 0;
    }
    if (w32_main_window) {
        w32_window_rect_buffer(w32_main_window, &game);
        w32_client_rect_screen(w32_main_window, &inside);
    }
    reef_side = extra + (game.left - view.left > view.right - game.right ? game.left - view.left : view.right - game.right);
    if (!extra)
        reef_side = 0;
}

int port_sides(RECT *r)
{
    if (!reef_wide || !reef_side || !Game_Running())
        return 0;
    r->left = inside.left - reef_side;
    r->right = inside.left + 512 + reef_side;
    r->top = inside.top;
    r->bottom = inside.top + 320;
    return 1;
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
    *y = view.top + (int)SDL_floorf((float)((wy + 0.5f) * ph / wh - shown.y) * (view.bottom - view.top) / shown.h);
}

void port_from_pixels(float px, float py, int *x, int *y)
{
    *x = view.left + (int)SDL_floorf((px - shown.x) * (view.right - view.left) / shown.w);
    *y = view.top + (int)SDL_floorf((py - shown.y) * (view.bottom - view.top) / shown.h);
}

void port_warp_mouse(int x, int y)
{
    int ww, wh, pw, ph;

    if (!window || !shown.w)
        return;
    SDL_GetWindowSize(window, &ww, &wh);
    SDL_GetRendererOutputSize(renderer, &pw, &ph);
    SDL_WarpMouseInWindow(window, (int)((shown.x + (x - view.left + 0.5f) * shown.w / (view.right - view.left)) * ww / pw),
                          (int)((shown.y + (y - view.top + 0.5f) * shown.h / (view.bottom - view.top)) * wh / ph));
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

static Uint32 palette[256];     /* the hardware's, opaque */

static void read_palette(void)
{
    int i;

    for (i = 0; i < 256; i++)
        palette[i] = 0xff000000u | (Uint32)w32_syspal[i].peRed << 16 | (Uint32)w32_syspal[i].peGreen << 8 | w32_syspal[i].peBlue;
}

/* the reef's picture, when it takes the place of the game's (reefview.c) */
static struct {
    const uint8_t *pix;
    const int8_t *shade;
    int w, h;                   /* the view; the picture is one more */
    int base;                   /* what goes to the window's 512 pixels */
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

/* the desktop, without the text that draw_text draws if `smooth`; where the reef shows, transparent */
static void to_rgb(Uint32 *out, int pitch, const RECT *v, int hole, int smooth)
{
    RECT over[16];
    BYTE key = w32_palmap[reef_hole];
    int x, y, i, n;

    for (y = v->top; y < v->bottom; y++) {
        Uint32 *o = out + (y - v->top) * (pitch / 4);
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
            for (i = 0; i < n; i++)
                if (x >= over[i].left && x < over[i].right && y >= over[i].top && y < over[i].bottom)
                    break;
            if (i == n)
                o[x - v->left] = 0;
        }
    }
}

static Uint32 darker(Uint32 c, int part)
{
    return 0xff000000u | (c >> 16 & 255) * part / 255 << 16 | (c >> 8 & 255) * part / 255 << 8 | (c & 255) * part / 255;
}

/* What is next to the game's window, on a wide display and where a dialog makes the view wider: the menu bar and the line
 * below the reef go on, and between them the reef (0: draw_reef does it) or what Game_Beside has. out is the picture
 * with `extra` more pixels at each side. */
static void sides(Uint32 *out, int pitch, const RECT *v, int wide)
{
    static BYTE plain[512], beside[8192];      /* a row's colour, for when a dialog covers it */
    RECT over[16];
    int x, y, i, side, n = w32_overlays(over, 16), reach[2];

    reach[0] = extra + game.left - v->left;
    reach[1] = extra + v->right - game.right;
    for (y = v->top; y < v->bottom; y++) {
        Uint32 *o = out + (y - v->top) * (pitch / 4) + extra - v->left;
        int row = y - inside.top, bar = row < 0 || (row >= 320 && Game_Ready() && Game_Running());
        int from = row < 0 ? game.left + 300 : game.left + 84;  /* where the bars are empty */

        if (y < game.top || y >= game.bottom || y - game.top >= 512) {
            for (side = 0; side < 2; side++)
                for (x = 0; x < extra; x++)
                    o[side ? v->right + x : v->left - 1 - x] = 0xff000000u;
            continue;
        }
        for (i = 0; i < n; i++)
            if (from >= over[i].left && from < over[i].right && y >= over[i].top && y < over[i].bottom)
                break;
        if (i == n)
            plain[y - game.top] = w32_screen[(size_t)y * w32_screen_w + from];
        for (side = 0; side < 2; side++) {
            int fade = 1, light = 0, far = reach[side] < (int)sizeof beside ? reach[side] : (int)sizeof beside;

            if (!bar && !wide)
                light = Game_Beside(row, side, beside, far, &fade);
            for (x = 0; x < far; x++) {
                int at = side ? game.right + x : game.left - 1 - x;

                for (i = 0; i < n; i++)
                    if (at >= over[i].left && at < over[i].right && y >= over[i].top && y < over[i].bottom)
                        break;
                if (i < n)
                    continue;
                if (bar)
                    o[at] = palette[plain[y - game.top]];
                else if (wide)
                    o[at] = 0;
                else
                    o[at] = light && x < fade ? darker(palette[w32_palmap[beside[x]]], light * (fade - x) / fade) : 0xff000000u;
            }
        }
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

static int save_bmp(const char *path)
{
    SDL_Surface *s;
    RECT v;
    Uint32 *flat;
    int r, x, y, w, h, wide, k;

    extra = reef_side = 0;      /* the picture alone */
    wide = read_reef();
    k = wide ? 3 : 1;
    w32_view(&v);
    w = v.right - v.left;
    h = v.bottom - v.top;
    s = SDL_CreateRGBSurfaceWithFormat(0, w * k, h * k, 32, SDL_PIXELFORMAT_ARGB8888);
    flat = (Uint32 *)malloc((size_t)w * h * 4);
    if (!s || !flat)
        return -1;
    read_palette();
    to_rgb(flat, w * 4, &v, wide, 0);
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
    r = SDL_SaveBMP(s, path);
    SDL_FreeSurface(s);
    return r;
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

/* a phone can lose what the graphics chip had */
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
    hole.h = 320 * k;
    left = (reef.hole.left - view.left + extra + 256) * k - reef.w * zoom / 2;
    at.x = left - reef.fx * zoom;
    at.y = hole.y - reef.fy * zoom;
    at.w = (reef.w + 1) * zoom;
    at.h = (reef.h + 1) * zoom;
    SDL_RenderSetClipRect(renderer, &hole);
    SDL_RenderCopyF(renderer, tex, NULL, &at);
    if (left > 0.5f && reef.w == 1536) {        /* all of the reef, and still room: it goes on round, darker */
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

/* scanlines, and a monitor's stripes: multiplied over the picture */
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

/* the smooth text (smooth.c), SMOOTH times the screen's size; only the rows that have changed are made again */
static SDL_Texture *text_tex;

static int prepare_text(int vw, int vh)
{
    static Uint32 was_palette[256], *line;
    static RECT was_view;
    static int line_w, whole;           /* whole: the colours are multiplied by the cover */
    SDL_Texture *before = text_tex;
    int x, y, i, k, w = vw * SMOOTH;

    if (!fit(&text_tex, SDL_TEXTUREACCESS_STREAMING, w, vh * SMOOTH))
        return 0;
    if (text_tex != before || memcmp(was_palette, palette, sizeof palette) || memcmp(&was_view, &view, sizeof view)) {
        whole = SDL_SetTextureBlendMode(text_tex, SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD,
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD)) == 0;
        if (!whole)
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
                if (whole)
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

/* The picture is enlarged a whole number of times first, with sharp pixels, and then smoothly to the window's size:
 * pixels stay crisp and even at any size. The reef's picture has more pixels than the game's, and goes into the
 * enlarged one. */
void port_present(void)
{
    static SDL_Texture *texture, *big;
    static Uint32 last;
    Uint32 now = SDL_GetTicks();
    void *pixels;
    int pitch, vw, vh, tw, k, wide, direct, smooth;
    SDL_FRect at;
#ifdef __ANDROID__
    const Uint32 pause = 15;            /* a phone's battery: 60 pictures a second are enough */
#else
    const Uint32 pause = headless ? 50 : 7;
#endif

    if (now - last < pause || !w32_screen)
        return;
    last = now;
    if (headless || !window) {
        read_reef();
        return;
    }
    layout();
    wide = read_reef();
    w16_cursor_scale((float)shown.h / (view.bottom - view.top));
    vw = view.right - view.left;
    vh = view.bottom - view.top;
    read_palette();
    smooth = port_settings.text && smooth_cells && shown.h >= vh * 2 && prepare_text(vw, vh);
    tw = vw + 2 * extra;
    if (!fit(&texture, SDL_TEXTUREACCESS_STREAMING, tw, vh))
        return;
    if (SDL_LockTexture(texture, NULL, &pixels, &pitch) == 0) {
        to_rgb((Uint32 *)pixels + extra, pitch, &view, wide, smooth);
        sides((Uint32 *)pixels, pitch, &view, wide);
        SDL_UnlockTexture(texture);
    }
    k = (shown.h + vh - 1) / vh;
    if (wide) {                 /* so that the reef's pixels come out whole too */
        int base = 1, least = k;
        while (512 * base % reef.base && base < 6)
            base++;
        if (reef.base == 1536)
            base = 3;
        for (k = base; k < least && k + base <= 8; k += base)
            ;
    }
    while (k > 1 && tw * k > widest_texture())
        k--;
    at.w = (float)shown.w * tw / vw;
    at.x = shown.x - (float)shown.w * extra / vw;
    at.y = (float)shown.y;
    at.h = (float)shown.h;
    direct = !wide && (port_settings.scaling == 1 || (shown.w % vw == 0 && shown.h % vh == 0));
    SDL_SetTextureScaleMode(texture, port_settings.scaling == 1 ? SDL_ScaleModeLinear : SDL_ScaleModeNearest);
    SDL_SetTextureBlendMode(texture, wide ? SDL_BLENDMODE_BLEND : SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    if (!direct && fit(&big, SDL_TEXTUREACCESS_TARGET, tw * k, vh * k) && SDL_SetRenderTarget(renderer, big) == 0) {
        SDL_RenderClear(renderer);
        if (wide)
            draw_reef(k);
        SDL_RenderCopy(renderer, texture, NULL, NULL);
        SDL_SetRenderTarget(renderer, NULL);
        SDL_SetTextureScaleMode(big, SDL_ScaleModeLinear);
    } else
        direct = 1;
    SDL_RenderClear(renderer);
    SDL_RenderCopyF(renderer, direct ? texture : big, NULL, &at);
    if (smooth)
        SDL_RenderCopy(renderer, text_tex, NULL, &shown);
    if (port_settings.filter) {
        SDL_Rect full = shown;
        full.x = (int)at.x;
        full.w = (int)at.w;
        draw_filter(vh, extra ? &full : &shown);
    }
    touch_draw(renderer, &shown);
    SDL_RenderPresent(renderer);
}

/* the game waits by itself, without looking at its messages */
void port_idle(void)
{
    port_present();
    if (!headless)
        SDL_PumpEvents();
    SDL_Delay(5);
}

/* a test player: moves, clicks and keys at random, and picks menu commands now and then */

static int monkey_rand(int n)
{
    monkey_seed = monkey_seed * 1103515245u + 12345;
    return (int)((monkey_seed >> 16 & 0x7fff) % (unsigned)n);
}

static void monkey_step(void)
{
    static const WPARAM keys[] = {VK_RETURN, VK_ESCAPE, VK_SPACE, VK_TAB, VK_DOWN, VK_UP, VK_LEFT, VK_RIGHT};
    /* no Exit (105); a new game often */
    static const WPARAM menu[] = {0x7F10, 0x7F11, 0x7F14, 0x7F39, 0x7F41, 0x7F22, 108, 108, 108, 108, 101, 104, 120, 109, 110, 115, 116, 121, 119, 112, 117, 111, 113, 114};
    static Uint32 last;
    Uint32 now = SDL_GetTicks();
    RECT v;
    int k = monkey_rand(1000), x, y;

    if (now - last < 4)
        return;
    last = now;
    w32_view(&v);
    x = v.left + monkey_rand(v.right - v.left);
    y = v.top + 20 + monkey_rand(v.bottom - v.top - 20);
    if (k < 300)
        w32_post_move(x, y);
    else if (k < 550)
        w32_post_click(x, y, 0);
    else if (k < 560)
        w32_post_click(x, y, 1);
    else if (k < 700)
        w32_post_key(keys[k % 8], 1), w32_post_key(keys[k % 8], 0);
    else if (k < 710)
        w32_post_char('a' + k % 26);
    else if (k < 713 && Game_Ready() && !w32_main_window->u.win.disabled) {      /* no menu behind the logo */
        WPARAM id = menu[monkey_rand(24)];
        if (w32_menu_enabled(w32_GetMenu(w32_main_window), (UINT)id))
            w32_PostMessage(w32_main_window, WM_COMMAND, id, 0);
    }
}

void port_check_quit(void)
{
    static int done;
    int i, ox = w32_main_window ? w32_main_window->u.win.x : 0, oy = w32_main_window ? w32_main_window->u.win.y : 0;

    if (monkey)
        monkey_step();
    for (i = 0; i < nevents; i++) {
        const char *c;
        if (events[i].done || SDL_GetTicks() - start < events[i].at)
            continue;
        events[i].done = 1;
        switch (events[i].kind) {
        case EV_KEY:
            fprintf(stderr, "odell: pressing key 0x%02x\n", (unsigned)events[i].vk);
            w32_post_key(events[i].vk, 1);
            w32_post_key(events[i].vk, 0);
            break;
        case EV_HOLD:
        case EV_RELEASE:
            w32_post_key(events[i].vk, events[i].kind == EV_HOLD);
            break;
        case EV_SHOT:
            if (save_bmp(events[i].text) == 0)
                fprintf(stderr, "odell: saved %s\n", events[i].text);
            break;
        case EV_CLICK:
        case EV_RCLICK:
            w32_post_click(events[i].x + ox, events[i].y + oy, events[i].kind == EV_RCLICK);
            break;
        case EV_DOWN:
            w32_post_down(events[i].x + ox, events[i].y + oy);
            break;
        case EV_MOVE:
            w32_post_move(events[i].x + ox, events[i].y + oy);
            break;
        case EV_FDOWN: case EV_FMOVE: case EV_FUP:      /* a finger, and another; in thousandths of the screen */
        case EV_GDOWN: case EV_GMOVE: case EV_GUP: {
            SDL_Event e;
            int k = events[i].kind - EV_FDOWN;
            memset(&e, 0, sizeof e);
            e.type = k % 3 == 0 ? SDL_FINGERDOWN : k % 3 == 1 ? SDL_FINGERMOTION : SDL_FINGERUP;
            e.tfinger.fingerId = 1 + k / 3;
            e.tfinger.x = events[i].x / 1000.0f;
            e.tfinger.y = events[i].y / 1000.0f;
            SDL_PushEvent(&e);
            break;
        }
        case EV_PAD: {          /* a gamepad's button, as SDL numbers them */
            SDL_Event e;
            memset(&e, 0, sizeof e);
            e.type = SDL_CONTROLLERBUTTONDOWN;
            e.cbutton.button = (Uint8)events[i].vk;
            SDL_PushEvent(&e);
            e.type = SDL_CONTROLLERBUTTONUP;
            SDL_PushEvent(&e);
            break;
        }
        case EV_TYPE:
            for (c = events[i].text; *c; c++)
                w32_post_char((unsigned char)*c);
            break;
        case EV_MENU:
            w32_PostMessage(w32_main_window, WM_COMMAND, events[i].vk, 0);
            break;
        case EV_SIZE:
            if (window)
                SDL_SetWindowSize(window, events[i].x, events[i].y);
            break;
        case EV_FOCUS: {      /* as the window manager would send it */
            SDL_Event e;
            memset(&e, 0, sizeof e);
            e.type = SDL_WINDOWEVENT;
            e.window.event = events[i].x ? SDL_WINDOWEVENT_FOCUS_GAINED : SDL_WINDOWEVENT_FOCUS_LOST;
            SDL_PushEvent(&e);
            break;
        }
        case EV_CLOSE: {      /* the window's close button */
            SDL_Event e;
            memset(&e, 0, sizeof e);
            e.type = SDL_QUIT;
            SDL_PushEvent(&e);
            break;
        }
        case EV_QUIT:
            exit(0);
        }
    }

    if (!shot_file || done || SDL_GetTicks() - start < shot_at)
        return;
    done = 1;
    if (save_bmp(shot_file) == 0)
        fprintf(stderr, "odell: saved %s\n", shot_file);
    else
        fprintf(stderr, "odell: cannot save %s: %s\n", shot_file, SDL_GetError());
    exit(0);
}

/* the scripted test options: an event kind each */
static int event_option(const char *opt)
{
    static const struct { const char *name; int kind; } opts[] = {
        {"--press", EV_KEY}, {"--shot", EV_SHOT}, {"--click", EV_CLICK},
        {"--rclick", EV_RCLICK}, {"--down", EV_DOWN}, {"--move", EV_MOVE},
        {"--fdown", EV_FDOWN}, {"--fmove", EV_FMOVE}, {"--fup", EV_FUP}, {"--gdown", EV_GDOWN},
        {"--gmove", EV_GMOVE}, {"--gup", EV_GUP}, {"--type", EV_TYPE},
        {"--menu", EV_MENU}, {"--pad", EV_PAD}, {"--size", EV_SIZE}, {"--hold", EV_HOLD},
        {"--release", EV_RELEASE}, {"--focus", EV_FOCUS}, {"--close", EV_CLOSE},
        {"--quit", EV_QUIT}};
    size_t i;

    for (i = 0; i < sizeof opts / sizeof opts[0]; i++)
        if (!strcmp(opt, opts[i].name))
            return opts[i].kind;
    return -1;
}

static void fail(const char *msg)
{
    fprintf(stderr, "odell: %s\n", msg);
    if (!headless)
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Odell Down Under", msg, NULL);
}

/* a 16-bit Windows program? The port was odell.exe once, which is ODELL.EXE too, to Windows. */
static int is_ne(FILE *f)
{
    unsigned char h[64], sig[2];
    long at;

    if (fread(h, 1, sizeof h, f) != sizeof h || h[0] != 'M' || h[1] != 'Z')
        return 0;
    at = h[60] | h[61] << 8 | (long)h[62] << 16;
    return h[63] == 0 && fseek(f, at, SEEK_SET) == 0 && fread(sig, 1, 2, f) == 2 && sig[0] == 'N' && sig[1] == 'E';
}

/* dir/ODELL.EXE, in upper or lower case */
static int find_exe(const char *dir, char *path, size_t n)
{
    static const char *const names[] = {"ODELL.EXE", "odell.exe", "Odell.exe"};
    size_t i;
    FILE *f;

    for (i = 0; i < sizeof names / sizeof names[0]; i++) {
        snprintf(path, n, "%s/%s", dir, names[i]);
        if ((f = fopen(path, "rb")) != NULL) {
            int ok = is_ne(f);
            fclose(f);
            if (ok)
                return 1;
        }
    }
    return 0;
}

/* the game's folder: the current folder or the program's, or a gamefiles folder in either */
static int find_game(const char **game, char *path, size_t n)
{
    static char found[1024];
    static const char *const subs[] = {"", "/gamefiles"};
    char *base = SDL_GetBasePath();
    const char *roots[2];
    size_t r, i;
    int ok = 0;

    roots[0] = ".";
    roots[1] = base;
    for (r = 0; r < 2 && !ok; r++)
        for (i = 0; roots[r] && i < sizeof subs / sizeof subs[0] && !ok; i++) {
            size_t len;
            snprintf(found, sizeof found, "%s%s", roots[r], subs[i]);
            len = strlen(found);
            if (len > 1 && (found[len - 1] == '/' || found[len - 1] == '\\'))
                found[len - 1] = 0;         /* SDL's base path ends in a slash */
            ok = find_exe(found, path, n);
        }
    SDL_free(base);
    if (ok)
        *game = found;
    return ok;
}

int main(int argc, char **argv)
{
    const char *game = getenv("ODELL_DIR");
    const char *sets[16];
    char exe_path[1200], err[400], *pref;
    int i, kind, nsets = 0, speed = 0;

    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--game") && i + 1 < argc)
            game = argv[++i];
        else if (!strcmp(argv[i], "--fullscreen"))
            fullscreen = 1;
        else if (!strcmp(argv[i], "--headless"))
            headless = 1;
        else if (!strcmp(argv[i], "--screenshot") && i + 1 < argc)
            shot_file = argv[++i];
        else if (!strcmp(argv[i], "--after") && i + 1 < argc)
            shot_at = (Uint32)atoi(argv[++i]);
        else if ((kind = event_option(argv[i])) >= 0 && i + 1 < argc &&
                 add_event(kind, argv[i + 1]))
            i++;
        else if (!strcmp(argv[i], "--speed") && i + 1 < argc)
            speed = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--set") && i + 1 < argc && nsets < 16)
            sets[nsets++] = argv[++i];
        else if (!strcmp(argv[i], "--random") && i + 1 < argc) {
            monkey = 1;
            monkey_seed = (unsigned)atoi(argv[++i]);
        } else if (!strcmp(argv[i], "--scale") && i + 1 < argc)
            scale = atoi(argv[++i]) > 0 ? atoi(argv[i]) : 1;
        else {
            fprintf(stderr, "usage: %s [--game DIR] [--fullscreen] [--headless] [--screenshot FILE.bmp] "
                            "[--after MS] [--scale N] [--press KEY@MS]... (see port_main.c)\n", argv[0]);
            return 2;
        }
    }
#ifdef __ANDROID__
    /* the files the app's setup screen copied (android/) */
    static char android_game[1024];
    if (!game && SDL_AndroidGetInternalStoragePath()) {
        snprintf(android_game, sizeof android_game, "%s/gamefiles",
                 SDL_AndroidGetInternalStoragePath());
        game = android_game;
    }
#endif
    if (!(game ? find_exe(game, exe_path, sizeof exe_path) : find_game(&game, exe_path, sizeof exe_path))) {
        fail("The game files were not found.\n\n"
             "Put the files of Odell Down Under (ODELL.EXE, the DLL files and the MID files) "
             "in the gamefiles folder next to the program, or next to the program itself.");
        return 1;
    }
    if (ne_open_all(game, err, sizeof err)) {
#ifdef __ANDROID__
        strncat(err, "\n\nTo choose other files, hold the game's icon on the home screen and tap Game files.",
                sizeof err - strlen(err) - 1);
#endif
        fail(err);
        return 1;
    }
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");      /* touch.c makes them */
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    if (SDL_Init(SDL_INIT_EVENTS | SDL_INIT_TIMER | (headless ? 0 : SDL_INIT_VIDEO)) < 0) {
        fprintf(stderr, "odell: %s\n", SDL_GetError());
        return 1;
    }
    pref = SDL_GetPrefPath("", "Odell Down Under");
    w32_set_dirs(game, pref ? pref : ".");
    port_settings_load(pref ? pref : ".");
    for (i = 0; i < nsets; i++)
        if (!port_setting(sets[i]))
            fprintf(stderr, "odell: no such setting: %s\n", sets[i]);
    if (speed > 0)
        port_settings.speed = speed;
    if (!headless) {
        SDL_DisplayMode dm;
#ifdef __ANDROID__
        fullscreen = 1;
#else
        if (getenv("SteamDeck") && atoi(getenv("SteamDeck")))
            fullscreen = 1;
#endif
        if (port_settings.fullscreen)
            fullscreen = 1;
        if (!scale) {           /* the largest whole number of times that fits with room to spare */
            scale = 2;
            if (SDL_GetDesktopDisplayMode(0, &dm) == 0)
                for (scale = 1; 512 * (scale + 1) <= dm.w * 9 / 10 && 362 * (scale + 1) <= dm.h * 9 / 10; scale++)
                    ;
        }
        window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                  512 * scale, 362 * scale,
                                  SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI |
                                  (fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
        renderer = window ? SDL_CreateRenderer(window, -1, 0) : NULL;
        if (!renderer) {
            fprintf(stderr, "odell: %s\n", SDL_GetError());
            return 1;
        }
#if !defined _WIN32 && !defined __ANDROID__     /* these have it from the program (res/odell.rc) and the app */
        {
            SDL_Surface *icon = SDL_CreateRGBSurfaceWithFormatFrom((void *)icon_rgba, ICON_SIZE, ICON_SIZE, 32,
                                                                   ICON_SIZE * 4, SDL_PIXELFORMAT_RGBA32);
            SDL_SetWindowIcon(window, icon);
            SDL_FreeSurface(icon);
        }
#endif
    }
    if (!headless)
        sound_init(game);
    start = SDL_GetTicks();
    i = game_WinMain(w16_LoadLibrary("ODELL.EXE"), 0, "", SW_SHOWNORMAL);
    sound_quit();
    return i;
}
