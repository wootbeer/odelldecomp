/* port_main.c: the port's main. Finds the game's files, checks them, opens the SDL
 * window and runs the game's own WinMain. The game draws into one 8-bit screen with a hardware
 * palette (w32_gdi.c); this file shows it.
 *
 *   odell [--game DIR] [--fullscreen] [--headless] [--scale N] [--screenshot FILE.bmp] [--after MS]
 *            [--press KEY@MS] [--hold KEY@MS] [--release KEY@MS] [--shot FILE.bmp@MS]
 *            [--click X,Y@MS] [--rclick X,Y@MS] [--move X,Y@MS] [--type TEXT@MS]
 *            [--menu ID@MS] [--size WxH@MS] [--focus in|out@MS] [--close MS] [--quit MS]
 *
 * DIR holds the game's files; without --game, ODELL_DIR, then the
 * current folder and the program's folder, or a gamefiles folder in them.
 * --fullscreen starts in full screen (always on the Steam Deck); F11 or Alt+Enter switches.
 * --headless opens no window, for tests. --screenshot saves the screen after MS
 * milliseconds (default 3000) and quits.
 * --speed N runs the game's clock N times as fast. --random SEED plays by itself, clicking anywhere, for tests.
 * The rest script a test, MS milliseconds after the start: keys are F1-F12, LEFT, RIGHT, UP,
 * DOWN, RETURN, ESCAPE, SPACE, TAB, BACK, DELETE, ALT, or a letter or digit. --shot saves the
 * window's inside and goes on, X,Y are pixels of the game's window, menu bar included, --menu sends a menu command (its IDM_ number), --focus makes the window
 * lose or regain the focus, --close presses the window's close button.
 */
#include <ctype.h>

#include <SDL.h>

#include "w32_internal.h"
#include "ne.h"
#include "sound.h"

int16_t game_WinMain(uint16_t, uint16_t, char *, int16_t);
uint16_t w16_LoadLibrary(const char *);

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static int tex_w, tex_h;
static int headless;
static int monkey;
static unsigned monkey_seed;
static const char *shot_file;
static Uint32 shot_at = 3000, start;
static int scale;               /* the window's size at the start, in times the game's */
static int fullscreen;          /* the game's screen is scaled to the display (always on Android) */
static char title[128] = "Odell Down Under";

enum { EV_KEY, EV_SHOT, EV_CLICK, EV_RCLICK, EV_MOVE, EV_TYPE, EV_MENU, EV_SIZE, EV_FOCUS, EV_HOLD, EV_RELEASE, EV_CLOSE, EV_QUIT };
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
    case EV_MOVE:
    case EV_SIZE:
        if (sscanf(arg, kind == EV_SIZE ? "%dx%d" : "%d,%d", &events[nevents].x,
                   &events[nevents].y) != 2)
            return 0;
        break;
    case EV_MENU:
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
    shown.x = (w - shown.w) / 2;
    shown.y = (h - shown.h) / 2;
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
#endif
}

void port_set_title(const char *t)
{
    snprintf(title, sizeof title, "%s", t);
    if (window)
        SDL_SetWindowTitle(window, title);
}

static void to_rgb(Uint32 *out, int pitch, const RECT *v)
{
    Uint32 pal[256];
    int x, y;

    for (x = 0; x < 256; x++)
        pal[x] = 0xff000000u | (Uint32)w32_syspal[x].peRed << 16 |
                 (Uint32)w32_syspal[x].peGreen << 8 | w32_syspal[x].peBlue;
    for (y = v->top; y < v->bottom; y++, out += pitch / 4)
        for (x = v->left; x < v->right; x++)
            out[x - v->left] = pal[w32_screen[(size_t)y * w32_screen_w + x]];
}

static int save_bmp(const char *path)
{
    SDL_Surface *s;
    RECT v;
    int r;

    w32_view(&v);
    s = SDL_CreateRGBSurfaceWithFormat(0, v.right - v.left, v.bottom - v.top, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!s)
        return -1;
    SDL_LockSurface(s);
    to_rgb((Uint32 *)s->pixels, s->pitch, &v);
    SDL_UnlockSurface(s);
    r = SDL_SaveBMP(s, path);
    SDL_FreeSurface(s);
    return r;
}

