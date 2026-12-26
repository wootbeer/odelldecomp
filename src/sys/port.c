/* port.c: the port's settings (port.ini in the user's folder), the Port menu, keys, gamepads, and the short notes
 * shown over the game. */
#include <SDL.h>

#include "w32_internal.h"
#include "sound.h"

#ifdef __ANDROID__
PortSettings port_settings = {0, 0, 0, 1, 1, 1, 1, 0, 1};
#else
PortSettings port_settings = {0, 0, 0, 1, 1, 1, 1, 0, 0};
#endif

/* --- actions ------------------------------------------------------------------------------- */

enum { ACT_LEFT, ACT_RIGHT, ACT_UP, ACT_DOWN, ACT_BITE, ACT_SPECIAL, ACT_INFO, ACT_CLICK, ACT_WHOLE, ACT_SCROLL,
       ACT_NEARER, ACT_FARTHER, ACT_FAST, ACT_REWIND, ACT_SAVE, ACT_LOAD, ACT_MENU, ACTIONS };

enum { PAD_NONE = -1, PAD_LT = 100, PAD_RT = 101 };     /* or an SDL_CONTROLLER_BUTTON */

static const struct {
    const char *name, *label;
    SDL_Keycode key, key2;
    int pad;
} defaults[ACTIONS] = {
    {"left", "Swim left", SDLK_LEFT, SDLK_a, SDL_CONTROLLER_BUTTON_DPAD_LEFT},
    {"right", "Swim right", SDLK_RIGHT, SDLK_d, SDL_CONTROLLER_BUTTON_DPAD_RIGHT},
    {"up", "Swim up", SDLK_UP, SDLK_w, SDL_CONTROLLER_BUTTON_DPAD_UP},
    {"down", "Swim down", SDLK_DOWN, SDLK_s, SDL_CONTROLLER_BUTTON_DPAD_DOWN},
    {"bite", "Bite the nearest", SDLK_RETURN, SDLK_e, SDL_CONTROLLER_BUTTON_A},
    {"special", "Special ability", SDLK_SPACE, 0, SDL_CONTROLLER_BUTTON_X},
    {"info", "Info / Continue", SDLK_ESCAPE, 0, SDL_CONTROLLER_BUTTON_B},
    {"click", "Click", 0, 0, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER},
    {"whole", "Whole reef", SDLK_F7, 0, SDL_CONTROLLER_BUTTON_Y},
    {"scroll", "Scrolling reef", SDLK_F8, 0, SDL_CONTROLLER_BUTTON_LEFTSHOULDER},
    {"nearer", "Camera nearer", SDLK_EQUALS, SDLK_KP_PLUS, SDL_CONTROLLER_BUTTON_RIGHTSTICK},
    {"farther", "Camera farther", SDLK_MINUS, SDLK_KP_MINUS, SDL_CONTROLLER_BUTTON_LEFTSTICK},
    {"fast", "Fast-forward", SDLK_TAB, 0, PAD_RT},
    {"rewind", "Rewind", SDLK_BACKSPACE, 0, PAD_LT},
    {"save", "Save state 1", SDLK_F5, 0, PAD_NONE},
    {"load", "Load state 1", SDLK_F9, 0, PAD_NONE},
    {"menu", "Menu", SDLK_F10, 0, SDL_CONTROLLER_BUTTON_START},
};

enum { BY_KEY = 1, BY_PAD = 2, BY_FINGER = 4 };

static struct {
    SDL_Keycode key, key2;
    int pad;
    int held;                   /* BY_... */
} act[ACTIONS];

static int listening = -1;      /* the action that waits for a new key, in the Controls dialog */
static float stick_x, stick_y, look_x, look_y;  /* -1 to 1 */
static int steered;             /* 1: keys or a stick were used last; 0: the pointer */
static int pad_points;          /* in dialogs: 1: the right stick was used last; 0: the arrows */

void port_actions_reset(void)
{
    int i;

    for (i = 0; i < ACTIONS; i++) {
        act[i].key = defaults[i].key;
        act[i].key2 = defaults[i].key2;
        act[i].pad = defaults[i].pad;
    }
}

int port_action_count(void) { return ACTIONS; }
const char *port_action_name(int i) { return defaults[i].name; }

static const char *pad_name(int pad)
{
    static const char *const names[] = {"A", "B", "X", "Y", "Back", "Guide", "Start", "L stick", "R stick", "LB", "RB",
                                        "D-pad up", "D-pad down", "D-pad left", "D-pad right", "extra", "paddle 1",
                                        "paddle 2", "paddle 3", "paddle 4", "touchpad"};
    if (pad == PAD_LT)
        return "LT";
    if (pad == PAD_RT)
        return "RT";
    return pad >= 0 && pad < (int)(sizeof names / sizeof names[0]) ? names[pad] : "";
}

