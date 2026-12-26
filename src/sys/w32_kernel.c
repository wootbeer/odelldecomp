/* w32_kernel.c: files, time and random numbers.
 *
 * The game sees two drives: C: is the game's folder, W: the user's folder. Names match in any letter case.
 * Files the game writes to C: go to the user's folder, and are read from there afterwards.
 */
#include <ctype.h>
#ifdef _MSC_VER
#include <io.h>
#ifndef S_ISDIR
#define S_ISDIR(m) (((m) & _S_IFMT) == _S_IFDIR)
#endif
#else
#include <dirent.h>
#endif
#include <stdarg.h>
#include <sys/stat.h>

#include <SDL.h>

#include "w32_internal.h"
#include "ne.h"

#ifdef _MSC_VER
/* the little of dirent.h used here, on the C library's _findfirst */
struct dirent {
    char d_name[260];
};
typedef struct {
    intptr_t h;
    int first;
    struct _finddata_t fd;
    struct dirent e;
} DIR;

static DIR *opendir(const char *dir)
{
    char pat[1100];
    DIR *d = (DIR *)calloc(1, sizeof *d);

    snprintf(pat, sizeof pat, "%s/*", dir);
    d->h = _findfirst(pat, &d->fd);
    if (d->h == -1) {
        free(d);
        return NULL;
    }
    d->first = 1;
    return d;
}

static struct dirent *readdir(DIR *d)
{
    if (!d->first && _findnext(d->h, &d->fd) != 0)
        return NULL;
    d->first = 0;
    snprintf(d->e.d_name, sizeof d->e.d_name, "%s", d->fd.name);
    return &d->e;
}

static void closedir(DIR *d)
{
    _findclose(d->h);
    free(d);
}
#endif

#ifdef _WIN32
#include <direct.h>
#define make_dir(d) _mkdir(d)
#define rmdir _rmdir
#else
#include <unistd.h>
#define make_dir(d) mkdir(d, 0755)
#endif

/* the folder is there or could be made, and files can be written in it */
int w32_folder_ready(const char *dir)
{
    char path[1100];
    FILE *f;

    make_dir(dir);
    snprintf(path, sizeof path, "%s/write.tmp", dir);
    if ((f = fopen(path, "wb")) == NULL)
        return 0;
    fclose(f);
    remove(path);
    return 1;
}

static int copy_file(const char *from, const char *to)
{
    char buf[8192];
    size_t n;
    int ok;
    FILE *in = fopen(from, "rb"), *out = in ? fopen(to, "wb") : NULL;

    ok = out != NULL;
    while (ok && (n = fread(buf, 1, sizeof buf, in)) > 0)
        ok = fwrite(buf, 1, n, out) == n;
    if (in) {
        ok = ok && !ferror(in);
        fclose(in);
    }
    if (out && fclose(out))
        ok = 0;
    return ok;
}

int w32_folder_exists(const char *dir)
{
    struct stat st;

    return stat(dir, &st) == 0 && S_ISDIR(st.st_mode);
}

int w32_folder_has_files(const char *dir)
{
    DIR *d = opendir(dir);
    struct dirent *e;
    int n = 0;

    while (d && (e = readdir(d)) != NULL)
        n += strcmp(e->d_name, ".") && strcmp(e->d_name, "..");
    if (d)
        closedir(d);
    return n;
}

void w32_remove_empty(const char *dir) { rmdir(dir); }

/* a folder with all in it. 0: something could not be copied */
int w32_copy_folder(const char *from, const char *to)
{
    DIR *d = opendir(from);
    struct dirent *e;
    struct stat st;
    char a[1024], b[1024];
    int ok = 1;

    if (!d || !w32_folder_ready(to))
        ok = 0;
    while (ok && (e = readdir(d)) != NULL) {
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, ".."))
            continue;
        ok = snprintf(a, sizeof a, "%s/%s", from, e->d_name) < (int)sizeof a &&
             snprintf(b, sizeof b, "%s/%s", to, e->d_name) < (int)sizeof b && stat(a, &st) == 0;
        if (ok)
            ok = S_ISDIR(st.st_mode) ? w32_copy_folder(a, b) : copy_file(a, b);
    }
    if (d)
        closedir(d);
    return ok;
}

