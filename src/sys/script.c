/* script.c: the test options. They play the game from the command line and save screenshots.
 *
 *   --press KEY@MS   --hold KEY@MS   --release KEY@MS   --type TEXT@MS
 *   --click X,Y@MS   --rclick X,Y@MS   --down X,Y@MS   --move X,Y@MS
 *   --fdown X,Y@MS   --fmove X,Y@MS   --fup X,Y@MS   (a finger; --gdown, --gmove, --gup: a second one)
 *   --menu ID@MS   --pad N@MS   --size WxH@MS   --focus in|out@MS   --shot FILE.bmp@MS
 *   --close MS   --quit MS   --random SEED
 *   --screenshot FILE.bmp [--after MS]   saves the screen (after 3000 ms if not said) and quits
 *
 * MS is milliseconds after the start. Keys: F1-F12, LEFT, RIGHT, UP, DOWN, RETURN, ESCAPE, SPACE, TAB, BACK, DELETE,
 * ALT, a letter or a digit. X,Y are pixels of the game's window, menu bar included; for fingers, thousandths of the
 * screen. --menu takes a menu command's number, --pad an SDL gamepad button's. --random plays by itself.
 */
#include <ctype.h>

#include "w32_internal.h"

enum { EV_PRESS, EV_HOLD, EV_RELEASE, EV_TYPE, EV_CLICK, EV_RCLICK, EV_DOWN, EV_MOVE, EV_FDOWN, EV_FMOVE, EV_FUP,
       EV_GDOWN, EV_GMOVE, EV_GUP, EV_MENU, EV_PAD, EV_SIZE, EV_FOCUS, EV_SHOT, EV_CLOSE, EV_QUIT, KINDS };

static const char *const options[KINDS] = {
    "--press", "--hold", "--release", "--type", "--click", "--rclick", "--down", "--move", "--fdown", "--fmove", "--fup",
    "--gdown", "--gmove", "--gup", "--menu", "--pad", "--size", "--focus", "--shot", "--close", "--quit"};

#define MAX_EVENTS 256
static struct {
    int kind, done;
    Uint32 at;
    WPARAM vk;                  /* the key; EV_MENU, EV_PAD: the number */
    int x, y;                   /* EV_SIZE: width, height; EV_FOCUS: x is 1 for in */
    char text[256];             /* EV_TYPE; EV_SHOT: the file */
} events[MAX_EVENTS];
static int nevents;

static const char *shot_file;
static Uint32 shot_at = 3000, start;
static int random_player;
static unsigned random_seed;

static WPARAM key_named(const char *s, size_t len)
{
    static const struct { const char *name; WPARAM vk; } names[] = {
        {"LEFT", VK_LEFT}, {"RIGHT", VK_RIGHT}, {"UP", VK_UP}, {"DOWN", VK_DOWN},
        {"RETURN", VK_RETURN}, {"ESCAPE", VK_ESCAPE}, {"SPACE", VK_SPACE}, {"TAB", VK_TAB},
        {"BACK", VK_BACK}, {"DELETE", VK_DELETE}, {"ALT", VK_MENU}};
    size_t i;

    if (len == 1 && isalnum((unsigned char)s[0]))
        return (WPARAM)toupper((unsigned char)s[0]);
    if (toupper((unsigned char)s[0]) == 'F' && len <= 3 && atoi(s + 1) >= 1 && atoi(s + 1) <= 12)
        return VK_F1 + atoi(s + 1) - 1;
    for (i = 0; i < sizeof names / sizeof names[0]; i++)
        if (strlen(names[i].name) == len && !strncasecmp(s, names[i].name, len))
            return names[i].vk;
    return 0;
}

static int add_event(int kind, const char *arg)
{
    int bare = kind == EV_QUIT || kind == EV_CLOSE;     /* only the time, no '@' */
    const char *at = bare ? arg : strrchr(arg, '@');
    size_t len;

    if (!at || nevents == MAX_EVENTS)
        return 0;
    len = (size_t)(at - arg);
    memset(&events[nevents], 0, sizeof events[0]);
    events[nevents].kind = kind;
    events[nevents].at = (Uint32)atoi(bare ? arg : at + 1);
    switch (kind) {
    case EV_CLOSE:
    case EV_QUIT:
        break;
    case EV_PRESS:
    case EV_HOLD:
    case EV_RELEASE:
        if ((events[nevents].vk = key_named(arg, len)) == 0)
            return 0;
        break;
    case EV_MENU:
    case EV_PAD:
        events[nevents].vk = (WPARAM)atoi(arg);
        break;
    case EV_FOCUS:
        events[nevents].x = len == 2 && !strncasecmp(arg, "in", 2);
        if (!events[nevents].x && !(len == 3 && !strncasecmp(arg, "out", 3)))
            return 0;
        break;
    case EV_SHOT:
    case EV_TYPE:
        if (len >= sizeof events[0].text)
            return 0;
        memcpy(events[nevents].text, arg, len);
        break;
    default:
        if (sscanf(arg, kind == EV_SIZE ? "%dx%d" : "%d,%d", &events[nevents].x, &events[nevents].y) != 2)
            return 0;
    }
    nevents++;
    return 1;
}

int script_option(const char *option, const char *arg)
{
    int i;

    for (i = 0; i < KINDS; i++)
        if (!strcmp(option, options[i]))
            return add_event(i, arg);
    if (!strcmp(option, "--screenshot"))
        shot_file = arg;
    else if (!strcmp(option, "--after"))
        shot_at = (Uint32)atoi(arg);
    else if (!strcmp(option, "--random")) {
        random_player = 1;
        random_seed = (unsigned)atoi(arg);
    } else
        return 0;
    return 1;
}