/* The picture is enlarged a whole number of times first, with sharp pixels, and then smoothly to the window's size:
 * pixels stay crisp and even at any size. */
void port_present(void)
{
    static SDL_Texture *big;
    static int big_w, big_h;
    static Uint32 last;
    Uint32 now = SDL_GetTicks();
    void *pixels;
    int pitch, vw, vh, k;

    if (headless || !window || !w32_screen || now - last < 15)
        return;
    last = now;
    layout();
    vw = view.right - view.left;
    vh = view.bottom - view.top;
    if (tex_w != vw || tex_h != vh) {
        if (texture)
            SDL_DestroyTexture(texture);
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
        texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, vw, vh);
        tex_w = vw;
        tex_h = vh;
    }
    if (SDL_LockTexture(texture, NULL, &pixels, &pitch) == 0) {
        to_rgb((Uint32 *)pixels, pitch, &view);
        SDL_UnlockTexture(texture);
    }
    k = (shown.h + vh - 1) / vh;
    if (shown.w % vw || shown.h % vh) {
        if (big_w != vw * k || big_h != vh * k) {
            if (big)
                SDL_DestroyTexture(big);
            SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
            big = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, vw * k, vh * k);
            big_w = vw * k;
            big_h = vh * k;
        }
        if (big && SDL_SetRenderTarget(renderer, big) == 0) {
            SDL_RenderCopy(renderer, texture, NULL, NULL);
            SDL_SetRenderTarget(renderer, NULL);
        }
    }
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, (shown.w % vw || shown.h % vh) && big ? big : texture, NULL, &shown);
    SDL_RenderPresent(renderer);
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
    static const WPARAM menu[] = {108, 108, 108, 108, 101, 104, 120, 109, 110, 115, 116, 121, 119, 112, 117, 111, 113, 114};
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
    else if (k < 713 && !w32_main_window->u.win.disabled) {
        WPARAM id = menu[monkey_rand(18)];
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
        case EV_MOVE:
            w32_post_move(events[i].x + ox, events[i].y + oy);
            break;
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
        {"--rclick", EV_RCLICK}, {"--move", EV_MOVE}, {"--type", EV_TYPE},
        {"--menu", EV_MENU}, {"--size", EV_SIZE}, {"--hold", EV_HOLD},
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

/* dir/ODELL.EXE, in upper or lower case */
static int find_exe(const char *dir, char *path, size_t n)
{
    static const char *const names[] = {"ODELL.EXE", "odell.exe", "Odell.exe"};
    size_t i;
    FILE *f;

    for (i = 0; i < sizeof names / sizeof names[0]; i++) {
        snprintf(path, n, "%s/%s", dir, names[i]);
        if ((f = fopen(path, "rb")) != NULL) {
            fclose(f);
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
    char exe_path[1200], err[256], *pref;
    int i, kind;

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
            w16_speed = atoi(argv[++i]) > 0 ? atoi(argv[i]) : 1;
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
             "next to the program or in a gamefiles folder next to it, or give the folder with --game.");
        return 1;
    }
    if (ne_open_all(game, err, sizeof err)) {
        fail(err);
        return 1;
    }
    if (SDL_Init(SDL_INIT_EVENTS | SDL_INIT_TIMER | (headless ? 0 : SDL_INIT_VIDEO)) < 0) {
        fprintf(stderr, "odell: %s\n", SDL_GetError());
        return 1;
    }
    pref = SDL_GetPrefPath("", "Odell Down Under");
    w32_set_dirs(game, pref ? pref : ".");
    if (!headless) {
        SDL_DisplayMode dm;
#ifdef __ANDROID__
        fullscreen = 1;
#else
        if (getenv("SteamDeck") && atoi(getenv("SteamDeck")))
            fullscreen = 1;
#endif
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
    }
    if (!headless)
        sound_init(game);
    start = SDL_GetTicks();
    i = game_WinMain(w16_LoadLibrary("ODELL.EXE"), 0, "", SW_SHOWNORMAL);
    sound_quit();
    return i;
}
