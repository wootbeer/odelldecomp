/* reefview.c: the scrolling and the whole reef.

   The original's world is already one reef of 1536 x 960; only the drawing and a few rules go by screen. With
   reef_wide set, the whole world is one stage: every creature has its sprite, and stage positions are reef positions.
   The picture is drawn here, and display.c shows it in place of the game's own. */
#include <math.h>

#include "odell.h"

int reef_view = REEF_SCREENS;
int reef_zoom = 2;
int reef_smooth = 1;
int reef_blend = 1;
int reef_mark = 1;
int reef_native = 0;
int reef_wide = 0;
int reef_hole = 0;
int reef_side = 0;
int reef_tall = 0;

static const struct { int w, h; } zooms[REEF_ZOOMS] = {
    { 512, 320 }, { 640, 400 }, { 768, 480 }, { 1024, 640 }, { 1280, 800 }
};

static u8 back[REEF_W * REEF_H];                /* the painting, with the sponges as they are */
static int painted = -1;                        /* the g_extras it is of */
static u8 pix[(REEF_W + 1) * (REEF_H + 1)];

static int8_t tint[REEF_W * REEF_H][4];             /* how the painting's colours change near its seams */
static int8_t shade[(REEF_W + 1) * (REEF_H + 1)][4];
static int tinted;

static struct {                                 /* the sponges of each screen */
    Image *image;
    u16 res;
    RECT *at;
    i16 count, fish[10], stage[10];
} sponge[9];

static struct { i16 x0, y0, x1, y1; } moved[SPRITES];  /* where each sprite was and is */
static DWORD step_time;
static int step_ms = 50;

static float cam_x, cam_y;                      /* the view's top left */
static int cam_set;
static DWORD cam_time;

/* --- pictures --- */

/* Draws a frame of a picture with its top left at x, y. `own`, if given, is the shading of the place (Blend the seams):
   it is cleared where something is drawn, so that creatures keep their own colours. */
static void Put(u8 *dst, int dw, int dh, Image *img, int frame, int x, int y, int flip, int8_t (*own)[4])
{
    ImgFrame *f = &img->frame[frame];
    u8 *row = (u8 *)img + f->bits;
    int r, i;

    if (x >= dw || x + f->w < 0)
        return;
    for (r = 0; r < f->h; r++, row += f->pitch) {
        int first = ((i16 *)row)[0], last = ((i16 *)row)[1];
        u8 *d = dst + (y + r) * dw;

        if (y + r < 0 || y + r >= dh)
            continue;
        if (first < 0)
            first = 0;
        if (last > f->w)
            last = f->w;
        for (i = first; i < last; i++) {
            int at = flip ? x + f->w - i : x + i;

            if (row[4 + i] != 0 && at >= 0 && at < dw) {
                d[at] = row[4 + i];
                if (own != NULL)
                    memset(own[(y + r) * dw + at], 0, 4);
            }
        }
    }
}

static void Put_InReef(Image *img, int frame, int x, int y)
{
    Put(back, REEF_W, REEF_H, img, frame, x + img->frame[frame].x, y + img->frame[frame].y, 0, NULL);
}

static void Load_Painting(void)
{
    int n, y;
    Image *img;

    painted = g_extras;
    for (n = 0; n < 9; n++) {
        img = Res_Lock(g_imgRes, MAKEINTRESOURCE(1100 + n), "IMAGE");
        if (img == NULL)
            continue;
        for (y = 0; y < SCREEN_H && y < img->frame[0].h; y++)
            memcpy(back + (n / 3 * SCREEN_H + y) * REEF_W + n % 3 * SCREEN_W,
                (u8 *)img + img->frame[0].bits + y * img->frame[0].pitch + 4,
                img->frame[0].w < SCREEN_W ? img->frame[0].w : SCREEN_W);
        Res_Free(img);
    }
    /* what is only sometimes there, as in Screen_Enter */
    if (g_extras & EXTRA_MAST && (img = Res_Lock(g_imgRes, MAKEINTRESOURCE(IMG_MAST), "IMAGE")) != NULL) {
        Put_InReef(img, 0, 0, SCREEN_H - Img_CellHeight(img, 0));
        Res_Free(img);
    }
    if (g_extras >= 2 && (img = Res_Lock(g_imgRes, MAKEINTRESOURCE(g_extras & EXTRA_WRECK ? 1005 : 1006),
        "IMAGE")) != NULL) {
        Put_InReef(img, 0, REEF_W - Img_CellWidth(img, 0) - 1, 641);
        Res_Free(img);
    }
}

