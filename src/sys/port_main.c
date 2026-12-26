/* port_main.c: finds the game's files, checks them, opens the window and runs the game's own WinMain.
 *
 * The player's options are in options.c. And --headless: no window, for tests.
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

/* The folder for saves and settings: userdata next to the program, so that all of it can be moved together. If that
 * can't be written, or on Android, the system's place for them. What an earlier version left there is copied. */
static const char *data_dir(void)
{
    static char near_it[1024], system_dir[1024];
    char *pref = SDL_GetPrefPath("", "Odell Down Under"), *base;
    char part[1040];
    int ok = 0;

    snprintf(system_dir, sizeof system_dir, "%s", pref ? pref : ".");
    SDL_free(pref);
#ifndef __ANDROID__
    if ((base = SDL_GetBasePath()) != NULL) {
        snprintf(near_it, sizeof near_it, "%suserdata", base);
        snprintf(part, sizeof part, "%s.new", near_it);
        SDL_free(base);
        /* copied under another name first: half a copy is never used */
        if (!w32_folder_exists(near_it) && w32_folder_has_files(system_dir))
            ok = w32_copy_folder(system_dir, part) && rename(part, near_it) == 0;
        else
            ok = 1;
        if (ok && w32_folder_ready(near_it)) {
            w32_remove_empty(system_dir);       /* SDL has just made it */
            return near_it;
        }
    }
#endif
    return system_dir;
}

int main(int argc, char **argv)
{
    const char *game = getenv("ODELL_DIR"), *data = NULL;
    const char **set = (const char **)calloc((size_t)argc + 1, 2 * sizeof *set);        /* options and arguments */
    char exe_path[1200], err[400];
    int i, nsets = 0, scale = 0, w = 0, h = 0, fullscreen = -1;

    port_actions_reset();
    port_settings_once();       /* the defaults: the options are tried now, and used after port.ini */
    for (i = 1; i < argc; i++) {
        char *option = argv[i], *eq = strchr(option, '=');
        const char *arg = i + 1 < argc ? argv[i + 1] : NULL;
        int r = 1;

        if (!strcmp(option, "--help") || !strcmp(option, "-h") || !strcmp(option, "/?")) {
            option_help();
            return 0;
        } else if (!strcmp(option, "--version")) {
            option_version();
            return 0;
        } else if (!strcmp(option, "--fullscreen"))
            fullscreen = 1;
        else if (!strcmp(option, "--windowed"))
            fullscreen = 0;
        else if (!strcmp(option, "--headless"))
            port_headless = 1;
        else {
            if (eq) {                   /* --option=argument */
                *eq = 0;
                arg = eq + 1;
            }
            if (!arg)
                r = 0;
            else if (!strcmp(option, "--game"))
                game = arg;
            else if (!strcmp(option, "--data-dir"))
                data = arg;
            else if (!strcmp(option, "--scale"))
                r = (scale = atoi(arg)) > 0 ? 1 : -1;
            else if (!strcmp(option, "--size") && !strchr(arg, '@'))
                r = option_size(arg, &w, &h) ? 1 : -1;
            else if ((r = option_set(option, arg)) == 1) {
                set[2 * nsets] = option;
                set[2 * nsets++ + 1] = arg;
            } else if (r == 0)
                r = script_option(option, arg);
            if (!eq)
                i++;
        }
        if (r != 1) {
            snprintf(err, sizeof err, r ? "%.80s can't be %.200s.\n\n--help lists the options." :
                     "Unknown option, or its value is missing: %.80s\n\n--help lists the options.", option, arg);
            fail(err);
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
    if (!data)
        data = data_dir();
    else if (!w32_folder_ready(data)) {
        snprintf(err, sizeof err, "Saves and settings can't be written in this folder:\n\n%.300s", data);
        fail(err);
        return 1;
    }
    w32_set_dirs(game, data);
    port_settings_load(data);
    for (i = 0; i < nsets; i++)
        option_set(set[2 * i], set[2 * i + 1]);
    port_settings_once();
    free(set);
    if (!port_headless) {
        const char *deck = getenv("SteamDeck");
#ifdef __ANDROID__
        fullscreen = 1;
#endif
        if (fullscreen < 0)
            fullscreen = port_settings.fullscreen || (deck && atoi(deck));
        if (!display_open(scale, w, h, fullscreen)) {
            fprintf(stderr, "odell: %s\n", SDL_GetError());
            return 1;
        }
        if (!w && port_settings.wide)
            display_shape(1);
        sound_init(game);
    }
    script_start();
    i = game_WinMain(w16_LoadLibrary("ODELL.EXE"), 0, "", SW_SHOWNORMAL);
    sound_quit();
    return i;
}