/* "Swim left: Left, A, D-pad left", "Bite the nearest: Return, E, pad A" */
const char *port_action_text(int i, char *buf, int n)
{
    const char *names[3];
    int k, some = 0;
    size_t at;

    names[0] = act[i].key ? SDL_GetKeyName(act[i].key) : "";
    names[1] = act[i].key2 ? SDL_GetKeyName(act[i].key2) : "";
    names[2] = pad_name(act[i].pad);
    snprintf(buf, (size_t)n, "%s: ", defaults[i].label);
    for (k = 0; k < 3; k++) {
        if (!*names[k])
            continue;
        at = strlen(buf);
        snprintf(buf + at, (size_t)n - at, "%s%s%s", some ? ", " : "",
                 k == 2 && strncmp(names[k], "D-pad", 5) ? "pad " : "", names[k]);
        some = 1;
    }
    if (!some) {
        at = strlen(buf);
        snprintf(buf + at, (size_t)n - at, "-");
    }
    return buf;
}

/* --- settings ------------------------------------------------------------------------------ */

static char dir[1024];
static int loaded;

static const struct { const char *name; int *at, least, most; } values[] = {
    {"fullscreen", &port_settings.fullscreen, 0, 1},
    {"scaling", &port_settings.scaling, 0, 2},
    {"filter", &port_settings.filter, 0, 2},
    {"text", &port_settings.text, 0, 1},
    {"wide", &port_settings.wide, 0, 2},
    {"shape", &port_settings.shape, 0, 5},
    {"hidebar", &port_settings.hide_bar, 0, 1},
    {"speed", &port_settings.speed, 1, 4},
    {"reef", &reef_view, 0, 2},
    {"zoom", &reef_zoom, 0, REEF_ZOOMS - 1},
    {"smooth", &reef_smooth, 0, 1},
    {"blend", &reef_blend, 0, 1},
    {"mark", &reef_mark, 0, 1},
    {"touch", &port_settings.touch, 0, 2},
    {"volume", &sound_settings.master, 0, 100},
    {"effects", &sound_settings.effects, 0, 100},
    {"music", &sound_settings.music, 0, 100},
};

#define VALUES (int)(sizeof values / sizeof values[0])

int port_setting(const char *line)
{
    const char *eq = strchr(line, '=');
    size_t n = eq ? (size_t)(eq - line) : 0;
    int i, v;

    if (!eq)
        return 0;
    v = atoi(eq + 1);
    for (i = 0; i < VALUES; i++)
        if (strlen(values[i].name) == n && !strncmp(values[i].name, line, n)) {
            *values[i].at = v < values[i].least ? values[i].least : v > values[i].most ? values[i].most : v;
            reef_native = port_settings.wide == 2;
            return 1;
        }
    for (i = 0; i < ACTIONS; i++)       /* key.left=1073741904,97,13 */
        if (n == strlen(defaults[i].name) + 4 && !strncmp(line, "key.", 4) &&
            !strncmp(line + 4, defaults[i].name, n - 4)) {
            int k, k2, p;

            if (sscanf(eq + 1, "%d,%d,%d", &k, &k2, &p) != 3)
                return 0;
            act[i].key = k;
            act[i].key2 = k2;
            act[i].pad = p;
            return 1;
        }
    return 0;
}

void port_set_value(const char *name, int v)
{
    int i;

    for (i = 0; i < VALUES; i++)
        if (!strcmp(values[i].name, name))
            *values[i].at = v;
    reef_native = port_settings.wide == 2;
}

/* What port.ini has, and what this run started with. They differ where the command line set something: that is only
 * written when the player changes it. */
static struct { int value[VALUES]; int key[ACTIONS][3]; } in_file, at_start;

static void act_get(int i, int k[3])
{
    k[0] = act[i].key;
    k[1] = act[i].key2;
    k[2] = act[i].pad;
}

void port_settings_once(void)
{
    int i;

    for (i = 0; i < VALUES; i++)
        at_start.value[i] = *values[i].at;
    for (i = 0; i < ACTIONS; i++)
        act_get(i, at_start.key[i]);
}

static void save(void)
{
    int k[3];
    char path[1100];
    FILE *f;
    int i;

    if (!loaded)
        return;
    snprintf(path, sizeof path, "%s/port.ini", dir);
    if ((f = fopen(path, "w")) == NULL)
        return;
    for (i = 0; i < VALUES; i++) {
        if (*values[i].at != at_start.value[i])
            in_file.value[i] = at_start.value[i] = *values[i].at;
        fprintf(f, "%s=%d\n", values[i].name, in_file.value[i]);
    }
    for (i = 0; i < ACTIONS; i++) {
        act_get(i, k);
        if (memcmp(k, at_start.key[i], sizeof k)) {
            memcpy(at_start.key[i], k, sizeof k);
            memcpy(in_file.key[i], k, sizeof k);
        }
        memcpy(k, in_file.key[i], sizeof k);
        if (k[0] != (int)defaults[i].key || k[1] != (int)defaults[i].key2 || k[2] != defaults[i].pad)
            fprintf(f, "key.%s=%d,%d,%d\n", defaults[i].name, k[0], k[1], k[2]);
    }
    fclose(f);
}