/* the corals in front of the creatures, of all nine screens */
static void Load_Corals(void)
{
    int n, i;

    g_stage->corals = 0;
    for (n = 0; n < 9; n++) {
        i16 res = LoadResource(g_dataRes, FindResource(g_dataRes, MAKEINTRESOURCE(n + 1300), RT_RCDATA));
        i16 *p;

        if (res == 0)
            continue;
        p = LockResource(res);
        for (i = *p++; i > 0 && g_stage->corals < CORALS; i--, p += 3) {
            Image *img = Res_Lock(g_imgRes, MAKEINTRESOURCE(p[0] + 1199), "IMAGE");
            RECT *r = &g_stage->coralRect[g_stage->corals];

            if (img == NULL)
                continue;
            r->left = p[1] + n % 3 * SCREEN_W;
            r->top = p[2] + n / 3 * SCREEN_H;
            r->right = r->left + Img_CellWidth(img, 0) - 1;
            r->bottom = r->top + Img_CellHeight(img, 0) - 1;
            g_stage->coral[g_stage->corals++] = img;
        }
        GlobalUnlock(res);
        FreeResource(res);
    }
}

/* --- sponges --- */

static void Load_Sponges(void)
{
    int n, i, k;

    for (n = 0; n < 9; n++) {
        sponge[n].count = 0;
        sponge[n].res = 0;
        sponge[n].image = Res_Lock(g_imgRes, MAKEINTRESOURCE(n + 2700), "IMAGE");
        if (sponge[n].image == NULL)
            continue;
        i = LoadResource(g_dataRes, FindResource(g_dataRes, MAKEINTRESOURCE(n + 1210), RT_RCDATA));
        sponge[n].count = *(i16 *)LockResource(i);
        GlobalUnlock(i);
        FreeResource(i);
        sponge[n].res = LoadResource(g_dataRes, FindResource(g_dataRes, MAKEINTRESOURCE(n + 1200), RT_RCDATA));
        sponge[n].at = LockResource(sponge[n].res);
        if (sponge[n].at == NULL)
            sponge[n].count = 0;
        if (sponge[n].count > 10)
            sponge[n].count = 10;
        for (i = 0; i < 10; i++)
            sponge[n].fish[i] = sponge[n].stage[i] = -1;
    }
    for (k = SWIMMERS; k < CREATURES; k++) {
        POINT p;

        if (g_fish[k].species != SP_SPONGE)
            continue;
        n = g_fish[k].screen;
        p.x = g_fish[k].pos.x - n % 3 * SCREEN_W;
        p.y = g_fish[k].pos.y - n / 3 * SCREEN_H;
        for (i = 0; i < sponge[n].count; i++)
            if (PtInRect(&sponge[n].at[i], p) != 0) {
                sponge[n].fish[i] = k;
                break;
            }
    }
}

static void Free_Sponges(void)
{
    int n;

    for (n = 0; n < 9; n++) {
        if (sponge[n].res != 0) {
            GlobalUnlock(sponge[n].res);
            FreeResource(sponge[n].res);
        }
        if (sponge[n].image != NULL)
            Res_Free(sponge[n].image);
        sponge[n].image = NULL;
        sponge[n].res = 0;
        sponge[n].count = 0;
    }
}

/* paints those that have been eaten from, or have grown again (Sponge_Draw) */
static void Draw_Sponges(void)
{
    int n, i;

    for (n = 0; n < 9; n++)
        for (i = 0; i < sponge[n].count; i++) {
            Fish *f = &g_fish[sponge[n].fish[i]];
            i16 stage;

            if (sponge[n].fish[i] < 0)
                continue;
            stage = f->state & STATE_DEAD || f->energy <= 0 ? 3 : f->energy > 6666 ? 0 : f->energy > 3333 ? 1 : 2;
            if (stage == sponge[n].stage[i])
                continue;
            sponge[n].stage[i] = stage;
            if (i * 4 + stage < sponge[n].image->count)
                Put_InReef(sponge[n].image, i * 4 + stage, sponge[n].at[i].left + n % 3 * SCREEN_W,
                    sponge[n].at[i].top + n / 3 * SCREEN_H);
        }
}

