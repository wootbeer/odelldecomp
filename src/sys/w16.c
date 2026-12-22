/* w16.c: the Windows 3.1 the game sees (win16.h), on the port's window system (w32_*.c).
 *
 * The two differ in the sizes of things: handles are 16-bit numbers here and pointers there, coordinates 16 and 32
 * bits, and messages carry their arguments in other places. Memory, resources, timers and the pictures' DCs are done
 * here too.
 */
#define W16_IMPL
/* the types of win16.h that win32.h has too */
#define HANDLE HANDLE16
#define HWND HWND16
#define HDC HDC16
#define HGLOBAL HGLOBAL16
#define HPALETTE HPALETTE16
#define HMENU HMENU16
#define HINSTANCE HINSTANCE16
#define HICON HICON16
#define HCURSOR HCURSOR16
#define HRSRC HRSRC16
#define HGDIOBJ HGDIOBJ16
#define HBRUSH HBRUSH16
#define HFONT HFONT16
#define HPEN HPEN16
#define UINT UINT16
#define WPARAM WPARAM16
#define WORD WORD16
#define BOOL BOOL16
#define HFILE HFILE16
#define BYTE BYTE16
#define DWORD DWORD16
#define COLORREF COLORREF16
#define LONG LONG16
#define LPARAM LPARAM16
#define LRESULT LRESULT16
#define LPSTR LPSTR16
#define LPCSTR LPCSTR16
#define FARPROC FARPROC16
#define WNDPROC WNDPROC16
#define POINT POINT16
#define RECT RECT16
#define MSG MSG16
#define PAINTSTRUCT PAINTSTRUCT16
#define WNDCLASS WNDCLASS16
#define LOGFONT LOGFONT16
#define TEXTMETRIC TEXTMETRIC16
#define BITMAPINFOHEADER BITMAPINFOHEADER16
#define DRAWITEMSTRUCT DRAWITEMSTRUCT16
#define MEASUREITEMSTRUCT MEASUREITEMSTRUCT16
#define OPENFILENAME OPENFILENAME16
#define OFSTRUCT OFSTRUCT16
#define MCI_OPEN_PARMS MCI_OPEN_PARMS16
#define MCI_PLAY_PARMS MCI_PLAY_PARMS16
#define MCI_STATUS_PARMS MCI_STATUS_PARMS16
#include "win16.h"
#undef HANDLE
#undef HWND
#undef HDC
#undef HGLOBAL
#undef HPALETTE
#undef HMENU
#undef HINSTANCE
#undef HICON
#undef HCURSOR
#undef HRSRC
#undef HGDIOBJ
#undef HBRUSH
#undef HFONT
#undef HPEN
#undef UINT
#undef WPARAM
#undef WORD
#undef BOOL
#undef HFILE
#undef BYTE
#undef DWORD
#undef COLORREF
#undef LONG
#undef LPARAM
#undef LRESULT
#undef LPSTR
#undef LPCSTR
#undef FARPROC
#undef WNDPROC
#undef POINT
#undef RECT
#undef MSG
#undef PAINTSTRUCT
#undef WNDCLASS
#undef LOGFONT
#undef TEXTMETRIC
#undef BITMAPINFOHEADER
#undef DRAWITEMSTRUCT
#undef MEASUREITEMSTRUCT
#undef OPENFILENAME
#undef OFSTRUCT
#undef MCI_OPEN_PARMS
#undef MCI_PLAY_PARMS
#undef MCI_STATUS_PARMS

#include <SDL.h>
#include <stdarg.h>
#include <time.h>

#include "w32_internal.h"
#include "ne.h"
#include "sound.h"

/* --- handles ------------------------------------------------------------------------------- */

enum { FREE, OBJECT, GLOBAL, RESOURCE, MODULE };    /* what a handle is of */
enum { FIRST = 0x40, MAXH = 8000 };                 /* handles up to 32 mean errors, and some of the game's are signed */

typedef struct {
    int kind;
    void *p;                /* OBJECT: the object, GLOBAL: the memory, RESOURCE: the copy, or NULL */
    const uint8_t *data;    /* RESOURCE: in the file */
    uint32_t size;
    int locks;              /* RESOURCE: how often it is loaded */
    int module;
} Handle;

static Handle handles[MAXH];
static int nhandles;

static u16 new_handle(int kind, void *p)
{
    int i;

    for (i = 0; i < nhandles && handles[i].kind; i++)
        ;
    if (i == MAXH)
        w16_FatalAppExit(0, "Out of handles");
    if (i == nhandles)
        nhandles++;
    memset(&handles[i], 0, sizeof handles[i]);
    handles[i].kind = kind;
    handles[i].p = p;
    return (u16)(i + FIRST);
}

static Handle *handle(u16 h, int kind)
{
    int i = h - FIRST;
    return i >= 0 && i < nhandles && handles[i].kind == kind ? &handles[i] : NULL;
}

static void *obj(u16 h)
{
    Handle *e = handle(h, OBJECT);
    return e ? e->p : NULL;
}

static int find(const void *p)
{
    int i;

    for (i = 0; i < nhandles; i++)
        if (handles[i].kind && handles[i].p == p)
            return i;
    return -1;
}

static u16 num(const void *p)
{
    int i;

    if (!p)
        return 0;
    i = find(p);
    return i >= 0 ? (u16)(i + FIRST) : new_handle(OBJECT, (void *)p);
}

void w16_forget(void *p)
{
    int i = p ? find(p) : -1;

    if (i >= 0)
        handles[i].kind = FREE;
}

/* --- memory and resources ------------------------------------------------------------------ */

HGLOBAL16 w16_GlobalAlloc(UINT16 flags, DWORD16 n)
{
    (void)flags;
    return new_handle(GLOBAL, calloc(1, (size_t)n + 64));   /* the mirrored blitter may write a pixel past the end */
}