void port_settings_load(const char *d)
{
    char path[1100], line[200];
    FILE *f;
    int i;

    snprintf(dir, sizeof dir, "%s", d);
    port_actions_reset();
    for (i = 0; i < VALUES; i++)
        *values[i].at = at_start.value[i];
    snprintf(path, sizeof path, "%s/port.ini", dir);
    if ((f = fopen(path, "r")) != NULL) {
        while (fgets(line, sizeof line, f))
            port_setting(line);
        fclose(f);
    }
    port_settings_once();
    in_file = at_start;
    loaded = 1;
}

const char *port_state_file(int slot)
{
    static char path[1100];

    snprintf(path, sizeof path, "%s/state%d.ods", dir, slot);
    return path;
}

/* --- notes --------------------------------------------------------------------------------- */

static HWND note;
static Uint32 note_until;
static char note_text[80];

static LRESULT note_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC dc;
        RECT r;

        w32_BeginPaint(h, &ps);
        dc = w32_GetDC(h);
        w32_GetClientRect(h, &r);
        w32_fill(dc, &r, DARK);
        w32_SetBkMode(dc, TRANSPARENT);
        w32_SetTextColor(dc, HILITE);
        w32_DrawText(dc, note_text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        w32_ReleaseDC(h, dc);
        w32_EndPaint(h, &ps);
        return 0;
    }
    if (msg == WM_ERASEBKGND)
        return 1;
    return w32_DefWindowProc(h, msg, wp, lp);
}