/* --- the seams --- */

#define FADE 110                /* how far from a seam the colours change */

/* The nine screens were cut from one painting, but each was reduced to its own colours, so the seams show. Each side
   gets half of the difference, fading away from the seam. The median along a stretch of the seam is used, so that
   a plant at the edge doesn't count. */
static int By_Size(const void *a, const void *b)
{
    float x = *(const float *)a, y = *(const float *)b;

    return x < y ? -1 : x > y;
}

static void Seam(int along, int seam, int vertical)
{
    enum { DEEP = 3, WIDE = 32 };
    static float d[REEF_W][3], mid[REEF_W][3];
    static int rgb[256][3];
    float some[2 * WIDE + 1];
    int part = vertical ? SCREEN_H : SCREEN_W, size = vertical ? REEF_W : REEF_H, a, i, c, side;

    for (i = 0; i < 256; i++)
        port_colour(i, rgb[i]);
    for (a = 0; a < along; a++)
        for (c = 0; c < 3; c++) {
            float diff = 0;

            for (i = 0; i < DEEP; i++) {
                int p = (seam + i) % size, q = (seam - 1 - i + size) % size;

                p = vertical ? a * REEF_W + p : p * REEF_W + a;
                q = vertical ? a * REEF_W + q : q * REEF_W + a;
                diff += rgb[back[p]][c] + tint[p][c] - rgb[back[q]][c] - tint[q][c];
            }
            d[a][c] = diff / DEEP;
        }
    for (a = 0; a < along; a++) {
        int from = a / part * part, to = from + part, l = a - WIDE < from ? from : a - WIDE,
            r = a + WIDE + 1 > to ? to : a + WIDE + 1;

        for (c = 0; c < 3; c++) {
            for (i = l; i < r; i++)
                some[i - l] = d[i][c];
            qsort(some, r - l, sizeof some[0], By_Size);
            mid[a][c] = some[(r - l) / 2];
        }
    }
    for (a = 0; a < along; a++) {
        int from = a / part * part, to = from + part, l = a - 12 < from ? from : a - 12,
            r = a + 13 > to ? to : a + 13;

        for (c = 0; c < 3; c++) {
            float diff = 0;

            for (i = l; i < r; i++)
                diff += mid[i][c];
            diff /= (r - l) * 2;
            for (side = 0; side < 2; side++)
                for (i = 0; i < FADE; i++) {
                    int p = side ? (seam + i) % size : (seam - 1 - i + size) % size, v;

                    p = vertical ? a * REEF_W + p : p * REEF_W + a;
                    v = tint[p][c] + (int)((side ? -diff : diff) * (1 - (float)i / FADE));
                    tint[p][c] = v < -127 ? -127 : v > 127 ? 127 : v;
                }
        }
    }
}

static void Blend_Seams(void)
{
    memset(tint, 0, sizeof tint);
    Seam(REEF_H, SCREEN_W, 1);
    Seam(REEF_H, 1024, 1);
    Seam(REEF_H, 0, 1);
    Seam(REEF_W, SCREEN_H, 0);
    Seam(REEF_W, 640, 0);
    tinted = 1;
}

/* a coral in front of the creatures: it is a part of the painting, with its shades */
static void Coral(Image *img, int w, int h, int x, int y, int ox, int oy, int blend)
{
    ImgFrame *f = &img->frame[0];
    int r, i;

    Put(pix, w, h, img, 0, x, y, 0, NULL);
    if (!blend)
        return;
    for (r = y < 0 ? -y : 0; r < f->h && y + r < h; r++) {
        u8 *row = (u8 *)img + f->bits + r * f->pitch + 4;

        for (i = x < 0 ? -x : 0; i < f->w && x + i < w; i++)
            if (row[i] != 0 && oy + y + r < REEF_H)
                memcpy(shade[(y + r) * w + x + i], tint[(oy + y + r) * REEF_W + (ox + x + i) % REEF_W], 4);
    }
}

