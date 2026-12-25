/* snapshot.c: save states and rewinding.

   A snapshot is what a saved game holds (Save_Head, Save_Fish) plus the few variables that matter in the middle of a
   game. The screen isn't in it: it is made again, as when a saved game is loaded. */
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
    (i16 *)&g_biteResult, &g_bitten, &g_deathCause, &g_killer, &g_ownFish, &g_ownSpecies, &g_healthWarned, &g_goalSet
};

static void Take(Snapshot *s)
{
    int i;

    memset(s, 0, sizeof *s);
    Save_Head(s->head, 0);
    Save_Fish(s->fish, Reef_FishToSave(), 0);
    for (i = 0; i < 8; i++)
        s->more[i] = *more[i];
    s->seed = port_rand(0, 0);
    memcpy(s->file, g_saveFile, sizeof s->file);
    memcpy(s->title, g_saveTitle, sizeof s->title);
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

        if (f->species > SPECIES || f->screen < 0 || f->screen > 8 || f->other < 0 ||
            (f->other > 118 && f->other != NONE) || f->custom < 0 || f->custom > 81 || f->pos.x < 0 ||
            f->pos.x > 1535 || f->pos.y < 0 || f->pos.y > 959)
            return 0;
    }
    return 1;
}

static void Menu_Saving(void)
{
    UINT how = g_gameKind == GAME_PRACTICE ? 3 : 0;

    EnableMenuItem(GetMenu(g_hwnd), CMD_SAVE, how);
    EnableMenuItem(GetMenu(g_hwnd), CMD_SAVE_AS, how);
}

static void Put_Back(const Snapshot *s)
{
    int i, running = g_stage != NULL;

    if (running) {
        if (g_mode == MODE_INFO)
            Info_Hide(g_hwnd);
        Screen_Leave();
        Reef_Close();
        g_mode = MODE_PLAYING;
        SetWindowText(g_infoButton, "Info");
    }
    if (g_ownFish != 0) {          /* as when a game ends */
        CreateFish_Free();
        g_species[SP_OWN_FISH].loaded = 0;
    }
    Save_Head((u8 *)s->head, 1);
    Save_Fish((u8 *)s->fish, g_fish, 1);
    for (i = 0; i < 8; i++)
        *more[i] = s->more[i];
    port_rand(1, s->seed);
    memcpy(g_saveFile, s->file, sizeof s->file);
    memcpy(g_saveTitle, s->title, sizeof s->title);
    g_saveFile[sizeof s->file - 1] = g_saveTitle[sizeof s->title - 1] = 0;
    Reef_Attach(g_fish);
    if (g_ownFish != 0)
        CreateFish_LoadForGame();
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

    if (!Game_Running() || g_fish->state & STATE_DEAD)
        return 0;
    Take(&s);
    memset(&h, 0, sizeof h);
    memcpy(h.magic, "ODS1", 4);
    h.size = sizeof s;
    h.score = g_score;
    h.kind = g_gameKind;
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
    if (!Game_Playing() || g_fish->state & STATE_DEAD)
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