static char game_dir[1024] = ".";
static char user_dir[1024] = ".";

void w32_set_dirs(const char *g, const char *u)
{
    snprintf(game_dir, sizeof game_dir, "%s", g);
    snprintf(user_dir, sizeof user_dir, "%s", u);
}

HANDLE w32_new(int type)
{
    struct w32_object *o = (struct w32_object *)calloc(1, sizeof *o);
    o->type = type;
    return o;
}

/* --- paths --------------------------------------------------------------------------------- */

/* dir/name, finding name in any letter case; the plain join when there is no match */
static void join_case(char *out, size_t n, const char *dir, const char *name)
{
    DIR *d = opendir(dir);
    struct dirent *e;

    snprintf(out, n, "%s/%s", dir, name);
    if (!d)
        return;
    while ((e = readdir(d)) != NULL)
        if (strcasecmp(e->d_name, name) == 0) {
            snprintf(out, n, "%s/%s", dir, e->d_name);
            break;
        }
    closedir(d);
}

static void resolve(char *out, size_t n, const char *root, const char *rest)
{
    char part[256], cur[1024];
    const char *p = rest;

    snprintf(cur, sizeof cur, "%s", root);
    while (*p) {
        size_t k = 0;
        while (*p == '\\' || *p == '/')
            p++;
        while (*p && *p != '\\' && *p != '/' && k < sizeof part - 1)
            part[k++] = *p++;
        part[k] = 0;
        if (k) {
            char next[1024];
            join_case(next, sizeof next, cur, part);
            snprintf(cur, sizeof cur, "%s", next);
        }
    }
    snprintf(out, n, "%s", cur);
}

static int exists(const char *p)
{
    struct stat st;
    return stat(p, &st) == 0;
}

const char *w32_path(const char *win, int for_write)
{
    static char buf[4][1024];
    static int which;
    char *out = buf[which++ & 3];

    if ((win[0] == 'C' || win[0] == 'c') && win[1] == ':') {
        char user[1024];
        resolve(user, sizeof user, user_dir, win + 2);
        if (for_write || exists(user)) {
            snprintf(out, 1024, "%s", user);
            return out;
        }
        resolve(out, 1024, game_dir, win + 2);
    } else if ((win[0] == 'W' || win[0] == 'w') && win[1] == ':') {
        resolve(out, 1024, user_dir, win + 2);
    } else {
        resolve(out, 1024, ".", win);
    }
    return out;
}

static int wildmatch(const char *pat, const char *s)
{
    if (!*pat)
        return !*s;
    if (*pat == '*')
        return wildmatch(pat + 1, s) || (*s && wildmatch(pat, s + 1));
    if (!*s)
        return 0;
    if (*pat == '?' || toupper((unsigned char)*pat) == toupper((unsigned char)*s))
        return wildmatch(pat + 1, s + 1);
    return 0;
}

static int cmpstr(const void *a, const void *b)
{
    return strcmp(*(char *const *)a, *(char *const *)b);
}

/* the files matching a pattern like W:\\SAVES\\*.gam, upper case and sorted */
int w32_list_dir(const char *winpattern, char ***names)
{
    char dirwin[1024], dir[1024];
    const char *slash = strrchr(winpattern, '\\'), *pat;
    DIR *d;
    struct dirent *e;
    int n = 0, cap = 16, k;

    *names = (char **)malloc(cap * sizeof(char *));
    if (!slash)
        return 0;
    snprintf(dirwin, sizeof dirwin, "%.*s", (int)(slash - winpattern), winpattern);
    pat = slash + 1;
    snprintf(dir, sizeof dir, "%s", w32_path(dirwin, 0));
    d = opendir(dir);
    if (!d)
        return 0;
    while ((e = readdir(d)) != NULL) {
        if (e->d_name[0] == '.' || !wildmatch(pat, e->d_name))
            continue;
        if (n == cap)
            *names = (char **)realloc(*names, (cap *= 2) * sizeof(char *));
        (*names)[n] = strdup(e->d_name);
        for (k = 0; (*names)[n][k]; k++)
            (*names)[n][k] = (char)toupper((unsigned char)(*names)[n][k]);
        n++;
    }
    closedir(d);
    qsort(*names, n, sizeof(char *), cmpstr);
    return n;
}