/* an arrow over the fish, or under it at the top of the reef */
static void Mark(int w, int h, int x, int top, int bottom, int blend)
{
    static int light, dark, found;
    int r, i, up = top < 22, y = up ? bottom + 5 : top - 6;

    if (!found) {
        int c[3], best = -1, least = 999;

        for (i = 0; i < 256; i++) {
            port_colour(i, c);
            if (c[0] + c[1] - c[2] > best)
                best = c[0] + c[1] - c[2], light = i;
            if (c[0] + c[1] + c[2] < least)
                least = c[0] + c[1] + c[2], dark = i;
        }
        found = 1;
    }
    for (r = -1; r < 13; r++)
        for (i = -r / 2 - 2; i <= r / 2 + 2; i++) {
            int px = (x + i + REEF_W) % REEF_W, py = up ? y + r : y - r;
            int edge = r < 0 || r > 11 || abs(i) > r / 2;

            if (py < 0 || py >= h || px >= w)
                continue;
            pix[py * w + px] = edge ? dark : light;
            if (blend)
                memset(shade[py * w + px], 0, 4);
        }
}

/* --- coming and going --- */

/* chooses reef_hole: the colour least like any in the info window and its icon, which are drawn over the reef */
static void Find_Hole(void)
{
    static const u8 used[16][3] = {
        { 0, 0, 0 }, { 128, 0, 0 }, { 0, 128, 0 }, { 128, 128, 0 }, { 0, 0, 128 }, { 128, 0, 128 }, { 0, 128, 128 },
        { 128, 128, 128 }, { 192, 192, 192 }, { 255, 0, 0 }, { 0, 255, 0 }, { 255, 255, 0 }, { 0, 0, 255 },
        { 255, 0, 255 }, { 0, 255, 255 }, { 255, 255, 255 }
    };
    int i, k, best = -1;

    for (i = 0; i < 256; i++) {
        int c[3], least = 0x7fffffff;

        port_colour(i, c);
        for (k = 0; k < 16; k++) {
            int r = c[0] - used[k][0], g = c[1] - used[k][1], b = c[2] - used[k][2];

            if (r * r + g * g + b * b < least)
                least = r * r + g * g + b * b;
        }
        if (least > best) {
            best = least;
            reef_hole = i;
        }
    }
}

/* Screen_Enter, for the whole reef */
void Reef_Enter(void)
{
    RECT all = { 0, 0, REEF_W, REEF_H };
    i16 i;

    g_needsPaint = 1;
    reef_wide = 1;
    g_screenShown = g_fish->screen;
    g_stageMem = GlobalAlloc(GMEM_FIXED, sizeof(Stage));
    g_stage = GlobalLock(g_stageMem);
    Stage_Init(g_stage, &all);
    g_gridY = g_gridX = 0;                        /* the stage's origin is the reef's */
    g_spongeImage = NULL;                              /* the game's own sponges */
    g_spongeRects = NULL;
    g_spongeRectsRes = 0;
    g_spongeCount = 0;
    for (i = 0; i < 10; i++)
        g_spongeSlot[i] = g_spongeStage[i] = -1;
    memset(moved, 0, sizeof moved);
    tinted = 0;
    Load_Painting();
    Load_Corals();
    Load_Sponges();
    Draw_Sponges();
    Reef_AddSprites();
    Stage_StartAnims();
    g_fish->state = STATE_PLAYER;
    Painted_Load(g_fish->screen);
    Find_Hole();
    memset(g_screenDib->bits, reef_hole, SCREEN_W * WINDOW_H);
    cam_set = 0;
    Reef_Draw(g_stage, 1);
    InvalidateRect(g_hwnd, NULL, 0);
}

/* with Screen_Leave */
void Reef_Leave(void)
{
    if (reef_wide) {
        Free_Sponges();
        painted = -1;                           /* it has the sponges as they were eaten */
        reef_wide = 0;
    }
}

