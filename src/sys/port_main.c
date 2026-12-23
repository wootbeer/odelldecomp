/* port_main.c: finds the game's files, checks them, opens the window and runs the game's own WinMain.
 *
 *   OdellDownUnder [--game DIR] [--fullscreen] [--headless] [--scale N] [--speed N] [--set NAME=VALUE]
 *
 * --game     the folder of the game's files. Without it: ODELL_DIR, then the current and the program's folder, or a
 *            gamefiles folder in them
 * --headless no window, for tests
 * --speed    runs the game's clock N times as fast
 * --set      changes a setting of port.ini for this run (their names are in port.c)
 *
 * script.c has the options that play a test.
 */
#include "w32_internal.h"
#include "ne.h"
#include "sound.h"

int16_t game_WinMain(uint16_t, uint16_t, char *, int16_t);
uint16_t w16_LoadLibrary(const char *);

static void fail(const char *msg)
{
    fprintf(stderr, "odell: %s\n", msg);
    if (!port_headless)
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Odell Down Under", msg, NULL);
}

/* a 16-bit Windows program? (An early version of the port was called odell.exe too.) */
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
    int i, nsets = 0, speed = 0, scale = 0, fullscreen = 0;

    for (i = 1; i < argc; i++) {
        const char *arg = i + 1 < argc ? argv[i + 1] : NULL;

        if (!strcmp(argv[i], "--fullscreen"))
            fullscreen = 1;
        else if (!strcmp(argv[i], "--headless"))
            port_headless = 1;
        else if (arg && !strcmp(argv[i], "--game"))
            game = argv[++i];
        else if (arg && !strcmp(argv[i], "--scale"))
            scale = atoi(argv[++i]);
        else if (arg && !strcmp(argv[i], "--speed"))
            speed = atoi(argv[++i]);
        else if (arg && !strcmp(argv[i], "--set") && nsets < 16)
            sets[nsets++] = argv[++i];
        else if (arg && script_option(argv[i], arg))
            i++;
        else {
            fprintf(stderr, "usage: %s [--game DIR] [--fullscreen] [--headless] [--scale N] [--speed N] "
                            "[--set NAME=VALUE] (tests: see script.c)\n", argv[0]);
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
    if (SDL_Init(SDL_INIT_EVENTS | SDL_INIT_TIMER | (port_headless ? 0 : SDL_INIT_VIDEO)) < 0) {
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
    if (!port_headless) {
        const char *deck = getenv("SteamDeck");
#ifdef __ANDROID__
        fullscreen = 1;
#endif
        if (port_settings.fullscreen || (deck && atoi(deck)))
            fullscreen = 1;
        if (!display_open(scale, fullscreen)) {
            fprintf(stderr, "odell: %s\n", SDL_GetError());
            return 1;
        }
        sound_init(game);
    }
    script_start();
    i = game_WinMain(w16_LoadLibrary("ODELL.EXE"), 0, "", SW_SHOWNORMAL);
    sound_quit();
    return i;
}