void *w16_GlobalLock(HGLOBAL16 h)
{
    Handle *e = handle(h, GLOBAL);
    return e ? e->p : w16_LockResource(h);
}

BOOL16 w16_GlobalUnlock(HGLOBAL16 h) { (void)h; return 0; }

HGLOBAL16 w16_GlobalHandle(const void *p)
{
    int i = p ? find(p) : -1;
    return i >= 0 ? (u16)(i + FIRST) : 0;
}

HGLOBAL16 w16_GlobalFree(HGLOBAL16 h)
{
    Handle *e = handle(h, GLOBAL);

    if (e) {
        free(e->p);
        e->kind = FREE;
    }
    return 0;
}

HINSTANCE16 w16_LoadLibrary(LPCSTR16 name)
{
    int m = ne_module(name), i;

    if (m < 0)
        return 2;
    for (i = 0; i < nhandles; i++)
        if (handles[i].kind == MODULE && handles[i].module == m)
            return (u16)(i + FIRST);
    i = new_handle(MODULE, NULL) - FIRST;
    handles[i].module = m;
    return (u16)(i + FIRST);
}

void w16_FreeLibrary(HINSTANCE16 h) { (void)h; }

static int module(HINSTANCE16 h)
{
    Handle *e = handle(h, MODULE);
    return e ? e->module : -1;
}

HRSRC16 w16_FindResource(HINSTANCE16 inst, LPCSTR16 name, LPCSTR16 type)
{
    uint32_t size;
    const uint8_t *d = ne_resource(module(inst), type, name, &size);
    int i;

    if (!d)
        return 0;
    for (i = 0; i < nhandles; i++)
        if (handles[i].kind == RESOURCE && handles[i].data == d)
            return (u16)(i + FIRST);
    i = new_handle(RESOURCE, NULL) - FIRST;
    handles[i].data = d;
    handles[i].size = size;
    return (u16)(i + FIRST);
}

/* The game gets a copy, aligned, and with room after it. FreeResource keeps the copy, as Windows did until it needed
 * the memory: the game still reads some of them. */
HGLOBAL16 w16_LoadResource(HINSTANCE16 inst, HRSRC16 r)
{
    Handle *e = handle(r, RESOURCE);

    (void)inst;
    if (!e)
        return 0;
    if (!e->p) {
        e->p = calloc(1, (size_t)e->size + 64);
        memcpy(e->p, e->data, e->size);
    }
    e->locks++;
    return r;
}

void *w16_LockResource(HGLOBAL16 h)
{
    Handle *e = handle(h, RESOURCE);
    return e ? e->p : NULL;
}

BOOL16 w16_FreeResource(HGLOBAL16 h)
{
    Handle *e = handle(h, RESOURCE);

    if (e && e->locks)
        e->locks--;
    return 0;
}

i16 w16_LoadString(HINSTANCE16 inst, UINT16 id, LPSTR16 buf, i16 n) { return (i16)ne_string(module(inst), id, buf, n); }

/* --- structures ---------------------------------------------------------------------------- */

static RECT *wide(RECT *to, const RECT16 *r)
{
    if (!r)
        return NULL;
    to->left = r->left;
    to->top = r->top;
    to->right = r->right;
    to->bottom = r->bottom;
    return to;
}

static void narrow(RECT16 *to, const RECT *r)
{
    to->left = (i16)r->left;
    to->top = (i16)r->top;
    to->right = (i16)r->right;
    to->bottom = (i16)r->bottom;
}

/* --- messages ------------------------------------------------------------------------------ */

typedef LRESULT16 (*Proc16)(HWND16, UINT16, WPARAM16, LPARAM16);
typedef BOOL16 (*DlgProc16)(HWND16, UINT16, WPARAM16, LPARAM16);

static HWND app_window;     /* the game's */
static Proc16 app_proc;

/* sends the game one of the port's messages */
static LRESULT to_game(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    u16 h16 = num(h), w = (u16)wp, dc = 0;
    UINT16 m = (UINT16)msg;
    LPARAM16 l = (LPARAM16)lp;
    LRESULT r;
    DRAWITEMSTRUCT16 dis;
    MEASUREITEMSTRUCT16 mis;

    switch (msg) {
    case WM_COMMAND:
        w = LOWORD(wp);
        l = MAKELONG(num((HWND)lp), HIWORD(wp));
        break;
    case WM_HSCROLL:
    case WM_VSCROLL:
        w = LOWORD(wp);
        l = MAKELONG(HIWORD(wp), num((HWND)lp));
        break;
    case WM_CTLCOLORMSGBOX:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    case WM_CTLCOLORBTN:
    case WM_CTLCOLORDLG:
    case WM_CTLCOLORSCROLLBAR:
    case WM_CTLCOLORSTATIC:
        m = 0x19;               /* WM_CTLCOLOR; group boxes and check boxes count as buttons */
        dc = w = num((HDC)wp);
        l = MAKELONG(num((HWND)lp), msg == WM_CTLCOLORSTATIC && !strcasecmp(((HWND)lp)->u.win.cls, "button")
                                        ? WM_CTLCOLORBTN - WM_CTLCOLORMSGBOX : msg - WM_CTLCOLORMSGBOX);
        break;
    case WM_ERASEBKGND:
        dc = w = num((HDC)wp);
        break;
    case WM_INITDIALOG:
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
        w = num((HWND)wp);
        break;
    case WM_DRAWITEM: {
        const DRAWITEMSTRUCT *d = (const DRAWITEMSTRUCT *)lp;
        dis.CtlType = (u16)d->CtlType;
        dis.CtlID = (u16)d->CtlID;
        dis.itemID = (u16)d->itemID;
        dis.itemAction = (u16)d->itemAction;
        dis.itemState = (u16)d->itemState;
        dis.hwndItem = num(d->hwndItem);
        dc = dis.hDC = num(d->hDC);
        narrow(&dis.rcItem, &d->rcItem);
        dis.itemData = (LPARAM16)d->itemData;
        l = (LPARAM16)&dis;
        break;
    }
    case WM_MEASUREITEM: {
        const MEASUREITEMSTRUCT *d = (const MEASUREITEMSTRUCT *)lp;
        mis.CtlType = (u16)d->CtlType;
        mis.CtlID = (u16)d->CtlID;
        mis.itemID = (u16)d->itemID;
        mis.itemWidth = (u16)d->itemWidth;
        mis.itemHeight = (u16)d->itemHeight;
        mis.itemData = (LPARAM16)d->itemData;
        l = (LPARAM16)&mis;
        break;
    }
    case WM_CREATE:
        l = 0;
        break;
    }
    r = h->u.win.proc16 ? ((DlgProc16)h->u.win.proc16)(h16, m, w, l) : app_proc(h16, m, w, l);
    if (msg == WM_MEASUREITEM)
        ((MEASUREITEMSTRUCT *)lp)->itemHeight = mis.itemHeight;
    if (m == 0x19)
        r = (LRESULT)obj((u16)r);
    (void)dc;                   /* its handle goes when the DC does */
    return r;
}