int Game_Running(void)
{
    return g_stage != NULL && (g_mode == MODE_PLAYING || g_mode == MODE_PAUSED || g_mode == MODE_INFO);
}

int Game_Ready(void)
{
    return g_fish != NULL && g_gridScreens[2][2] != 0;         /* Grid_Init, the last before the title */
}

int Game_Playing(void)
{
    return g_stage != NULL && g_mode == MODE_PLAYING;
}

static void Change(int view, int native)
{
    int again = g_stage != NULL && (view != REEF_SCREENS || native) != reef_wide;

    if (again) {
        if (g_mode == MODE_INFO)
            Info_Hide(g_hwnd);
        Screen_Leave();
    }
    reef_view = view;
    reef_native = native;
    cam_set = 0;
    if (again)
        Screen_Enter();
    port_reef_changed();
}

void Reef_SetView(int view)
{
    if (view != reef_view)
        Change(view, reef_native);
}

void Reef_SetNative(int on)
{
    if (on != reef_native)
        Change(reef_view, on);
}

void Reef_SetZoom(int zoom)
{
    if (zoom >= 0 && zoom < REEF_ZOOMS)
        reef_zoom = zoom;
}

/* --- drawing --- */

/* in place of Stage_Draw: notes where the creatures are now, and forgets the ones that have gone */
void Reef_Draw(Stage *stage, i16 step)
{
    Sprite *s, *next;
    DWORD now = GetTickCount();

    g_needsPaint = 0;
    if (step) {
        step_ms = now - step_time < 25 ? 1 : now - step_time > 100 ? 100 : now - step_time;
        step_time = now;
    }
    for (s = stage->first; s != NULL; s = next) {
        int i = s - g_sprites;

        next = s->next;
        if (s->deleted != 0) {
            moved[i].x1 = 0;
            s->old.shown = 0;
            Stage_Remove(stage, s);
            continue;
        }
        if (step || s->old.shown == 0) {
            i16 x = s->cur.pos.x, y = s->cur.pos.y;

            if (s->old.shown == 0 || !step) {
                moved[i].x1 = x;
                moved[i].y1 = y;
            }
            moved[i].x0 = moved[i].x1;
            moved[i].y0 = moved[i].y1;
            if (x - moved[i].x0 > REEF_RIGHT / 2)           /* it came round the reef's end */
                moved[i].x0 += REEF_RIGHT;
            else if (x - moved[i].x0 < -REEF_RIGHT / 2)
                moved[i].x0 -= REEF_RIGHT;
            if (abs(x - moved[i].x0) > 60 || abs(y - moved[i].y0) > 60) {   /* it turned: its picture jumps */
                moved[i].x0 = x;
                moved[i].y0 = y;
            }
            moved[i].x1 = x;
            moved[i].y1 = y;
        }
        s->old = s->cur;
        s->redraw = 0;
    }
    if (step)
        Draw_Sponges();
}

/* the window has a hole for the reef */
void Reef_Paint(u16 dc)
{
    Dib_Show(dc, g_screenDib, 0, 0, 0, 0, SCREEN_W, SCREEN_H);
}

static void Sprite_At(Sprite *s, float part, int *x, int *y)
{
    int i = s - g_sprites;

    *x = (int)floorf(moved[i].x0 + (moved[i].x1 - moved[i].x0) * part + 0.5f) + s->cur.rect.left - s->cur.pos.x;
    *y = (int)floorf(moved[i].y0 + (moved[i].y1 - moved[i].y0) * part + 0.5f) + s->cur.rect.top - s->cur.pos.y;
}

static float Part(void)
{
    float part = (float)(GetTickCount() - step_time) / step_ms;

    return !reef_smooth || part > 1 ? 1 : part;
}

/* how much of the reef the game's window shows */
static void View_Size(int *w, int *h)
{
    int zoom = reef_view == REEF_SCREENS ? 0 : reef_zoom;

    *w = reef_view == REEF_WHOLE ? REEF_W : zooms[zoom].w;
    *h = reef_view == REEF_WHOLE ? REEF_H : zooms[zoom].h;
}

int Reef_MoreRows(void)
{
    int w, h;

    View_Size(&w, &h);
    return (REEF_H - h) * SCREEN_H / h;
}

