/* touch.c: the first finger is the pointer, a second one zooms the camera, and round buttons do the rest. The buttons
 * are beside the picture where there is room, and over its edges otherwise.
 */
#include <SDL.h>
#include <string.h>

#include "w32_internal.h"
#include "smooth.h"
#include "port.h"

static struct {
    const char *action, *label;
    int right;
    float y;                    /* 0 to 1 of the screen's height */
    SDL_FingerID finger;
    int down;
    float px, py;               /* the middle, in the renderer's pixels */
    SDL_Texture *tex;
} buttons[] = {
    {"whole", "Reef", 0, 0.30f},
    {"fast", "Faster", 0, 0.55f},
    {"rewind", "Rewind", 0, 0.80f},
    {"menu", "Menu", 1, 0.30f},         /* only while the menu bar is hidden */
    {"special", "Special", 1, 0.55f},
    {"bite", "Bite", 1, 0.80f},
};

#define BUTTONS (int)(sizeof buttons / sizeof buttons[0])

static int seen;                /* a finger has touched the screen */
static int pad;                 /* a gamepad was used after the last finger */
static int size;                /* of a button */
static int out_w, out_h;

static struct { SDL_FingerID id; int on; float x, y; } point[2];     /* the pointer's finger, and a second one */
static float apart;

int touch_big_menus(void)
{
#ifdef __ANDROID__
    return 1;
#else
    static int big = -1;        /* fixed at the start: the window is laid out only once */

    if (big < 0)
        big = port_settings.touch == 2;
    return big;
#endif
}

void touch_pad(void)
{
    if (port_settings.touch == 2)
        return;
    if (!pad)
        touch_release();
    pad = 1;
}

static int visible(int i)
{
#ifdef __ANDROID__
    int wanted = port_settings.touch;
#else
    int wanted = port_settings.touch == 2 || (port_settings.touch && seen);
#endif

    if (!wanted || (pad && wanted != 2) || w32_modal())
        return 0;
    return strcmp(buttons[i].action, "menu") ? Game_Playing() : port_bar_hidden();
}

/* the size of the letters, the same on all: the longest name fits */
static float letters(void)
{
    float most = 1;
    int i;

    for (i = 0; i < BUTTONS; i++) {
        float w = smooth_word(NULL, 0, 0, buttons[i].label, 100);
        most = w > most ? w : most;
    }
    return size * 82 / most;
}

/* a disc with its name */
static SDL_Texture *make(SDL_Renderer *r, const char *label)
{
    uint8_t *text = (uint8_t *)calloc((size_t)size * size, 1);
    int x, y, pitch;
    SDL_Texture *t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, size, size);
    void *pixels;
    float mid = size / 2.0f, edge = size / 28.0f + 1;

    if (!t || !text || SDL_LockTexture(t, NULL, &pixels, &pitch) != 0) {
        free(text);
        return t;
    }
    smooth_word(text, size, size, label, letters());
    for (y = 0; y < size; y++)
        for (x = 0; x < size; x++) {
            float dx = x + 0.5f - mid, dy = y + 0.5f - mid, d = mid - SDL_sqrtf(dx * dx + dy * dy);
            int a = d <= 0 ? 0 : d >= 1 ? 255 : (int)(d * 255);
            int v = text[y * size + x];
            Uint32 c = d < edge ? 0xd8eeffu : 0x103048u;

            if (v)
                c = (Uint32)(0x10 + (0xff - 0x10) * v / 255) << 16 | (Uint32)(0x30 + (0xff - 0x30) * v / 255) << 8 |
                    (Uint32)(0x48 + (0xff - 0x48) * v / 255);
            ((Uint32 *)((char *)pixels + y * pitch))[x] = (Uint32)a << 24 | c;
        }
    SDL_UnlockTexture(t);
    free(text);
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    return t;
}

/* the renderer lost its textures, or they have another size now */
void touch_forget(void)
{
    int i;

    for (i = 0; i < BUTTONS; i++) {
        if (buttons[i].tex)
            SDL_DestroyTexture(buttons[i].tex);
        buttons[i].tex = NULL;
    }
}