/* the port's numbers and arguments for a message of the game's: the controls' messages started at WM_USER */
static void from_game(HWND h, UINT *msg, WPARAM *wp, LPARAM *lp)
{
    UINT m = *msg;

    if (m >= 0x400 && m < 0x440 && w32_IsWindow(h)) {
        const char *c = h->u.win.cls;
        *msg = !strcasecmp(c, "listbox") ? 0x17f + (m - 0x400) : !strcasecmp(c, "combobox") ? 0x140 + (m - 0x400)
             : !strcasecmp(c, "button") ? 0xf0 + (m - 0x400) : !strcasecmp(c, "edit") ? 0xb0 + (m - 0x400) : m;
        *wp = (WPARAM)(i16)*wp;
        return;
    }
    switch (m) {
    case WM_COMMAND:
        *wp = (WPARAM)(DWORD)MAKELONG(*wp, HIWORD(*lp));
        *lp = (LPARAM)obj(LOWORD(*lp));
        break;
    case WM_SETFONT:
    case WM_ERASEBKGND:
        *wp = (WPARAM)obj((u16)*wp);
        break;
    }
}

LPARAM16 w16_SendMessage(HWND16 h16, UINT16 msg, WPARAM16 wp, LPARAM16 lp)
{
    HWND h = (HWND)obj(h16);
    UINT m = msg;
    WPARAM w = wp;
    LPARAM l = (LPARAM)lp;
    LRESULT r;

    if (msg == WM_SETTEXT) {
        w32_SetWindowText(h, (const char *)l);
        return 1;
    }
    from_game(h, &m, &w, &l);
    r = w32_SendMessage(h, m, w, l);
    return m == WM_GETFONT ? num((void *)r) : (LPARAM16)r;
}

LPARAM16 w16_SendDlgItemMessage(HWND16 dlg, i16 id, UINT16 msg, WPARAM16 wp, LPARAM16 lp)
{
    return w16_SendMessage(w16_GetDlgItem(dlg, id), msg, wp, lp);
}

BOOL16 w16_PostMessage(HWND16 h16, UINT16 msg, WPARAM16 wp, LPARAM16 lp)
{
    HWND h = (HWND)obj(h16);
    UINT m = msg;
    WPARAM w = wp;
    LPARAM l = (LPARAM)lp;

    from_game(h, &m, &w, &l);
    return (BOOL16)w32_PostMessage(h, m, w, l);
}

LRESULT16 w16_DefWindowProc(HWND16 h16, UINT16 msg, WPARAM16 wp, LPARAM16 lp)
{
    HWND h = (HWND)obj(h16);
    UINT m = msg;
    WPARAM w = wp;
    LPARAM l = (LPARAM)lp;

    from_game(h, &m, &w, &l);
    return (LRESULT16)w32_DefWindowProc(h, m, w, l);
}

static MSG current;             /* the last message the game took, which it dispatches next */

BOOL16 w16_PeekMessage(MSG16 *m, HWND16 h, UINT16 lo, UINT16 hi, UINT16 flags)
{
    (void)h, (void)lo, (void)hi;
    if (!w32_PeekMessage(&current, NULL, 0, 0, flags)) {
        if (w16_speed <= 4)
            SDL_Delay(1);
        return 0;
    }
    memset(m, 0, sizeof *m);
    m->hwnd = num(current.hwnd);
    m->message = (u16)current.message;
    m->wParam = (u16)current.wParam;
    m->time = current.time;
    return 1;
}

/* the keys that SDL doesn't report as text */
BOOL16 w16_TranslateMessage(const MSG16 *m)
{
    (void)m;
    if (current.message == WM_KEYDOWN && (current.wParam == VK_ESCAPE || current.wParam == VK_RETURN))
        w32_PostMessage(current.hwnd, WM_CHAR, current.wParam, 1);
    return 0;
}

LRESULT16 w16_DispatchMessage(const MSG16 *m)
{
    (void)m;
    return (LRESULT16)w32_DispatchMessage(&current);
}

void w16_PostQuitMessage(i16 code) { w32_PostQuitMessage(code); }

/* --- the game's clock ---------------------------------------------------------------------- */

int w16_speed = 1;              /* times the real one */

static Uint32 clock_ms(void)
{
    static Uint32 last, game;
    Uint32 now = SDL_GetTicks();

    game += (now - last) * (Uint32)w16_speed;
    last = now;
    return game;
}

/* --- timers -------------------------------------------------------------------------------- */

static struct {
    HWND h;
    unsigned id;
    Uint32 every, next;
} timers[8];