/* Where the camera is to show one screen in the middle; on a tall display, at the top. It stays there until the fish
 * leaves the picture, which is larger than the screen: changing at the screen's edge would take the pointer along. */
static void Screen_Camera(float *x, float *y, int w, int h)
{
    static int screen;
    float d;
    int again;

    if (!cam_set)
        screen = g_fish->screen;
    for (again = 0; again < 2; again++) {
        *x = screen % 3 * SCREEN_W + SCREEN_W / 2 - w / 2;
        *y = screen / 3 * SCREEN_H;
        if (*y > REEF_H - h)
            *y = REEF_H - h;
        d = g_fish->pos.x - (*x + w / 2);
        d -= REEF_W * floorf(d / REEF_W + 0.5f);
        if (screen == g_fish->screen || (fabsf(d) < w / 2 && g_fish->pos.y >= *y && g_fish->pos.y < *y + h))
            return;
        screen = g_fish->screen;
        Sound_Play(SOUND_NEW_SCREEN);
    }
}

static void Camera(float part, int w, int h)
{
    DWORD now = GetTickCount();
    float x, y, d;

    if (reef_view == REEF_WHOLE) {
        cam_x = cam_y = 0;
        cam_set = 0;
        return;
    }
    if (reef_view == REEF_SCREENS) {
        Screen_Camera(&x, &y, w, h);
    } else if (g_fish->sprite != NULL && g_fish->sprite != (Sprite *)NOT_SHOWN) {
        Sprite *s = g_fish->sprite;
        int sx, sy;

        Sprite_At(s, part, &sx, &sy);
        x = sx + (s->cur.rect.right - s->cur.rect.left) / 2 - w / 2;
        y = sy + (s->cur.rect.bottom - s->cur.rect.top) / 2 - h / 2;
    } else {
        x = g_fish->pos.x - w / 2;
        y = g_fish->pos.y - h / 2;
    }
    if (!cam_set || (reef_view == REEF_SCREENS && !reef_smooth)) {
        cam_x = x;
        cam_y = y;
        cam_set = 1;
    } else {
        d = x - cam_x;
        d -= REEF_W * floorf(d / REEF_W + 0.5f);        /* the short way round */
        part = 1 - expf(-(float)(now - cam_time) / 120);
        cam_x += d * part;
        cam_y += (y - cam_y) * part;
    }
    cam_time = now;
    if (cam_y < 0)
        cam_y = 0;
    if (cam_y > REEF_H - h)
        cam_y = REEF_H - h;
    cam_x -= REEF_W * floorf(cam_x / REEF_W);
}

static int frame_w = SCREEN_W;                       /* the picture's width, with the sides */