/* --- files --------------------------------------------------------------------------------- */

#define MAX_FILES 64
static FILE *files[MAX_FILES];

static HFILE add_file(FILE *f)
{
    int i;

    if (!f)
        return HFILE_ERROR;
    for (i = 0; i < MAX_FILES; i++)
        if (!files[i]) {
            files[i] = f;
            return i + 3;
        }
    fclose(f);
    return HFILE_ERROR;
}

static FILE *get_file(HFILE h)
{
    if (h < 3 || h >= MAX_FILES + 3)
        return NULL;
    return files[h - 3];
}

/* a file of the game that is opened for writing: the user's folder gets a copy first */
static void copy_up(const char *name)
{
    char from[1024];
    size_t n;
    void *d;

    snprintf(from, sizeof from, "%s", w32_path(name, 0));
    if (strcmp(from, w32_path(name, 1)) == 0 || (d = SDL_LoadFile(from, &n)) == NULL)
        return;
    {
        FILE *f = fopen(w32_path(name, 1), "wb");
        if (f) {
            fwrite(d, 1, n, f);
            fclose(f);
        }
    }
    SDL_free(d);
}

HFILE w32__lopen(LPCSTR name, int mode)
{
    const char *m = (mode & 3) == OF_READ ? "rb" : "r+b";

    if ((mode & 3) != OF_READ)
        copy_up(name);
    return add_file(fopen(w32_path(name, (mode & 3) != OF_READ), m));
}

HFILE w32__lcreat(LPCSTR name, int attr)
{
    const char *p = w32_path(name, 1);
    char dir[1024], *s;

    (void)attr;
    snprintf(dir, sizeof dir, "%s", p);
    s = strrchr(dir, '/');
    if (s) {
        *s = 0;
        /* the folders a file under C: needs in the user's folder */
        for (s = dir + 1; *s; s++)
            if (*s == '/') {
                *s = 0;
                make_dir(dir);
                *s = '/';
            }
        make_dir(dir);
    }
    return add_file(fopen(p, "w+b"));
}

int w32__lclose(HFILE h)
{
    FILE *f = get_file(h);

    if (!f)
        return HFILE_ERROR;
    fclose(f);
    files[h - 3] = NULL;
    return 0;
}

UINT w32__lread(HFILE h, void *buf, UINT n)
{
    FILE *f = get_file(h);
    return f ? (UINT)fread(buf, 1, n, f) : (UINT)HFILE_ERROR;
}

UINT w32__lwrite(HFILE h, const void *buf, UINT n)
{
    FILE *f = get_file(h);
    return f ? (UINT)fwrite(buf, 1, n, f) : (UINT)HFILE_ERROR;
}

LONG w32__llseek(HFILE h, LONG off, int origin)
{
    FILE *f = get_file(h);

    if (!f || fseek(f, off, origin) != 0)
        return HFILE_ERROR;
    return (LONG)ftell(f);
}

HFILE w32_OpenFile(LPCSTR name, OFSTRUCT *of, UINT mode)
{
    const char *p = w32_path(name, (mode & 3) != OF_READ);

    if (of)
        snprintf(of->szPathName, sizeof of->szPathName, "%s", name);
    if (mode & OF_EXIST)
        return exists(p) ? 1 : HFILE_ERROR;
    if (mode & OF_CREATE)
        return w32__lcreat(name, 0);
    return w32__lopen(name, (int)mode);
}

/* --- time and numbers ---------------------------------------------------------------------- */

DWORD w32_timeGetTime(void)
{
    return SDL_GetTicks();
}

int w32_MulDiv(int a, int b, int c)
{
    long long v;

    if (!c)
        return -1;
    v = (long long)a * b;
    /* rounded, as Windows does */
    v = (v >= 0) == (c > 0) ? (v + (c > 0 ? c : -c) / 2) / c : (v - (c > 0 ? c : -c) / 2) / c;
    return (int)v;
}