UINT16 w16_SetTimer(HWND16 h, UINT16 id, UINT16 ms, FARPROC16 proc)
{
    int i, at = -1;

    (void)proc;
    for (i = 0; i < 8; i++)
        if (timers[i].h ? timers[i].h == obj(h) && timers[i].id == id : at < 0)
            at = i;
    if (at < 0)
        return 0;
    timers[at].h = (HWND)obj(h);
    timers[at].id = id;
    timers[at].every = ms < 55 ? 55 : ms;           /* the PC's timer ticked 18.2 times a second */
    timers[at].next = clock_ms() + timers[at].every;
    return id;
}

BOOL16 w16_KillTimer(HWND16 h, UINT16 id)
{
    int i;

    for (i = 0; i < 8; i++)
        if (timers[i].h && timers[i].h == obj(h) && timers[i].id == id) {
            timers[i].h = NULL;
            return 1;
        }
    return 0;
}

void w16_timers(void)
{
    Uint32 now = clock_ms();
    int i;

    for (i = 0; i < 8; i++) {
        if (!timers[i].h || (Sint32)(now - timers[i].next) < 0)
            continue;
        timers[i].next = now + timers[i].every;
        if (w32_IsWindow(timers[i].h))
            w32_PostMessage(timers[i].h, WM_TIMER, timers[i].id, 0);
        else
            timers[i].h = NULL;
    }
}

DWORD16 w16_GetTickCount(void) { return clock_ms(); }

/* --- windows ------------------------------------------------------------------------------- */

BOOL16 w16_RegisterClass(const WNDCLASS16 *c)
{
    WNDCLASS w;

    memset(&w, 0, sizeof w);
    app_proc = (Proc16)c->lpfnWndProc;
    w.style = c->style;
    w.lpfnWndProc = to_game;
    w.hbrBackground = (HBRUSH)obj(c->hbrBackground);
    w.lpszMenuName = c->lpszMenuName;
    w.lpszClassName = c->lpszClassName;
    w32_RegisterClass(&w);
    return 1;
}

HWND16 w16_CreateWindow(LPCSTR16 cls, LPCSTR16 title, DWORD16 style, i16 x, i16 y, i16 w, i16 h, HWND16 parent, HMENU16 menu,
                        HINSTANCE16 inst, void *param)
{
    HWND win = w32_CreateWindowEx(0, cls, title, style, x, y, w, h, (HWND)obj(parent),
                                  style & WS_CHILD ? (HMENU)(uintptr_t)menu : (HMENU)obj(menu), NULL, param);

    (void)inst;
    if (!parent)
        app_window = win;
    return num(win);
}

BOOL16 w16_DestroyWindow(HWND16 h) { return (BOOL16)w32_DestroyWindow((HWND)obj(h)); }
BOOL16 w16_IsWindow(HWND16 h) { return obj(h) && w32_IsWindow((HWND)obj(h)); }
HWND16 w16_GetDlgItem(HWND16 dlg, i16 id) { return num(w32_GetDlgItem((HWND)obj(dlg), id)); }
void w16_SetWindowText(HWND16 h, LPCSTR16 s) { w32_SetWindowText((HWND)obj(h), s); }
BOOL16 w16_EnableWindow(HWND16 h, BOOL16 on) { return (BOOL16)w32_EnableWindow((HWND)obj(h), on); }
HWND16 w16_SetFocus(HWND16 h) { return num(w32_SetFocus((HWND)obj(h))); }
HWND16 w16_GetActiveWindow(void) { return num(w32_GetActiveWindow()); }
BOOL16 w16_ShowWindow(HWND16 h, i16 how) { return (BOOL16)w32_ShowWindow((HWND)obj(h), how); }
void w16_UpdateWindow(HWND16 h) { w32_UpdateWindow((HWND)obj(h)); }
BOOL16 w16_MoveWindow(HWND16 h, i16 x, i16 y, i16 cx, i16 cy, BOOL16 paint) { return (BOOL16)w32_MoveWindow((HWND)obj(h), x, y, cx, cy, paint); }
HMENU16 w16_GetMenu(HWND16 h) { return num(w32_GetMenu((HWND)obj(h))); }
BOOL16 w16_EnableMenuItem(HMENU16 m, UINT16 id, UINT16 how) { return (BOOL16)w32_EnableMenuItem((HMENU)obj(m), id, how); }
BOOL16 w16_CheckMenuItem(HMENU16 m, UINT16 id, UINT16 how) { return (BOOL16)w32_CheckMenuItem((HMENU)obj(m), id, how); }
i16 w16_GetScrollPos(HWND16 h, i16 bar) { return (i16)w32_GetScrollPos((HWND)obj(h), bar); }
i16 w16_SetScrollPos(HWND16 h, i16 bar, i16 pos, BOOL16 paint) { return (i16)w32_SetScrollPos((HWND)obj(h), bar, pos, paint); }
void w16_SetScrollRange(HWND16 h, i16 bar, i16 lo, i16 hi, BOOL16 paint) { w32_SetScrollRange((HWND)obj(h), bar, lo, hi, paint); }

/* the main window has no frame of its own here: only its menu is above the picture */
i16 w16_GetSystemMetrics(i16 what)
{
    return what == SM_CYCAPTION || what == SM_CYBORDER || what == SM_CXBORDER ? 0 : (i16)w32_GetSystemMetrics(what);
}

void w16_InvalidateRect(HWND16 h, const RECT16 *r, BOOL16 erase)
{
    RECT w;
    w32_InvalidateRect((HWND)obj(h), wide(&w, r), erase);
}

void w16_GetWindowRect(HWND16 h, RECT16 *r)
{
    RECT w = {0, 0, 0, 0};
    w32_GetWindowRect((HWND)obj(h), &w);
    narrow(r, &w);
}

void w16_GetClientRect(HWND16 h, RECT16 *r)
{
    RECT w = {0, 0, 0, 0};
    w32_GetClientRect((HWND)obj(h), &w);
    narrow(r, &w);
}