int Reef_Frame(const uint8_t **out, const int8_t **add, int *vw, int *vh, int *base, float *fx, float *fy)
{
    int w, h, ox, oy, y, i, x, blend = reef_blend;
    float part;
    Sprite *s;

    if (!reef_wide || g_stage == NULL || g_mode == MODE_TITLE || g_mode == MODE_RULERS)
        return 0;
    part = Part();
    View_Size(&w, &h);
    *base = w;
    w += (reef_side * w + 511) / SCREEN_W * 2;
    frame_w = w = w > REEF_W ? REEF_W : w;
    h += (reef_tall * h + SCREEN_H - 1) / SCREEN_H;
    h = h > REEF_H ? REEF_H : h;
    Camera(part, w, h);
    ox = (int)cam_x;
    oy = (int)cam_y;
    if (blend && !tinted)
        Blend_Seams();
    *out = pix;
    *add = blend ? shade[0] : NULL;
    *vw = w++;
    *vh = h++;
    *fx = cam_x - ox;
    *fy = cam_y - oy;
    for (y = 0; y < h; y++) {
        u8 *from = back + (oy + y < REEF_H ? oy + y : REEF_H - 1) * REEF_W, *to = pix + y * w;
        int n = w;

        x = ox % REEF_W;
        while (n > 0) {
            int k = REEF_W - x < n ? REEF_W - x : n;

            memcpy(to, from + x, k);
            if (blend)
                memcpy(shade[to - pix], tint[from + x - back], k * 4);
            to += k;
            n -= k;
            x = 0;
        }
    }
    for (s = g_stage->first; s != NULL; s = s->next) {
        if (s->cur.shown == 0 || s->deleted != 0 || s->image == NULL)
            continue;
        Sprite_At(s, part, &x, &y);
        for (i = -REEF_W; i <= REEF_W; i += REEF_W)
            Put(pix, w, h, s->image, s->cur.cell, x - ox + i, y - oy, s->flip, blend ? shade : NULL);
    }
    for (i = 0; i < g_stage->corals; i++) {
        Image *img = g_stage->coral[i];

        x = g_stage->coralRect[i].left + img->frame[0].x - ox;
        y = g_stage->coralRect[i].top + img->frame[0].y - oy;
        Coral(img, w, h, x, y, ox, oy, blend);
        if (x < 0)                              /* its other end, or all of it */
            Coral(img, w, h, x + REEF_W, y, ox, oy, blend);
    }
    if (reef_mark && reef_view == REEF_WHOLE && g_fish->sprite != NULL && g_fish->sprite != (Sprite *)NOT_SHOWN) {
        Sprite_At(g_fish->sprite, part, &x, &y);
        Mark(w, h, x + (g_fish->sprite->cur.rect.right - g_fish->sprite->cur.rect.left) / 2, y,
             y + g_fish->sprite->cur.rect.bottom - g_fish->sprite->cur.rect.top, blend);
    }
    return 1;
}

/* --- next to the game's own picture, on a wide display --- */

int Game_Beside(int y, int right, uint8_t *out, int n, int *fade)
{
    int i;
    ImgFrame *f;
    u8 *row;

    if (!Game_Ready())
        return 0;
    if (Game_Running()) {                       /* the reef goes on there, but nobody swims in it */
        int screen = g_screenShown, x;

        if (y >= SCREEN_H || screen < 0 || screen > 8 || reef_wide)
            return 0;
        if (painted != g_extras)
            Load_Painting();
        x = screen % 3 * SCREEN_W + (right ? SCREEN_W : REEF_RIGHT);
        for (i = 0; i < n; i++)
            out[i] = back[(screen / 3 * SCREEN_H + y) * REEF_W + (x + (right ? i : REEF_W - i % REEF_W)) % REEF_W];
        *fade = 900;
        return 120;
    }
    if (g_mode > 1 || g_backdrop == NULL)
        return 0;
    f = &g_backdrop->frame[0];
    if (y >= f->h)
        y = f->h - 1;
    row = (u8 *)g_backdrop + f->bits + y * f->pitch + 4;
    for (i = 0; i < n; i++)                     /* the title: its painting's reflection, for a little way */
        out[i] = i < f->w - 4 ? row[right ? f->w - 3 - i : 2 + i] : 0;   /* not its edges, which have odd dots */
    *fade = 150;
    return 170;
}

/* --- the pointer --- */

/* The rows of a tall display come after the status line for the pointer, but before it in the picture. */
static i16 Row(i16 y)
{
    return y < SCREEN_H ? y : y < WINDOW_H ? y + reef_tall : y - (WINDOW_H - SCREEN_H);
}

/* a point of the window: does it show the reef? */
int Reef_Over(POINT p)
{
    return p.x >= -reef_side && p.x < SCREEN_W + reef_side && p.y >= 0 && Row(p.y) < SCREEN_H + reef_tall;
}

/* from the game's window, where the view fills 512 x 320 and what is around it, to the reef; x can be beyond its ends */
static POINT In_View(POINT p)
{
    int w, h;

    p.y = Row(p.y);
    View_Size(&w, &h);
    p.x = (i16)(cam_x + frame_w / 2 + (p.x + 0.5f - 256) * w / SCREEN_W);
    p.y = (i16)(cam_y + (p.y + 0.5f) * h / SCREEN_H);
    return p;
}

/* a point of the window as the reef's, or itself while one screen is shown */
POINT Reef_Point(POINT p)
{
    if (reef_wide) {
        p = In_View(p);
        p.x = (p.x % REEF_W + REEF_W) % REEF_W;
    }
    return p;
}

