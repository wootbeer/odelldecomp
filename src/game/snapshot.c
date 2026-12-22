/* Save states and rewinding: a game as it was at a moment.

   A snapshot is what a saved game holds (Save_Head, Save_Fish), which was never enough for a game in the middle of
   something, and the few other variables that matter. The screen is made again from it, as when a game is loaded. */
#include <stdio.h>
#include <time.h>

#include "odell.h"

#define FISH_BYTES (119 * 48)

typedef struct {
    u8 head[64];
    u8 fish[FISH_BYTES];
    i16 more[8];
    u32 seed;
    char file[80], title[14];   /* the saved game it belongs to */
    u8 pad[2];
} Snapshot;

typedef struct {
    char magic[4];              /* ODS1 */
    u32 size;
    i32 score;
    i16 kind;
    char when[18];
} StateHead;

static i16 *const more[8] = {
    (i16 *)&g_0560, &g_0562, &g_0564, &g_0566, &g_0568, &g_056a, &g_060c, &g_065a
};

static void Take(Snapshot *s)
{
    int i;

    memset(s, 0, sizeof *s);
    Save_Head(s->head, 0);
    Save_Fish(s->fish, sub_6_0082(), 0);
    for (i = 0; i < 8; i++)
        s->more[i] = *more[i];
    s->seed = port_rand(0, 0);
    memcpy(s->file, g_0e0e, sizeof s->file);
    memcpy(s->title, g_0e00, sizeof s->title);
}

/* a file may be damaged */
static int Sane(const Snapshot *s)
{
    static Fish fish[119];
    int i;

    if (s->more[4] < 0 || s->more[4] > 1 || (s->more[4] != 0 && (s->more[5] < 0 || s->more[5] > 81)))
        return 0;
    if (*(const i16 *)s->head < 0 || *(const i16 *)s->head > 3)
        return 0;
    Save_Fish((u8 *)s->fish, fish, 1);
    for (i = 0; i < 119; i++) {
        const Fish *f = &fish[i];

        if (f->species > 82 || f->screen < 0 || f->screen > 8 || f->other < 0 || (f->other > 118 && f->other != 255) ||
            f->custom < 0 || f->custom > 81 || f->pos.x < 0 || f->pos.x > 1535 || f->pos.y < 0 || f->pos.y > 959)
            return 0;
    }
    return 1;
}

static void Menu_Saving(void)
{
    UINT how = g_0cb0 == 0 ? 3 : 0;

    EnableMenuItem(GetMenu(g_hwnd), 104, how);
    EnableMenuItem(GetMenu(g_hwnd), 120, how);
}

static void Put_Back(const Snapshot *s)
{
    int i, running = g_stage != NULL;

    if (running) {
        if (g_0cac == 4)
            sub_7_0cba(g_hwnd);
        Screen_Leave();
        sub_6_0067();
        g_0cac = 2;
        SetWindowText(g_0dfe, "Info");
    }
    if (g_0568 != 0) {          /* as when a game ends */
        sub_4_1156();
        g_0ef2[20].loaded = 0;
    }
    Save_Head((u8 *)s->head, 1);
    Save_Fish((u8 *)s->fish, g_fish, 1);
    for (i = 0; i < 8; i++)
        *more[i] = s->more[i];
    port_rand(1, s->seed);
    memcpy(g_0e0e, s->file, sizeof s->file);
    memcpy(g_0e00, s->title, sizeof s->title);
    g_0e0e[sizeof s->file - 1] = g_0e00[sizeof s->title - 1] = 0;
    Reef_Attach(g_fish);
    if (g_0568 != 0)
        sub_4_0842();
    if (running) {
        Menu_Saving();
        Screen_Enter();
    } else
        Game_Begin();
}

/* --- save states --- */

int State_Save(int slot)
{
    StateHead h;
    Snapshot s;
    time_t now = time(NULL);
    FILE *f;
    int ok;

    if (!Game_Running() || g_fish->state & 0x400)
        return 0;
    Take(&s);
    memset(&h, 0, sizeof h);
    memcpy(h.magic, "ODS1", 4);
    h.size = sizeof s;
    h.score = g_0cbe;
    h.kind = g_0cb0;
    strftime(h.when, sizeof h.when, "%Y-%m-%d %H:%M", localtime(&now));
    if ((f = fopen(port_state_file(slot), "wb")) == NULL)
        return 0;
    ok = fwrite(&h, sizeof h, 1, f) == 1 && fwrite(&s, sizeof s, 1, f) == 1;
    return fclose(f) == 0 && ok;
}

static FILE *Open(int slot, StateHead *h)
{
    FILE *f = fopen(port_state_file(slot), "rb");

    if (f == NULL)
        return NULL;
    if (fread(h, sizeof *h, 1, f) != 1 || memcmp(h->magic, "ODS1", 4) != 0 || h->size != sizeof(Snapshot) ||
        h->kind < 0 || h->kind > 3) {
        fclose(f);
        return NULL;
    }
    h->when[sizeof h->when - 1] = 0;
    return f;
}

int State_Load(int slot)
{
    StateHead h;
    Snapshot s;
    FILE *f = Open(slot, &h);
    int ok;

    if (f == NULL)
        return 0;
    ok = fread(&s, sizeof s, 1, f) == 1;
    fclose(f);
    if (!ok || !Sane(&s))
        return 0;
    Rewind_Forget();
    Put_Back(&s);
    return 1;
}

int State_Label(int slot, char *text, int n)
{
    static const char *const names[4] = { "Practice", "Challenge", "Tournament", "Create-A-Fish" };
    StateHead h;
    FILE *f = Open(slot, &h);

    if (f == NULL) {
        snprintf(text, n, slot ? "&%d: empty" : "&Automatic: empty", slot);
        return 0;
    }
    fclose(f);
    if (slot == 0)
        snprintf(text, n, "&Automatic: %s, %s", h.when, names[h.kind]);
    else if (h.kind == 0)
        snprintf(text, n, "&%d: %s, %s", slot, h.when, names[0]);
    else
        snprintf(text, n, "&%d: %s, %s, %ld", slot, h.when, names[h.kind], (long)h.score);
    return 1;
}

/* --- rewinding --- */

#define EVERY 10                /* steps of the game: half a second */
#define KEPT 240                /* two minutes */

static Snapshot ring[KEPT];
static int head, count, steps;

void Rewind_Forget(void)
{
    count = steps = 0;
}

void Rewind_Note(void)
{
    if (!Game_Playing() || g_fish->state & 0x400)
        return;
    if (++steps < EVERY)
        return;
    steps = 0;
    Take(&ring[head]);
    head = (head + 1) % KEPT;
    if (count < KEPT)
        count++;
}

int Rewind_Step(int n)
{
    if (count == 0)
        return 0;
    if (n > count)
        n = count;
    head = (head + KEPT - n) % KEPT;
    count -= n;
    steps = 0;
    Put_Back(&ring[head]);
    return 1;
}