void port_note(const char *text)
{
    static int made;
    RECT r, c;
    HDC dc;

    if (!w32_main_window)
        return;
    if (!made) {
        WNDCLASS wc;
        memset(&wc, 0, sizeof wc);
        wc.lpfnWndProc = note_proc;
        wc.lpszClassName = "#note";
        w32_RegisterClass(&wc);
        made = 1;
    }
    note_until = SDL_GetTicks() + 1500;
    if (note && w32_IsWindow(note)) {
        if (!strcmp(text, note_text))
            return;
        w32_DestroyWindow(note);
    }
    snprintf(note_text, sizeof note_text, "%s", text);
    dc = w32_GetDC(w32_main_window);
    c.left = c.top = c.bottom = 0;
    c.right = 1000;
    w32_DrawText(dc, note_text, -1, &c, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
    w32_ReleaseDC(w32_main_window, dc);
    w32_client_rect_screen(w32_main_window, &r);
    note = w32_CreateWindowEx(0, "#note", "", WS_POPUP, r.left + 256 - c.right / 2 - 8, r.top + 6, c.right + 16, 20,
                              w32_main_window, NULL, NULL, NULL);
    w32_ShowWindow(note, SW_SHOW);
}

static void note_step(void)
{
    if (note && (Sint32)(SDL_GetTicks() - note_until) > 0) {
        if (w32_IsWindow(note))
            w32_DestroyWindow(note);
        note = NULL;
    }
}

/* --- the menu ------------------------------------------------------------------------------ */

enum { P_WHOLE = 0x7F10, P_SCROLL, P_SMOOTH, P_FULL, P_REWIND, P_CONTROLS, P_BITE, P_NEARER, P_FARTHER, P_BLEND, P_MARK,
       P_TEXT, P_BAR,
       P_ZOOM = 0x7F20, P_SCALE = 0x7F28, P_FILTER = 0x7F2C, P_SPEED = 0x7F30, P_SAVE = 0x7F38, P_LOAD = 0x7F40,
       P_VOLUME = 0x7F50 /* 8 for each of the three */,
       P_WIDE = 0x7F70, P_SHAPE = 0x7F74, P_TOUCH = 0x7F7C, P_END = 0x7F80 };

/* the commands that only turn a setting on or off */
static const struct { int id, *at; } toggles[] = {
    {P_SMOOTH, &reef_smooth},
    {P_BLEND, &reef_blend},
    {P_MARK, &reef_mark},
    {P_TEXT, &port_settings.text},
    {P_BAR, &port_settings.hide_bar},
};

#define TOGGLES (int)(sizeof toggles / sizeof toggles[0])

static const int volumes[] = {100, 80, 60, 40, 20, 0};

static int *const volume[] = {&sound_settings.master, &sound_settings.effects, &sound_settings.music};

HMENU port_menu(void)
{
    static const char *const kinds[] = {"&All", "&Sounds", "&Music"};
    static const char *const shapes[] = {"&Fill the window", "&4:3", "&16:10", "16:&9", "&21:9", "&32:9"};
    HMENU m = w32_menu_new(), s, v;
    int i, k;
    char text[40];

    w32_menu_add(m, P_WHOLE, "&Whole reef\tF7", NULL);
    w32_menu_add(m, P_SCROLL, "S&crolling reef\tF8", NULL);
    s = w32_menu_new();
    w32_menu_add(s, P_ZOOM, "&1: One screen's worth", NULL);
    w32_menu_add(s, P_ZOOM + 1, "&2", NULL);
    w32_menu_add(s, P_ZOOM + 2, "&3", NULL);
    w32_menu_add(s, P_ZOOM + 3, "&4: Four screens", NULL);
    w32_menu_add(s, P_ZOOM + 4, "&5: Farthest", NULL);
    w32_menu_add(s, 0, "", NULL);
    w32_menu_add(s, P_SMOOTH, "Smooth m&ovement", NULL);
    w32_menu_add(s, P_BLEND, "&Blend the seams", NULL);
    w32_menu_add(s, P_MARK, "Mar&k my fish", NULL);
    w32_menu_add(m, 0, "Ca&mera", s);
    w32_menu_add(m, 0, "", NULL);
#ifndef __ANDROID__
    w32_menu_add(m, P_FULL, "&Full screen\tF11", NULL);
#endif
    w32_menu_add(m, P_BAR, "H&ide the menu bar", NULL);
    s = w32_menu_new();
    v = w32_menu_new();
    w32_menu_add(v, P_WIDE, "&Off", NULL);
    w32_menu_add(v, P_WIDE + 1, "&Darker sides", NULL);
    w32_menu_add(v, P_WIDE + 2, "&Native: the reef goes on", NULL);
    w32_menu_add(v, 0, "", NULL);
    for (i = 0; i < 6; i++)
        w32_menu_add(v, P_SHAPE + i, shapes[i], NULL);
    w32_menu_add(s, 0, "Wi&descreen", v);
    w32_menu_add(s, 0, "", NULL);
    w32_menu_add(s, P_SCALE, "&Sharp", NULL);
    w32_menu_add(s, P_SCALE + 1, "S&mooth", NULL);
    w32_menu_add(s, P_SCALE + 2, "&Whole multiples only", NULL);
    w32_menu_add(s, 0, "", NULL);
    w32_menu_add(s, P_FILTER, "&No filter", NULL);
    w32_menu_add(s, P_FILTER + 1, "Scan&lines", NULL);
    w32_menu_add(s, P_FILTER + 2, "Old &monitor", NULL);
    w32_menu_add(s, 0, "", NULL);
    w32_menu_add(s, P_TEXT, "Smooth &text", NULL);
    w32_menu_add(m, 0, "&Picture", s);
    s = w32_menu_new();
    for (i = 0; i < 3; i++) {
        v = w32_menu_new();
        for (k = 0; k < 6; k++) {
            snprintf(text, sizeof text, "%d%%", volumes[k]);
            w32_menu_add(v, P_VOLUME + i * 8 + k, text, NULL);
        }
        w32_menu_add(s, 0, kinds[i], v);
    }
    w32_menu_add(m, 0, "&Volume", s);
    s = w32_menu_new();
    w32_menu_add(s, P_SPEED + 1, "&Normal", NULL);
    w32_menu_add(s, P_SPEED + 2, "&2 times", NULL);
    w32_menu_add(s, P_SPEED + 3, "&3 times", NULL);
    w32_menu_add(s, P_SPEED + 4, "&4 times", NULL);
    w32_menu_add(m, 0, "Spee&d", s);
    w32_menu_add(m, 0, "", NULL);
    s = w32_menu_new();
    v = w32_menu_new();
    for (i = 1; i <= STATE_SLOTS; i++) {
        w32_menu_add(s, P_SAVE + i, "-", NULL);
        w32_menu_add(v, P_LOAD + i, "-", NULL);
    }
    w32_menu_add(v, P_LOAD, "-", NULL);
    w32_menu_add(m, 0, "&Save state", s);
    w32_menu_add(m, 0, "&Load state", v);
    w32_menu_add(m, P_REWIND, "&Rewind 5 seconds", NULL);
    w32_menu_add(m, 0, "", NULL);
    w32_menu_add(m, P_CONTROLS, "Co&ntrols...", NULL);
    s = w32_menu_new();
    w32_menu_add(s, P_TOUCH + 1, "&Automatic: not with a gamepad", NULL);
    w32_menu_add(s, P_TOUCH + 2, "Al&ways", NULL);
    w32_menu_add(s, P_TOUCH, "&Hidden", NULL);
    w32_menu_add(m, 0, "&Touch buttons", s);
    return m;
}

static void tick(HMENU m, UINT id, int on) { w32_CheckMenuItem(m, id, on ? MF_CHECKED : 0); }

/* the menu's text for an action's key */
static void key_text(HMENU m, UINT id, const char *label, int a)
{
    char text[100];
    SDL_Keycode k = act[a].key ? act[a].key : act[a].key2;

    snprintf(text, sizeof text, "%s\t%s", label, k ? SDL_GetKeyName(k) : "");
    w32_menu_text(m, id, text);
}

void port_menu_refresh(HMENU m)
{
    int i, k, best, running = Game_Running();
    char text[100];

    key_text(m, P_WHOLE, "&Whole reef", ACT_WHOLE);
    key_text(m, P_SCROLL, "S&crolling reef", ACT_SCROLL);
    key_text(m, P_REWIND, "&Rewind 5 seconds", ACT_REWIND);
    tick(m, P_WHOLE, reef_view == REEF_WHOLE);
    tick(m, P_SCROLL, reef_view == REEF_SCROLL);
    w32_EnableMenuItem(m, P_BLEND, reef_view == REEF_SCREENS && !reef_native ? MF_GRAYED : 0);
    w32_EnableMenuItem(m, P_MARK, reef_view == REEF_WHOLE ? 0 : MF_GRAYED);
    w32_EnableMenuItem(m, P_SMOOTH, reef_view == REEF_SCREENS && !reef_native ? MF_GRAYED : 0);
    tick(m, P_FULL, port_is_fullscreen());
    for (i = 0; i < TOGGLES; i++)
        tick(m, (UINT)toggles[i].id, *toggles[i].at);
    for (i = 0; i < REEF_ZOOMS; i++)
        tick(m, P_ZOOM + i, reef_zoom == i);
    for (i = 0; i < 3; i++) {
        tick(m, P_SCALE + i, port_settings.scaling == i);
        tick(m, P_FILTER + i, port_settings.filter == i);
        for (best = k = 0; k < 6; k++)
            if (abs(volumes[k] - *volume[i]) < abs(volumes[best] - *volume[i]))
                best = k;
        for (k = 0; k < 6; k++)
            tick(m, P_VOLUME + i * 8 + k, k == best);
    }
    for (i = 0; i < 3; i++) {
        tick(m, P_WIDE + i, port_settings.wide == i);
        tick(m, P_TOUCH + i, port_settings.touch == i);
    }
    for (i = 0; i < 6; i++) {
        tick(m, P_SHAPE + i, port_settings.shape == i);
        w32_EnableMenuItem(m, P_SHAPE + i, port_settings.wide ? 0 : MF_GRAYED);
    }
    for (i = 1; i <= 4; i++)
        tick(m, P_SPEED + i, port_settings.speed == i);
    w32_EnableMenuItem(m, P_LOAD, State_Label(0, text, sizeof text) ? 0 : MF_GRAYED);
    w32_menu_text(m, P_LOAD, text);
    for (i = 1; i <= STATE_SLOTS; i++) {
        int full = State_Label(i, text, sizeof text);
        w32_menu_text(m, P_SAVE + i, text);
        w32_menu_text(m, P_LOAD + i, text);
        w32_EnableMenuItem(m, P_SAVE + i, running ? 0 : MF_GRAYED);
        w32_EnableMenuItem(m, P_LOAD + i, full ? 0 : MF_GRAYED);
    }
}

static void set_view(int view)
{
    static const char *const names[] = {"One screen at a time", "Scrolling reef", "Whole reef"};

    Reef_SetView(view);
    port_note(names[view]);
}

static void set_zoom(int zoom)
{
    Reef_SetZoom(zoom);
    if (reef_view != REEF_SCROLL)
        set_view(REEF_SCROLL);
}

static void save_state(int slot)
{
    char text[60];

    if (!Game_Running())
        return;
    snprintf(text, sizeof text, State_Save(slot) ? "State %d saved" : "State %d could not be saved", slot);
    port_note(text);
}

static void load_state(int slot)
{
    char text[60];
    int ok = State_Load(slot);

    if (slot == 0)
        snprintf(text, sizeof text, "%s", ok ? "The automatic state is loaded" : "There is no automatic state");
    else
        snprintf(text, sizeof text, ok ? "State %d loaded" : "There is no state %d", slot);
    port_note(text);
}

static void note_hidden_bar(void)
{
#ifdef __ANDROID__
    port_note("Back opens the menu");
#else
    char text[60];

    snprintf(text, sizeof text, "%s opens the menu", act[ACT_MENU].key ? SDL_GetKeyName(act[ACT_MENU].key) : "Alt");
    port_note(text);
#endif
}

/* a command of the Port menu, or of a key */
int port_command(int id)
{
    int i;

    if (id < P_WHOLE || id >= P_END)
        return 0;
    if (!Game_Ready() || w32_modal())   /* a dialog may have opened since the key was pressed */
        return 1;
    for (i = 0; i < TOGGLES; i++)
        if (id == toggles[i].id)
            *toggles[i].at = !*toggles[i].at;
    switch (id) {
    case P_WHOLE: set_view(reef_view == REEF_WHOLE ? REEF_SCREENS : REEF_WHOLE); break;
    case P_SCROLL: set_view(reef_view == REEF_SCROLL ? REEF_SCREENS : REEF_SCROLL); break;
    case P_NEARER: set_zoom(reef_zoom - 1); break;
    case P_FARTHER: set_zoom(reef_zoom + 1); break;
    case P_FULL: port_toggle_fullscreen(); break;
    case P_CONTROLS: port_controls(w32_main_window); break;
    case P_BITE: Game_BiteNearest(); break;
    case P_REWIND:              /* half seconds; one at a time while the key is held */
        port_note(Rewind_Step(act[ACT_REWIND].held ? 1 : 10) ? "Rewind" : "There is nothing to go back to");
        break;
    case P_BAR:
        if (port_settings.hide_bar)
            note_hidden_bar();
        break;
    default:
        if (id >= P_ZOOM && id < P_ZOOM + REEF_ZOOMS)
            set_zoom(id - P_ZOOM);
        else if (id >= P_SCALE && id < P_SCALE + 3)
            port_settings.scaling = id - P_SCALE;
        else if (id >= P_FILTER && id < P_FILTER + 3)
            port_settings.filter = id - P_FILTER;
        else if (id > P_SPEED && id <= P_SPEED + 4)
            port_settings.speed = id - P_SPEED;
        else if (id > P_SAVE && id <= P_SAVE + STATE_SLOTS)
            save_state(id - P_SAVE);
        else if (id >= P_LOAD && id <= P_LOAD + STATE_SLOTS)
            load_state(id - P_LOAD);
        else if (id >= P_VOLUME && id < P_VOLUME + 24 && (id - P_VOLUME) % 8 < 6)
            *volume[(id - P_VOLUME) / 8] = volumes[(id - P_VOLUME) % 8];
        else if (id >= P_WIDE && id < P_WIDE + 3) {
            port_settings.wide = id - P_WIDE;
            Reef_SetNative(port_settings.wide == 2);
        } else if (id >= P_SHAPE && id < P_SHAPE + 6) {
            port_settings.shape = id - P_SHAPE;
            display_shape(0);
        } else if (id >= P_TOUCH && id < P_TOUCH + 3)
            port_settings.touch = id - P_TOUCH;
    }
    save();
    return 1;
}

void port_reef_changed(void) { save(); }

int port_bar_hidden(void)
{
    return port_settings.hide_bar && Game_Ready() && Game_Running() && !w32_menu_open();
}

/* --- input --------------------------------------------------------------------------------- */

static void command(UINT id)
{
    if (w32_main_window && !w32_modal())
        w32_PostMessage(w32_main_window, WM_COMMAND, id, 0);
}

static void letter(int c) { w32_PostMessage(w32_main_window, WM_CHAR, (WPARAM)c, 1); }

static void click(void)
{
    POINT p;

    w32_GetCursorPos(&p);
    w32_post_click(p.x, p.y, 0);
}

static void press(int a)
{
    switch (a) {
    case ACT_BITE:
        if (Game_Playing())
            command(P_BITE);
        else if (Game_Running())
            click();
        break;
    case ACT_SPECIAL: letter(' '); break;
    case ACT_INFO: letter(27); break;
    case ACT_CLICK: click(); break;
    case ACT_WHOLE: command(P_WHOLE); break;
    case ACT_SCROLL: command(P_SCROLL); break;
    case ACT_NEARER: command(P_NEARER); break;
    case ACT_FARTHER: command(P_FARTHER); break;
    case ACT_REWIND:
        if (!Game_Playing())
            command(P_REWIND);
        break;
    case ACT_SAVE: command(P_SAVE + 1); break;
    case ACT_LOAD: command(P_LOAD + 1); break;
    case ACT_MENU: w32_post_key(VK_F10, 1), w32_post_key(VK_F10, 0); break;
    }
}

/* outside a game, the keys of these go to the windows instead */
static int in_game_only(int a) { return a <= ACT_CLICK || a == ACT_FAST; }

static int action(int a, int down, int who)
{
    if (!down) {
        int was = act[a].held & who;
        act[a].held &= ~who;
        return was != 0;
    }
    if (w32_modal() || (in_game_only(a) && !Game_Running()))
        return 0;
    if (!(act[a].held & who)) {
        act[a].held |= who;
        press(a);
    }
    return 1;
}

/* a button of touch.c */
void port_touch_action(const char *name, int down)
{
    int i;

    for (i = 0; i < ACTIONS; i++)
        if (!strcmp(defaults[i].name, name))
            action(i, down, BY_FINGER);
}

int port_camera(int nearer)
{
    if (reef_view == REEF_SCREENS || !Game_Running())
        return 0;
    command(nearer > 0 ? P_NEARER : P_FARTHER);
    return 1;
}

int port_steer(float *x, float *y)
{
    float l;

    *x = (act[ACT_RIGHT].held ? 1.0f : 0) - (act[ACT_LEFT].held ? 1.0f : 0) + stick_x;
    *y = (act[ACT_DOWN].held ? 1.0f : 0) - (act[ACT_UP].held ? 1.0f : 0) + stick_y;
    l = SDL_sqrtf(*x * *x + *y * *y);
    if (l > 1) {
        *x /= l;
        *y /= l;
    }
    if (l > 0)
        steered = 1;
    return steered;             /* after letting go the fish waits, until the pointer moves */
}

int port_rewinding(void)
{
    if (!act[ACT_REWIND].held || w32_modal())
        return 0;
    port_note("Rewind");
    return 1;
}

/* takes a key or a button from the action that has it: it can only have one */
static void unbind(int key, int pad)
{
    int i;

    for (i = 0; i < ACTIONS; i++) {
        if (key && act[i].key == key)
            act[i].key = 0;
        if (key && act[i].key2 == key)
            act[i].key2 = 0;
        if (pad != PAD_NONE && act[i].pad == pad)
            act[i].pad = PAD_NONE;
    }
}

int port_bind(const char *line, int pad)
{
    const char *eq = strchr(line, '=');
    size_t n = eq ? (size_t)(eq - line) : 0;
    int i, v;

    for (i = 0; i < ACTIONS; i++)
        if (n && strlen(defaults[i].name) == n && !strncasecmp(line, defaults[i].name, n))
            break;
    if (i == ACTIONS)
        return 0;
    if (!pad) {
        if ((v = SDL_GetKeyFromName(eq + 1)) == SDLK_UNKNOWN)
            return 0;
        unbind(v, PAD_NONE);
        act[i].key = v;
        act[i].key2 = 0;
        return 1;
    }
    v = !SDL_strcasecmp(eq + 1, "lefttrigger") ? PAD_LT : !SDL_strcasecmp(eq + 1, "righttrigger") ? PAD_RT
        : (int)SDL_GameControllerGetButtonFromString(eq + 1);
    if (v < 0)
        return 0;
    unbind(0, v);
    act[i].pad = v;
    return 1;
}

static void bind(int key, int pad)
{
    unbind(key, pad);
    if (key == SDLK_DELETE) {
        act[listening].key = act[listening].key2 = 0;
        act[listening].pad = PAD_NONE;
    } else if (key) {
        act[listening].key = key;
        act[listening].key2 = 0;
    } else
        act[listening].pad = pad;
    listening = -1;
    save();
    if (w32_GetActiveWindow())
        w32_PostMessage(w32_GetActiveWindow(), WM_USER, 0, 0);
}

void port_action_listen(int i) { listening = i; }
int port_action_listening(void) { return listening; }

/* a gamepad in menus, dialogs and on the title */
static void window_pad(int pad, int down)
{
    WPARAM vk = 0;

    if ((pad == SDL_CONTROLLER_BUTTON_A && pad_points) || pad == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) {
        if (down)
            click();
        return;
    }
    if (!w32_modal() && (pad == SDL_CONTROLLER_BUTTON_A || pad == SDL_CONTROLLER_BUTTON_START)) {
        RECT r;                 /* on the title, a click starts a game */

        w32_client_rect_screen(w32_main_window, &r);
        if (down)
            w32_post_click((r.left + r.right) / 2, (r.top + r.bottom) / 2, 0);
        return;
    }
    switch (pad) {
    case SDL_CONTROLLER_BUTTON_DPAD_UP: vk = VK_UP; break;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN: vk = VK_DOWN; break;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT: vk = VK_LEFT; break;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: vk = VK_RIGHT; break;
    case SDL_CONTROLLER_BUTTON_A:
    case SDL_CONTROLLER_BUTTON_START: vk = VK_RETURN; break;
    case SDL_CONTROLLER_BUTTON_B: vk = VK_ESCAPE; break;
    case SDL_CONTROLLER_BUTTON_X: vk = VK_SPACE; break;
    case SDL_CONTROLLER_BUTTON_Y:
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: vk = VK_TAB; break;
    case SDL_CONTROLLER_BUTTON_BACK: vk = VK_F10; break;
    }
    if (!vk)
        return;
    if (vk != VK_RETURN)
        pad_points = 0;
    if (pad == SDL_CONTROLLER_BUTTON_LEFTSHOULDER && down)
        w32_post_key(VK_SHIFT, 1);
    w32_post_key(vk, down);
    if (pad == SDL_CONTROLLER_BUTTON_LEFTSHOULDER && !down)
        w32_post_key(VK_SHIFT, 0);
}

static void pad_button(int pad, int down)
{
    int i, taken = 0;

    if (listening >= 0) {
        if (down)
            bind(0, pad);
        return;
    }
    for (i = 0; i < ACTIONS; i++)
        if (act[i].pad == pad)
            taken |= action(i, down, BY_PAD);
    if (!taken && pad < 100)
        window_pad(pad, down);
}

/* a stick's position, -1 to 1; its middle isn't exact, so a little is taken as 0 */
static float stick(int v)
{
    float f = v / 32767.0f, s = f < 0 ? -1.0f : 1.0f;

    f *= s;
    return f < 0.2f ? 0 : f > 1 ? s : s * (f - 0.2f) / 0.8f;
}

static WPARAM arrow_key(int vertical, int way)
{
    return vertical ? (way > 0 ? VK_DOWN : VK_UP) : (way > 0 ? VK_RIGHT : VK_LEFT);
}

static void pad_axis(int axis, int value)
{
    static int trigger[2], arrow[2];
    int i, now;

    switch (axis) {
    case SDL_CONTROLLER_AXIS_RIGHTX: look_x = stick(value); break;
    case SDL_CONTROLLER_AXIS_RIGHTY: look_y = stick(value); break;
    case SDL_CONTROLLER_AXIS_LEFTX:
    case SDL_CONTROLLER_AXIS_LEFTY:
        i = axis == SDL_CONTROLLER_AXIS_LEFTY;
        *(i ? &stick_y : &stick_x) = stick(value);
        now = value > 16000 ? 1 : value < -16000 ? -1 : value > -8000 && value < 8000 ? 0 : arrow[i];
        if (now == arrow[i])
            break;
        if (arrow[i])
            w32_post_key(arrow_key(i, arrow[i]), 0);
        arrow[i] = now;
        if (now && w32_modal()) {
            pad_points = 0;
            w32_post_key(arrow_key(i, now), 1);
        }
        break;
    case SDL_CONTROLLER_AXIS_TRIGGERLEFT:
    case SDL_CONTROLLER_AXIS_TRIGGERRIGHT:
        i = axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT;
        now = value > 12000 ? 1 : value < 6000 ? 0 : trigger[i];
        if (now != trigger[i]) {
            trigger[i] = now;
            pad_button(i ? PAD_RT : PAD_LT, now);
        }
        break;
    }
}

int port_event(const void *ev)
{
    const SDL_Event *e = (const SDL_Event *)ev;
    int i, taken = 0;

    switch (e->type) {
    case SDL_CONTROLLERDEVICEADDED:
        if (SDL_IsGameController(e->cdevice.which))
            SDL_GameControllerOpen(e->cdevice.which);
        return 1;
    case SDL_CONTROLLERDEVICEREMOVED:
        for (i = 0; i < SDL_CONTROLLER_AXIS_MAX; i++)
            pad_axis(i, 0);
        SDL_GameControllerClose(SDL_GameControllerFromInstanceID(e->cdevice.which));
        for (i = 0; i < ACTIONS; i++)
            act[i].held &= ~BY_PAD;
        return 1;
    case SDL_CONTROLLERBUTTONDOWN:
    case SDL_CONTROLLERBUTTONUP:
        touch_pad();
        pad_button(e->cbutton.button, e->type == SDL_CONTROLLERBUTTONDOWN);
        return 1;
    case SDL_CONTROLLERAXISMOTION:
        if (abs(e->caxis.value) > 10000)
            touch_pad();
        pad_axis(e->caxis.axis, e->caxis.value);
        return 1;
    case SDL_KEYDOWN:
    case SDL_KEYUP:
        if (e->key.keysym.sym == SDLK_AC_BACK) {        /* Android's Back: closes a window, or opens the menu */
            w32_post_key(w32_modal() ? VK_ESCAPE : VK_F10, e->type == SDL_KEYDOWN);
            return 1;
        }
        if (listening >= 0) {
            if (e->type == SDL_KEYDOWN)
                bind(e->key.keysym.sym, PAD_NONE);
            return 1;
        }
        if (e->type == SDL_KEYDOWN && e->key.keysym.mod & (KMOD_ALT | KMOD_CTRL | KMOD_GUI))
            return 0;
        for (i = 0; i < ACTIONS; i++)
            if (e->key.keysym.sym == act[i].key || e->key.keysym.sym == act[i].key2)
                taken |= action(i, e->type == SDL_KEYDOWN, BY_KEY);
        return taken;
    case SDL_TEXTINPUT:
        return !w32_modal();            /* the game only knows Space and Escape, and press() sends those */
    case SDL_MOUSEMOTION:
        if (e->motion.xrel || e->motion.yrel)
            steered = 0;
        return 0;
    case SDL_MOUSEBUTTONDOWN:
        steered = 0;
        return 0;
    case SDL_MOUSEWHEEL:
        if (e->wheel.y)
            port_camera(e->wheel.y > 0 ? 1 : -1);
        return 0;
    case SDL_WINDOWEVENT:
        if (e->window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
            for (i = 0; i < ACTIONS; i++)
                act[i].held = 0;
            touch_release();
        }
        return 0;
    case SDL_FINGERDOWN:
    case SDL_FINGERMOTION:
    case SDL_FINGERUP:
        if (touch_event(e))
            steered = 0;
        return 1;
    }
    return 0;
}

/* A phone may end the app at any time once it isn't in front, so the game is saved on the way there. */
static int SDLCALL leaving(void *unused, SDL_Event *e)
{
    (void)unused;
    if (e->type == SDL_APP_WILLENTERBACKGROUND && Game_Ready() && Game_Running())
        State_Save(0);
    return 0;
}

/* called before the events are read */
void port_input_step(void)
{
    static Uint32 last;
    static float left_x, left_y;
    static int pads_on;
    Uint32 now = SDL_GetTicks();
    float t = (now - last) / 1000.0f;

    if (!pads_on) {
        pads_on = 1;
        SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);
        SDL_AddEventWatch(leaving, NULL);
    }
    if (now == last)
        return;
    last = now;
    note_step();
    if ((look_x != 0 || look_y != 0) && t < 0.2f) {
        POINT p;
        RECT v;
        int dx, dy, row;

        left_x += look_x * SDL_fabsf(look_x) * 450 * t;
        left_y += look_y * SDL_fabsf(look_y) * 450 * t;
        dx = (int)left_x;
        dy = (int)left_y;
        if (dx || dy) {
            left_x -= dx;
            left_y -= dy;
            w32_GetCursorPos(&p);
            w32_pointer_area(&v);
            p.x += dx;
            row = port_row(p.y) + dy;      /* as they are on the display */
            p.x = p.x < v.left ? v.left : p.x >= v.right ? v.right - 1 : p.x;
            row = row < v.top ? v.top : row >= v.bottom ? v.bottom - 1 : row;
            p.y = port_row_back(p.x, row);
            w32_post_move(p.x, p.y);
            port_warp_mouse(p.x, p.y);
            steered = 0;
            pad_points = 1;
        }
    }
    if (act[ACT_FAST].held && Game_Playing() && !w32_modal()) {
        w16_speed = port_settings.speed * 4;
        port_note("Fast-forward");
    } else
        w16_speed = port_settings.speed;
}