void touch_draw(SDL_Renderer *r, const SDL_Rect *shown)
{
    int i, want, side = shown->x;

    SDL_GetRendererOutputSize(r, &out_w, &out_h);
    want = out_h * 19 / 100;
    if (side >= out_h * 11 / 100) {     /* there is room next to the picture */
        if (want > side * 9 / 10)
            want = side * 9 / 10;
    } else {
        want = (out_w < out_h ? out_w : out_h) * 14 / 100;
        side = want * 11 / 10;
    }
    if (want < 16)
        want = 16;
    if (want != size) {
        touch_forget();
        size = want;
    }
    for (i = 0; i < BUTTONS; i++) {
        buttons[i].px = buttons[i].right ? out_w - side / 2.0f : side / 2.0f;
        buttons[i].py = out_h * buttons[i].y;
    }
    for (i = 0; i < BUTTONS; i++) {
        SDL_Rect at;

        if (!visible(i))
            continue;
        if (!buttons[i].tex)
            buttons[i].tex = make(r, buttons[i].label);
        if (!buttons[i].tex)
            continue;
        at.x = (int)buttons[i].px - size / 2;
        at.y = (int)buttons[i].py - size / 2;
        at.w = at.h = size;
        SDL_SetTextureAlphaMod(buttons[i].tex, buttons[i].down ? 250 : 165);
        SDL_RenderCopy(r, buttons[i].tex, NULL, &at);
    }
}

static float distance(void)
{
    float dx = point[0].x - point[1].x, dy = point[0].y - point[1].y;

    return SDL_sqrtf(dx * dx + dy * dy);
}

static void pointer(int phase)
{
    int x, y;

    port_from_pixels(point[0].x, point[0].y, &x, &y);
    w32_post_touch(x, y, phase);
}

/* 1: it moved or pressed the pointer */
int touch_event(const SDL_Event *e)
{
    const SDL_TouchFingerEvent *f = &e->tfinger;
    float x = f->x * out_w, y = f->y * out_h;
    int i;

    if (!out_w)
        return 0;
    if (e->type == SDL_FINGERDOWN) {
        for (i = 0; i < BUTTONS; i++) {
            float dx = x - buttons[i].px, dy = y - buttons[i].py, reach = size * 0.55f;

            if (!visible(i) || buttons[i].down || dx * dx + dy * dy > reach * reach)
                continue;
            buttons[i].down = 1;
            buttons[i].finger = f->fingerId;
            port_touch_action(buttons[i].action, 1);
            return 0;
        }
        seen = 1;               /* this finger shows the buttons, so it can't have pressed one */
        pad = 0;
        i = point[0].on ? 1 : 0;
        if (point[i].on)
            return 0;
        point[i].on = 1;
        point[i].id = f->fingerId;
        point[i].x = x;
        point[i].y = y;
        apart = distance();
        if (i)
            return 0;
        pointer(1);
        return 1;
    }
    if (e->type == SDL_FINGERUP)
        for (i = 0; i < BUTTONS; i++)
            if (buttons[i].down && buttons[i].finger == f->fingerId) {
                buttons[i].down = 0;
                port_touch_action(buttons[i].action, 0);
                return 0;
            }
    for (i = 0; i < 2; i++)
        if (point[i].on && point[i].id == f->fingerId)
            break;
    if (i == 2)
        return 0;
    point[i].x = x;
    point[i].y = y;
    if (e->type == SDL_FINGERUP)
        point[i].on = 0;
    else if (point[0].on && point[1].on) {
        float d = distance(), least = out_h * 0.05f;

        d = d < least ? least : d;      /* fingers this close only tremble */
        apart = apart < least ? least : apart;
        if (d > apart * 1.3f || d < apart / 1.3f) {
            port_camera(d > apart ? 1 : -1);
            apart = d;
        }
    }
    if (i)
        return 0;
    pointer(e->type == SDL_FINGERUP ? 2 : 0);
    return 1;
}

/* lets go of everything: another program came to the front, or a gamepad is used */
void touch_release(void)
{
    int i;

    for (i = 0; i < BUTTONS; i++) {
        if (buttons[i].down)
            port_touch_action(buttons[i].action, 0);
        buttons[i].down = 0;
    }
    if (point[0].on)
        pointer(2);
    point[0].on = point[1].on = 0;
}