void w16_GetCursorPos(POINT16 *p)
{
    POINT w;
    w32_GetCursorPos(&w);
    p->x = (i16)w.x;
    p->y = (i16)w.y;
}

void w16_FatalAppExit(UINT16 action, LPCSTR16 text)
{
    (void)action;
    fprintf(stderr, "odell: %s\n", text);
    if (app_window)
        w32_MessageBox(app_window, text, "Odell Down Under", 0);
    exit(1);
}

/* --- dialogs ------------------------------------------------------------------------------- */

static void *next_proc;         /* the procedure of the dialog that is being made */

static INT_PTR dialog_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    if (!h->u.win.proc16) {
        h->u.win.proc16 = next_proc;
        next_proc = NULL;
    }
    return h->u.win.proc16 ? to_game(h, msg, wp, lp) : 0;
}

i16 w16_DialogBoxParam(HINSTANCE16 inst, LPCSTR16 name, HWND16 owner, FARPROC16 proc, LPARAM16 lp)
{
    (void)inst;
    next_proc = proc;
    return (i16)w32_DialogBoxParam(NULL, name, (HWND)obj(owner), dialog_proc, (LPARAM)lp);
}

void w16_EndDialog(HWND16 h, i16 result) { w32_EndDialog((HWND)obj(h), result); }
DWORD16 w16_GetDialogBaseUnits(void) { return (DWORD16)MAKELONG(8, 16); }     /* the System font's */
i16 w16_MessageBox(HWND16 h, LPCSTR16 text, LPCSTR16 title, UINT16 how) { return (i16)w32_MessageBox((HWND)obj(h), text, title, how & 15); }

void w16_CheckRadioButton(HWND16 dlg, i16 first, i16 last, i16 which)
{
    i16 i;

    for (i = first; i <= last; i++)
        w32_CheckDlgButton((HWND)obj(dlg), i, i == which);
}

static BOOL16 file_name(OPENFILENAME16 *o, int save)
{
    OPENFILENAME w;
    int ok;

    memset(&w, 0, sizeof w);
    w.lStructSize = sizeof w;
    w.hwndOwner = (HWND)obj(o->hwndOwner);
    w.lpstrFilter = "Saved games (*.gam)\0*.gam\0";
    w.lpstrFile = o->lpstrFile;
    w.nMaxFile = o->nMaxFile;
    w.lpstrDefExt = o->lpstrDefExt;
    ok = save ? w32_GetSaveFileName(&w) : w32_GetOpenFileName(&w);
    if (ok && o->lpstrFileTitle) {
        const char *base = strrchr(o->lpstrFile, '\\');
        snprintf(o->lpstrFileTitle, o->nMaxFileTitle, "%s", base ? base + 1 : o->lpstrFile);
    }
    return (BOOL16)ok;
}

BOOL16 w16_GetOpenFileName(OPENFILENAME16 *o) { return file_name(o, 0); }
BOOL16 w16_GetSaveFileName(OPENFILENAME16 *o) { return file_name(o, 1); }

/* --- drawing ------------------------------------------------------------------------------- */

HDC16 w16_GetDC(HWND16 h) { return num(w32_GetDC((HWND)obj(h))); }
i16 w16_ReleaseDC(HWND16 h, HDC16 dc) { return obj(dc) ? (i16)w32_ReleaseDC((HWND)obj(h), (HDC)obj(dc)) : 0; }

HDC16 w16_BeginPaint(HWND16 h, PAINTSTRUCT16 *ps)
{
    PAINTSTRUCT w;

    w32_BeginPaint((HWND)obj(h), &w);
    memset(ps, 0, sizeof *ps);
    ps->hdc = num(w.hdc);
    narrow(&ps->rcPaint, &w.rcPaint);
    return ps->hdc;
}

void w16_EndPaint(HWND16 h, const PAINTSTRUCT16 *ps) { w16_ReleaseDC(h, ps->hdc); }

/* only CreateDC("DIB", ..., the header of a picture in memory), MECC's DIB.DRV */
HDC16 w16_CreateDC(LPCSTR16 driver, LPCSTR16 device, LPCSTR16 port, const void *info)
{
    const BITMAPINFOHEADER16 *b = (const BITMAPINFOHEADER16 *)info;
    HDC dc = w32_new_dc(NULL);
    HBITMAP bmp = (HBITMAP)w32_new(OBJ_BITMAP);

    (void)driver, (void)device, (void)port;
    bmp->u.bmp.width = b->biWidth;
    bmp->u.bmp.height = b->biHeight;
    bmp->u.bmp.bpp = 8;
    bmp->u.bmp.bits = (BYTE *)b + b->biSize + 256 * 4;
    dc->u.dc.bitmap = bmp;
    return num(dc);
}

BOOL16 w16_DeleteDC(HDC16 h)
{
    HDC dc = (HDC)obj(h);

    if (dc) {
        free(dc->u.dc.bitmap);
        w32_DeleteDC(dc);
    }
    return 1;
}

HGDIOBJ16 w16_SelectObject(HDC16 dc, HGDIOBJ16 o) { return num(w32_SelectObject((HDC)obj(dc), (HGDIOBJ)obj(o))); }
HGDIOBJ16 w16_GetStockObject(i16 what) { return num(w32_GetStockObject(what)); }

BOOL16 w16_DeleteObject(HGDIOBJ16 h)
{
    HGDIOBJ o = (HGDIOBJ)obj(h);

    if (!o || w32_is_stock(o))
        return 0;
    if (!w32_DeleteObject(o))
        return 0;
    w16_forget(o);
    return 1;
}

