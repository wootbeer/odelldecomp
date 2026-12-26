/* options.c: the command line's words for the settings of port.ini, and --help */
#include "w32_internal.h"
#ifdef _WIN32
#include <io.h>
__declspec(dllimport) int __stdcall AttachConsole(unsigned long process);
#endif

/* words: the setting's values from 0 on. Or a number from least to most; the setting is less by `less`. */
static const struct {
    const char *option, *setting, *words;
    int least, most, less;
    const char *help;
} options[] = {
    {"--view", "reef", "screen|scrolling|whole", 0, 0, 0, "one screen, a camera that follows, or the whole reef"},
    {"--camera", "zoom", NULL, 1, 5, 1, "how far the scrolling reef's camera is"},
    {"--widescreen", "wide", "off|sides|native", 0, 0, 0, "black bars, darker sides, or the living reef"},
    {"--aspect", "shape", "window|4:3|16:10|16:9|21:9|32:9", 0, 0, 0, "the picture's shape"},
    {"--scaling", "scaling", "sharp|smooth|whole", 0, 0, 0, "whole: whole multiples only"},
    {"--filter", "filter", "none|scanlines|monitor", 0, 0, 0, "a screen of its time"},
    {"--smooth-text", "text", "off|on", 0, 0, 0, "text at the display's own resolution"},
    {"--smooth-motion", "smooth", "off|on", 0, 0, 0, "smooth movement in the large reef"},
    {"--blend-seams", "blend", "off|on", 0, 0, 0, "the nine paintings' colours meet"},
    {"--mark-fish", "mark", "off|on", 0, 0, 0, "an arrow over your fish in the whole reef"},
    {"--menu-bar", "hidebar", "show|hide", 0, 0, 0, "while you play"},
    {"--touch", "touch", "hidden|auto|always", 0, 0, 0, "the touch buttons; auto: not with a gamepad"},
    {"--speed", "speed", NULL, 1, 100, 0, "times as fast; the menu has 1 to 4"},
    {"--volume", "volume", NULL, 0, 100, 0, "of everything"},
    {"--sounds", "effects", NULL, 0, 100, 0, "the sounds' volume"},
    {"--music", "music", NULL, 0, 100, 0, "the music's volume"},
};

#define OPTIONS (int)(sizeof options / sizeof options[0])

/* a whole number and nothing else */
static int number(const char *s, int *v)
{
    char *end;
    long n = strtol(s, &end, 10);

    *v = (int)n;
    return end != s && !*end && n >= 0 && n < 100000;
}

/* arg's place in "a|b|c", or -1 */
static int word_at(const char *words, const char *arg)
{
    size_t n, len = strlen(arg);
    int i;

    for (i = 0;; i++) {
        n = strcspn(words, "|");
        if (n == len && !strncasecmp(words, arg, n))
            return i;
        if (!words[n])
            return -1;
        words += n + 1;
    }
}

int option_set(const char *option, const char *arg)
{
    int i, v;

    if (!strcmp(option, "--key") || !strcmp(option, "--button"))
        return port_bind(arg, option[2] == 'b') ? 1 : -1;
    if (!strcmp(option, "--set"))
        return port_setting(arg) ? 1 : -1;
    for (i = 0; i < OPTIONS; i++)
        if (!strcmp(option, options[i].option)) {
            if (options[i].words)
                v = word_at(options[i].words, arg);
            else if (!number(arg, &v) || v < options[i].least || v > options[i].most)
                return -1;
            else
                v -= options[i].less;
            if (v < 0)
                return -1;
            port_set_value(options[i].setting, v);
            return 1;
        }
    return 0;
}

int option_size(const char *arg, int *w, int *h)
{
    char rest;

    return sscanf(arg, "%dx%d%c", w, h, &rest) == 2 && *w >= 160 && *h >= 120 && *w <= 16384 && *h <= 16384;
}

/* to the terminal the program was started from. Windows gives a program with windows none by itself. */
static void print(const char *text)
{
#ifdef _WIN32
    if (_get_osfhandle(_fileno(stdout)) < 0 && (!AttachConsole((unsigned long)-1) || !freopen("CONOUT$", "w", stdout))) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Odell Down Under", text, NULL);
        return;
    }
#endif
    fputs(text, stdout);
    fflush(stdout);
}

void option_version(void) { print("Odell Down Under port " PORT_VERSION "\n"); }

void option_help(void)
{
    char text[6000], value[64];
    size_t at;
    int i;

    at = (size_t)snprintf(text, sizeof text,
        "Odell Down Under port " PORT_VERSION "\n\n"
        "  --game DIR           the folder of the game's files (normally gamefiles)\n"
        "  --data-dir DIR       the folder for saves and settings (normally userdata, next to the program)\n"
        "  --fullscreen, --windowed\n"
        "  --size WxH           the window's size, such as 1280x720\n"
        "  --scale N            or N times the game's\n\n"
        "Settings, for this run only (the Port menu's are kept):\n");
    for (i = 0; i < OPTIONS; i++) {
        if (options[i].words)
            snprintf(value, sizeof value, "%s", options[i].words);
        else
            snprintf(value, sizeof value, "%d-%d", options[i].least, options[i].most);
        at += (size_t)snprintf(text + at, sizeof text - at, "  %s %s\n        %s\n", options[i].option, value, options[i].help);
    }
    at += (size_t)snprintf(text + at, sizeof text - at,
        "  --key ACTION=KEY     such as bite=F\n"
        "  --button ACTION=BUTTON     a gamepad's, such as bite=x or rewind=lefttrigger\n"
        "        actions:");
    for (i = 0; i < port_action_count(); i++)
        at += (size_t)snprintf(text + at, sizeof text - at, "%s%s", i == 9 ? "\n                 " : " ", port_action_name(i));
    snprintf(text + at, sizeof text - at, "\n  --set NAME=VALUE     a line of port.ini\n\n  --help, --version\n");
    print(text);
}