/* where the fish is to go, for Player_Move */
void Reef_Pointer(POINT *p)
{
    i16 wx = p->x, wy = Row(p->y);

    *p = In_View(*p);
    if (reef_view == REEF_WHOLE) {
        if (wx < 5)                             /* over the edge and round, as between the screens */
            p->x = -100;
        else if (wx > 507)
            p->x = REEF_RIGHT + 100;
    } else {
        /* the view may lie across the reef's end */
        while (p->x - g_fish->pos.x > REEF_RIGHT / 2)
            p->x -= REEF_RIGHT;
        while (p->x - g_fish->pos.x < -REEF_RIGHT / 2)
            p->x += REEF_RIGHT;
    }
    if (reef_view == REEF_SCREENS) {            /* over the picture's edge, as in the original */
        if (wx < 5 - reef_side)
            p->x -= 100;
        else if (wx > 507 + reef_side)
            p->x += 100;
        if (wy < 5)
            p->y -= 100;
        else if (wy > 315 + reef_tall)
            p->y += 100;
    }
    if (p->y > REEF_H - 1)
        p->y = REEF_H - 1;
}

/* the creature at a point of the reef: the nearest within some of the window's pixels */
Sprite *Reef_SpriteAt(POINT p, i16 margin, i16 player)
{
    Sprite *s, *best = NULL;
    i32 least = 0x7fffffff;
    int w, h;

    View_Size(&w, &h);
    margin = margin * w / SCREEN_W;
    for (s = g_stage->first; s != NULL; s = s->next) {
        RECT r = s->cur.rect;
        i32 dx, dy;

        if (s->fish == NULL || s->species == SP_GRASS || (!player && s->slot == 0))
            continue;
        dx = Reef_Shift((r.left + r.right) / 2, p.x) - (r.left + r.right) / 2;
        dy = p.y - (r.top + r.bottom) / 2;
        if (labs(dx) > (r.right - r.left) / 2 + margin || labs(dy) > (r.bottom - r.top) / 2 + margin)
            continue;
        if (dx * dx + dy * dy < least) {
            least = dx * dx + dy * dy;
            best = s;
        }
    }
    return best;
}

i16 Reef_SpongeAt(POINT p, i16 *fish)
{
    int n = p.y / SCREEN_H * 3 + p.x / SCREEN_W, i;

    if (n < 0 || n > 8)
        return 0;
    p.x %= SCREEN_W;
    p.y %= SCREEN_H;
    for (i = 0; i < sponge[n].count; i++)
        if (PtInRect(&sponge[n].at[i], p) != 0) {
            *fish = sponge[n].fish[i];
            return 1;
        }
    return 0;
}

/* what is painted there (PNTRES) goes by screen: the point becomes one of its screen's */
POINT Reef_PaintAt(POINT p)
{
    static i16 loaded;
    i16 n = p.y / SCREEN_H * 3 + p.x / SCREEN_W;

    if (n >= 0 && n < 9) {
        Painted_Free();
        Painted_Load(n);
        loaded = n;
    }
    p.x -= loaded % 3 * SCREEN_W;
    p.y -= loaded / 3 * SCREEN_H;
    return p;
}

/* --- for a gamepad or the keyboard --- */

/* goes for the nearest thing the player's fish can eat */
void Game_BiteNearest(void)
{
    Species *me;
    i16 i, best = 0, least = 260;

    if (!Game_Playing() || !(g_fish->state & STATE_PLAYER))
        return;
    me = Species_Get(g_fish->species);
    for (i = 1; i < CREATURES; i++) {
        i16 d;

        if (g_fish[i].state & (STATE_HIDDEN | STATE_DEAD) || g_fish[i].species >= SPECIES ||
            (!reef_wide && g_fish[i].screen != g_fish->screen))
            continue;
        if (me->eats[g_fish[i].species] != BITE_FOOD && me->eats[g_fish[i].species] != BITE_CHUNK)
            continue;
        d = Reef_Distance(g_fish->pos, g_fish[i].pos);
        if (d < least) {
            least = d;
            best = i;
        }
    }
    if (best != 0)
        Player_Attack(best);
}