HBRUSH16 w16_CreateSolidBrush(COLORREF16 c) { return num(w32_CreateSolidBrush(c)); }
HPEN16 w16_CreatePen(i16 style, i16 width, COLORREF16 c) { return num(w32_CreatePen(style, width, c)); }
COLORREF16 w16_SetTextColor(HDC16 dc, COLORREF16 c) { return w32_SetTextColor((HDC)obj(dc), c); }
COLORREF16 w16_GetTextColor(HDC16 dc) { return ((HDC)obj(dc))->u.dc.text; }
COLORREF16 w16_SetBkColor(HDC16 dc, COLORREF16 c) { return w32_SetBkColor((HDC)obj(dc), c); }
COLORREF16 w16_GetBkColor(HDC16 dc) { return ((HDC)obj(dc))->u.dc.bk; }
i16 w16_SetBkMode(HDC16 dc, i16 mode) { return (i16)w32_SetBkMode((HDC)obj(dc), mode); }
i16 w16_GetBkMode(HDC16 dc) { return (i16)((HDC)obj(dc))->u.dc.bkmode; }
DWORD16 w16_GetSysColor(i16 what) { return w32_GetSysColor(what); }

i16 w16_FillRect(HDC16 dc, const RECT16 *r, HBRUSH16 b)
{
    RECT w;
    return (i16)w32_FillRect((HDC)obj(dc), wide(&w, r), (HBRUSH)obj(b));
}

DWORD16 w16_MoveTo(HDC16 dc, i16 x, i16 y)
{
    w32_MoveToEx((HDC)obj(dc), x, y, NULL);
    return 0;
}

BOOL16 w16_LineTo(HDC16 dc, i16 x, i16 y) { return (BOOL16)w32_LineTo((HDC)obj(dc), x, y); }

/* a rectangle filled with the brush and outlined with the pen, its corners cut by w x h ellipses */
BOOL16 w16_RoundRect(HDC16 h, i16 l, i16 t, i16 r, i16 b, i16 w, i16 ht)
{
    HDC dc = (HDC)obj(h);
    HPEN pen = dc->u.dc.pen;
    int rx = w / 2, ry = ht / 2, y, width = b - t, inset, last = -1;

    for (y = 0; y < width; y++) {
        int k = y < ry ? ry - y : y >= width - ry ? y - (width - ry) + 1 : 0, edge;
        RECT row;

        for (inset = 0; k && inset < rx; inset++) {     /* how far the corner cuts into this row */
            long long dx = 2 * (rx - inset) - 1, dy = 2 * k - 1;
            if (dx * dx * ry * ry + dy * dy * rx * rx <= 4LL * rx * rx * ry * ry)
                break;
        }
        row.left = l + inset;
        row.right = r - inset;
        row.top = t + y;
        row.bottom = t + y + 1;
        w32_FillRect(dc, &row, dc->u.dc.brush);
        if (pen && pen->u.pen.style == PS_NULL)
            continue;
        edge = last < 0 || y == width - 1 ? (r - l) / 2 - inset : abs(last - inset);
        if (last < 0 || y == width - 1)
            edge = r - l;
        if (edge < 1)
            edge = 1;
        row.right = row.left + edge > r - inset ? r - inset : row.left + edge;
        w32_fill(dc, &row, pen ? pen->u.pen.colour : 0);
        row.right = r - inset;
        row.left = row.right - edge < l + inset ? l + inset : row.right - edge;
        w32_fill(dc, &row, pen ? pen->u.pen.colour : 0);
        last = inset;
    }
    return 1;
}

BOOL16 w16_Rectangle(HDC16 dc, i16 l, i16 t, i16 r, i16 b) { return w16_RoundRect(dc, l, t, r, b, 0, 0); }

HFONT16 w16_CreateFontIndirect(const LOGFONT16 *f)
{
    return num(w32_CreateFont(f->lfHeight, 0, 0, 0, f->lfWeight, f->lfItalic, 0, 0, 0, 0, 0, 0, 0, f->lfFaceName));
}

i16 w16_GetObject(HGDIOBJ16 h, i16 n, void *out)
{
    HGDIOBJ o = (HGDIOBJ)obj(h);
    LOGFONT16 f;

    if (!o || o->type != OBJ_FONT || n < (i16)sizeof f)
        return 0;
    memset(&f, 0, sizeof f);
    f.lfHeight = (i16)o->u.font.height;
    f.lfWeight = (i16)o->u.font.weight;
    f.lfItalic = (BYTE16)o->u.font.italic;
    memcpy(out, &f, sizeof f);
    return sizeof f;
}

DWORD16 w16_GetTextExtent(HDC16 dc, LPCSTR16 s, i16 n)
{
    SIZE sz;
    w32_GetTextExtentPoint32((HDC)obj(dc), s, n, &sz);
    return (DWORD16)MAKELONG(sz.cx, sz.cy);
}

BOOL16 w16_GetTextMetrics(HDC16 dc, TEXTMETRIC16 *m)
{
    memset(m, 0, sizeof *m);
    m->tmHeight = (i16)w32_line_height((HDC)obj(dc));
    m->tmAscent = m->tmHeight * 4 / 5;
    m->tmDescent = m->tmHeight - m->tmAscent;
    m->tmAveCharWidth = (i16)w32_text_width((HDC)obj(dc), "x", 1);
    return 1;
}

BOOL16 w16_TextOut(HDC16 dc, i16 x, i16 y, LPCSTR16 s, i16 n) { return (BOOL16)w32_TextOut((HDC)obj(dc), x, y, s, n); }

i16 w16_DrawText(HDC16 dc, LPCSTR16 s, i16 n, RECT16 *r, UINT16 how)
{
    RECT w;
    int h = w32_DrawText((HDC)obj(dc), s, n, wide(&w, r), how);

    if (how & DT_CALCRECT)
        narrow(r, &w);
    return (i16)h;
}