void script_start(void) { start = SDL_GetTicks(); }

static int random_below(int n)
{
    random_seed = random_seed * 1103515245u + 12345;
    return (int)((random_seed >> 16 & 0x7fff) % (unsigned)n);
}

/* a menu command, if a player could choose it now: not when it is grey, or behind a dialog */
static void choose(WPARAM id)
{
    if (!w32_main_window->u.win.disabled && w32_menu_enabled(w32_GetMenu(w32_main_window), (UINT)id))
        w32_PostMessage(w32_main_window, WM_COMMAND, id, 0);
}

/* moves, clicks and keys at random, and a menu command now and then */
static void play_randomly(void)
{
    static const WPARAM keys[] = {VK_RETURN, VK_ESCAPE, VK_SPACE, VK_TAB, VK_DOWN, VK_UP, VK_LEFT, VK_RIGHT};
    /* the port's (port.c) and the game's; a new game (108) often, and not Exit (105) */
    static const WPARAM menu[] = {0x7F10, 0x7F11, 0x7F14, 0x7F70, 0x7F72, 0x7F72, 0x7F39, 0x7F41, 0x7F22, 108, 108, 108,
                                  108, 101, 104, 120, 109, 110, 115, 116, 121, 119, 112, 117, 111, 113, 114};
    static Uint32 last;
    Uint32 now = SDL_GetTicks();
    RECT v;
    int k = random_below(1000), x, y;

    if (now - last < 4)
        return;
    last = now;
    w32_view(&v);
    x = v.left + random_below(v.right - v.left);
    y = v.top + 20 + random_below(v.bottom - v.top - 20);
    if (k < 300)
        w32_post_move(x, y);
    else if (k < 550)
        w32_post_click(x, y, 0);
    else if (k < 560)
        w32_post_click(x, y, 1);
    else if (k < 700) {
        w32_post_key(keys[k % 8], 1);
        w32_post_key(keys[k % 8], 0);
    } else if (k < 710)
        w32_post_char('a' + k % 26);
    else if (k < 713 && Game_Ready()) {      /* no menu behind the logo */
        choose(menu[random_below(sizeof menu / sizeof menu[0])]);
    }
}

static int screenshot(const char *file)
{
    int ok = display_save(file);

    if (ok)
        fprintf(stderr, "odell: saved %s\n", file);
    else
        fprintf(stderr, "odell: cannot save %s: %s\n", file, SDL_GetError());
    return ok;
}

static void play(int i)
{
    int x = events[i].x, y = events[i].y, kind = events[i].kind;
    int left = w32_main_window ? w32_main_window->u.win.x : 0, top = w32_main_window ? w32_main_window->u.win.y : 0;
    const char *c;
    SDL_Event e;

    memset(&e, 0, sizeof e);
    switch (kind) {
    case EV_PRESS:
        fprintf(stderr, "odell: pressing key 0x%02x\n", (unsigned)events[i].vk);
        w32_post_key(events[i].vk, 1);
        w32_post_key(events[i].vk, 0);
        break;
    case EV_HOLD:
    case EV_RELEASE:
        w32_post_key(events[i].vk, kind == EV_HOLD);
        break;
    case EV_TYPE:
        for (c = events[i].text; *c; c++)
            w32_post_char((unsigned char)*c);
        break;
    case EV_CLICK:
    case EV_RCLICK:
        w32_post_click(left + x, top + y, kind == EV_RCLICK);
        break;
    case EV_DOWN:
        w32_post_down(left + x, top + y);
        break;
    case EV_MOVE:
        w32_post_move(left + x, top + y);
        break;
    case EV_FDOWN: case EV_FMOVE: case EV_FUP:
    case EV_GDOWN: case EV_GMOVE: case EV_GUP:
        e.type = kind == EV_FDOWN || kind == EV_GDOWN ? SDL_FINGERDOWN
                 : kind == EV_FMOVE || kind == EV_GMOVE ? SDL_FINGERMOTION : SDL_FINGERUP;
        e.tfinger.fingerId = kind < EV_GDOWN ? 1 : 2;
        e.tfinger.x = x / 1000.0f;
        e.tfinger.y = y / 1000.0f;
        SDL_PushEvent(&e);
        break;
    case EV_MENU:
        if (w32_main_window)
            choose(events[i].vk);
        break;
    case EV_PAD:
        e.type = SDL_CONTROLLERBUTTONDOWN;
        e.cbutton.button = (Uint8)events[i].vk;
        SDL_PushEvent(&e);
        e.type = SDL_CONTROLLERBUTTONUP;
        SDL_PushEvent(&e);
        break;
    case EV_SIZE:
        display_resize(x, y);
        break;
    case EV_FOCUS:
        e.type = SDL_WINDOWEVENT;
        e.window.event = x ? SDL_WINDOWEVENT_FOCUS_GAINED : SDL_WINDOWEVENT_FOCUS_LOST;
        SDL_PushEvent(&e);
        break;
    case EV_SHOT:
        screenshot(events[i].text);
        break;
    case EV_CLOSE:
        e.type = SDL_QUIT;
        SDL_PushEvent(&e);
        break;
    case EV_QUIT:
        exit(0);
    }
}

void script_step(void)
{
    int i;

    if (random_player)
        play_randomly();
    for (i = 0; i < nevents; i++)
        if (!events[i].done && SDL_GetTicks() - start >= events[i].at) {
            events[i].done = 1;
            play(i);
        }
    if (shot_file && SDL_GetTicks() - start >= shot_at)
        exit(screenshot(shot_file) ? 0 : 1);
}