i16 w16_StretchDIBits(HDC16 dc, i16 x, i16 y, i16 w, i16 h, i16 xs, i16 ys, i16 ws, i16 hs, const void *bits,
                      const BITMAPINFOHEADER16 *bi, UINT16 use, DWORD16 rop)
{
    return (i16)w32_StretchDIBits((HDC)obj(dc), x, y, w, h, xs, ys, ws, hs, bits, (const BITMAPINFO *)bi, use, rop);
}

HPALETTE16 w16_CreatePalette(const void *p) { return num(w32_CreatePalette((const LOGPALETTE *)p)); }

/* a new DC has the default palette */
HPALETTE16 w16_SelectPalette(HDC16 dc, HPALETTE16 p, BOOL16 back)
{
    HPALETTE old = obj(p) ? w32_SelectPalette((HDC)obj(dc), (HPALETTE)obj(p), back) : NULL;
    return num(old ? old : w32_GetStockObject(DEFAULT_PALETTE));
}

UINT16 w16_RealizePalette(HDC16 dc) { return (UINT16)w32_RealizePalette((HDC)obj(dc)); }
BOOL16 w16_UnrealizeObject(HGDIOBJ16 o) { (void)o; return 1; }

/* --- icons and cursors --------------------------------------------------------------------- */

HICON16 w16_LoadIcon(HINSTANCE16 inst, LPCSTR16 name) { (void)inst; return num(w32_LoadIcon(NULL, name)); }
BOOL16 w16_DestroyIcon(HICON16 h) { void *p = obj(h); w16_forget(p); free(p); return 1; }
BOOL16 w16_DrawIcon(HDC16 dc, i16 x, i16 y, HICON16 icon) { return (BOOL16)w32_DrawIcon((HDC)obj(dc), x, y, (HICON)obj(icon)); }

HCURSOR16 w16_LoadCursor(HINSTANCE16 inst, LPCSTR16 name)
{
    HCURSOR c = (HCURSOR)w32_new(OBJ_CURSOR);
    uint32_t size;
    const uint8_t *g = inst ? (const uint8_t *)exe_resource(MAKEINTRESOURCE(12), name, &size) : NULL;

    if (g)              /* a group of one: its cursor's number is at the end of its entry */
        c->u.rsrc.data = exe_resource(MAKEINTRESOURCE(1), MAKEINTRESOURCE(g[18] | g[19] << 8), &c->u.rsrc.size);
    return num(c);
}

BOOL16 w16_DestroyCursor(HCURSOR16 h) { void *p = obj(h); w16_forget(p); free(p); return 1; }

/* black and white, 32 x 32: a hot spot, then a bitmap of two pictures, the lower the mask */
static int cursor_scale = 1;    /* it grows with the picture */

static SDL_Cursor *make_cursor(const uint8_t *d)
{
    const uint8_t *image = d + 4 + 40 + 8, *mask = image + 128;
    int y, x, k = cursor_scale;
    SDL_Surface *s;
    SDL_Cursor *c = NULL;

    if (d[8] != 32 || d[12] != 64 || d[18] != 1)
        return NULL;
    s = SDL_CreateRGBSurfaceWithFormat(0, 32 * k, 32 * k, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!s)
        return NULL;
    for (y = 0; y < 32 * k; y++)
        for (x = 0; x < 32 * k; x++) {
            int at = (31 - y / k) * 4 + x / k / 8, bit = 0x80 >> (x / k & 7);

            ((Uint32 *)((char *)s->pixels + y * s->pitch))[x] = mask[at] & bit ? 0 : image[at] & bit ? 0xffffffffu : 0xff000000u;
        }
    c = SDL_CreateColorCursor(s, (d[0] | d[1] << 8) * k, (d[2] | d[3] << 8) * k);
    SDL_FreeSurface(s);
    return c;
}

static HCURSOR16 cursor;
static int over_app = 1;

static void show_cursor(void)
{
    static struct { const void *d; SDL_Cursor *c; int scale; } made[8];
    HCURSOR c = over_app ? (HCURSOR)obj(cursor) : NULL;
    static SDL_Cursor *arrow;
    int i;

    if (!SDL_WasInit(SDL_INIT_VIDEO))
        return;
    if (over_app && !cursor) {
        SDL_ShowCursor(SDL_DISABLE);
        return;
    }
    SDL_ShowCursor(SDL_ENABLE);
    if (!arrow)
        arrow = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_ARROW);
    if (!c || !c->u.rsrc.data) {
        SDL_SetCursor(arrow);
        return;
    }
    for (i = 0; i < 7 && made[i].d && made[i].d != c->u.rsrc.data; i++)
        ;
    if (!made[i].d || made[i].scale != cursor_scale) {
        SDL_Cursor *old = made[i].c;
        made[i].d = c->u.rsrc.data;
        made[i].scale = cursor_scale;
        made[i].c = make_cursor((const uint8_t *)c->u.rsrc.data);
        SDL_SetCursor(made[i].c ? made[i].c : arrow);
        if (old)
            SDL_FreeCursor(old);
        return;
    }
    SDL_SetCursor(made[i].c ? made[i].c : arrow);
}

void w16_cursor_scale(float times)
{
    int k = times < 1.5f ? 1 : times > 3.5f ? 4 : (int)(times + 0.5f);

    if (k != cursor_scale) {
        cursor_scale = k;
        show_cursor();
    }
}

HCURSOR16 w16_SetCursor(HCURSOR16 c)
{
    HCURSOR16 old = cursor;

    if (c != old) {
        cursor = c;
        show_cursor();
    }
    return old;
}

void w16_mouse_over(HWND h)
{
    int now = h == app_window;

    if (now != over_app) {
        over_app = now;
        show_cursor();
    }
}

/* --- rectangles ---------------------------------------------------------------------------- */

BOOL16 w16_PtInRect(const RECT16 *r, POINT16 p) { return p.x >= r->left && p.x < r->right && p.y >= r->top && p.y < r->bottom; }

void w16_SetRect(RECT16 *r, i16 left, i16 top, i16 right, i16 bottom)
{
    r->left = left;
    r->top = top;
    r->right = right;
    r->bottom = bottom;
}

void w16_SetRectEmpty(RECT16 *r) { w16_SetRect(r, 0, 0, 0, 0); }
void w16_InflateRect(RECT16 *r, i16 x, i16 y) { w16_SetRect(r, r->left - x, r->top - y, r->right + x, r->bottom + y); }
void w16_OffsetRect(RECT16 *r, i16 x, i16 y) { w16_SetRect(r, r->left + x, r->top + y, r->right + x, r->bottom + y); }

BOOL16 w16_IntersectRect(RECT16 *d, const RECT16 *a, const RECT16 *b)
{
    RECT wa, wb, wd;
    int r = w32_IntersectRect(&wd, wide(&wa, a), wide(&wb, b));
    narrow(d, &wd);
    return (BOOL16)r;
}

BOOL16 w16_UnionRect(RECT16 *d, const RECT16 *a, const RECT16 *b)
{
    RECT wa, wb, wd;
    int r = w32_UnionRect(&wd, wide(&wa, a), wide(&wb, b));
    narrow(d, &wd);
    return (BOOL16)r;
}

/* --- files --------------------------------------------------------------------------------- */

/* the game's folder is the C: drive of w32_kernel.c */
static const char *path(const char *name)
{
    static char buf[300];

    if (name[0] && name[1] == ':')
        return name;
    snprintf(buf, sizeof buf, "C:\\%s", name);
    return buf;
}

HFILE16 w16__lopen(LPCSTR16 name, i16 mode) { return (HFILE16)w32__lopen(path(name), mode); }
HFILE16 w16__lcreat(LPCSTR16 name, i16 attr) { return (HFILE16)w32__lcreat(path(name), attr); }
HFILE16 w16__lclose(HFILE16 f) { return (HFILE16)w32__lclose(f); }
UINT16 w16__lread(HFILE16 f, void *buf, UINT16 n) { return (UINT16)w32__lread(f, buf, n); }
UINT16 w16__lwrite(HFILE16 f, const void *buf, UINT16 n) { return (UINT16)w32__lwrite(f, buf, n); }
LONG16 w16__llseek(HFILE16 f, LONG16 off, i16 from) { return w32__llseek(f, off, from); }

HFILE16 w16_OpenFile(LPCSTR16 name, OFSTRUCT16 *of, UINT16 mode)
{
    OFSTRUCT w;
    HFILE16 f = (HFILE16)w32_OpenFile(path(name), &w, mode);

    of->nErrCode = f < 0 ? 2 : 0;
    snprintf(of->szPathName, sizeof of->szPathName, "%s", path(name));
    return f;
}

/* --- strings and numbers ------------------------------------------------------------------- */

i16 w16_lstrlen(LPCSTR16 s) { return s ? (i16)strlen(s) : 0; }
LPSTR16 w16_lstrcpy(LPSTR16 d, LPCSTR16 s) { return strcpy(d, s); }
LPSTR16 w16_lstrcat(LPSTR16 d, LPCSTR16 s) { return strcat(d, s); }

i16 w16_wsprintf(LPSTR16 buf, LPCSTR16 fmt, ...)
{
    va_list ap;
    int n;

    va_start(ap, fmt);
    n = vsnprintf(buf, 1024, fmt, ap);
    va_end(ap);
    return (i16)n;
}

/* Borland C++ 3.1's */
static u32 seed = 1;

void bc_srand(u16 s)
{
    seed = s;
    bc_rand();
}

i16 bc_rand(void)
{
    seed = seed * 0x015A4E35u + 1;
    return (i16)(seed >> 16 & 0x7fff);
}

uint32_t port_rand(int set, uint32_t s)
{
    if (set)
        seed = s;
    return seed;
}

char *bc_ltoa(i32 v, char *buf, int radix)
{
    SDL_ltoa(v, buf, radix);
    return buf;
}

char *bc_itoa(i16 v, char *buf, int radix) { return bc_ltoa(radix == 10 ? v : (u16)v, buf, radix); }

/* --- sound --------------------------------------------------------------------------------- */

BOOL16 w16_sndPlaySound(LPCSTR16 wav, UINT16 how)
{
    (void)how;
    sound_play((const uint8_t *)wav);
    return 1;
}

/* the MIDI sequencer, with one song open at a time */
DWORD16 w16_mciSendCommand(UINT16 id, UINT16 msg, DWORD16 flags, void *param)
{
    (void)id;
    switch (msg) {
    case 0x803: {               /* MCI_OPEN */
        MCI_OPEN_PARMS16 *p = (MCI_OPEN_PARMS16 *)param;
        size_t n;
        void *d = SDL_LoadFile(w32_path(path(p->lpstrElementName), 0), &n);
        if (!d)
            return 275;         /* MCIERR_FILE_NOT_FOUND */
        p->wDeviceID = 1;
        music_open((unsigned char *)d, n);
        return 0;
    }
    case 0x804:                 /* MCI_CLOSE */
        music_stop();
        return 0;
    case 0x806: {               /* MCI_PLAY */
        MCI_PLAY_PARMS16 *p = (MCI_PLAY_PARMS16 *)param;
        music_play(flags & 4 ? p->dwFrom : 0, flags & 1 ? (void *)obj((u16)p->dwCallback) : NULL);
        return 0;
    }
    case 0x808:                 /* MCI_STOP */
        music_stop();
        return 0;
    case 0x814: {               /* MCI_STATUS: the position, or the port, which is the MIDI Mapper */
        MCI_STATUS_PARMS16 *p = (MCI_STATUS_PARMS16 *)param;
        p->dwReturn = p->dwItem == 2 ? music_position() : 0xffff;
        return 0;
    }
    }
    return 261;                 /* MCIERR_UNRECOGNIZED_COMMAND */
}
