/* w32_internal.h: what the port's Win32 files share */
#ifndef W32_INTERNAL_H
#define W32_INTERNAL_H

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "win32.h"

#ifdef _MSC_VER
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
#define strdup _strdup
#else
#include <strings.h>
#endif

enum {
    OBJ_WINDOW = 1, OBJ_DC, OBJ_PALETTE, OBJ_BITMAP, OBJ_BRUSH, OBJ_MENU, OBJ_ACCEL,
    OBJ_CURSOR, OBJ_ICON, OBJ_FONT, OBJ_RSRC, OBJ_INSTANCE, OBJ_MMIO, OBJ_PEN
};

typedef struct ListItem {
    char *text;
    LPARAM data;
} ListItem;

typedef struct MenuItem {
    UINT flags;              /* MF_POPUP, MF_CHECKED, MF_GRAYED, MF_SEPARATOR... */
    UINT id;
    char *text;
    struct w32_object *sub;  /* MF_POPUP */
} MenuItem;

typedef struct Prop {
    char name[24];
    HANDLE value;
} Prop;

#define MAX_PROPS 8

struct w32_object {
    int type;
    union {
        struct {
            char cls[32];
            WNDPROC proc;
            DLGPROC dlgproc;         /* dialogs: the program's dialog procedure */
            DWORD style, exstyle;
            UINT cls_style;
            HBRUSH background;       /* the class's */
            struct w32_object *parent; /* child windows: the parent; pop-ups: the owner */
            int x, y, w, h;          /* the window rectangle: in the parent's client area
                                      * (children) or on the screen (the others) */
            int visible, needs_paint, needs_erase, maximized, destroyed, disabled;
            unsigned seq;            /* creation order: siblings' z-order */
            HMENU menu;
            int id;
            char *text;
            HFONT font;
            Prop props[MAX_PROPS];
            LRESULT msgresult;       /* DWL_MSGRESULT */
            LONG user;               /* GWL_USERDATA */
            void *proc16;            /* the game's procedure (w16.c) */
            int ended;               /* dialogs: EndDialog was called */
            INT_PTR result;
            /* controls */
            ListItem *items;         /* list and combo boxes */
            int nitems, cursel, top, item_h;
            int check, pushed, dropped;
            int smin, smax, spos;    /* scroll bars */
            struct w32_object *list; /* combo boxes: the dropped list */
        } win;
        struct {
            struct w32_object *hwnd; /* NULL: the screen */
            struct w32_object *palette;
            struct w32_object *bitmap; /* memory DCs */
            struct w32_object *brush, *pen, *font;
            COLORREF text, bk;
            int bkmode;
            int x, y;                /* MoveToEx */
            int whole;               /* GetWindowDC: the non-client area too */
        } dc;
        struct {
            int count;
            PALETTEENTRY entry[256];
        } pal;
        struct {
            int width, height, bpp;
            BYTE *bits;
        } bmp;
        struct {
            COLORREF colour;
            int null;
            struct w32_object *pattern;
        } brush;
        struct {
            COLORREF colour;
            int style, width;
        } pen;
        struct {
            int height, weight, italic;
        } font;
        struct {
            const void *data;
            DWORD size;
        } rsrc;
        struct {
            FILE *f;
        } mmio;
        struct {
            struct MenuItem *items;
            int n;
        } menu;
    } u;
};

HANDLE w32_new(int type);

/* the Windows 95 colours of dialogs and menus */
#define FACE RGB(192, 192, 192)
#define SHADOW RGB(128, 128, 128)
#define HILITE RGB(255, 255, 255)
#define DARK RGB(0, 0, 0)
#define SELECTED RGB(0, 0, 128)

/* the screen: 8-bit pixels and the hardware palette (w32_gdi.c) */
extern int w32_screen_w, w32_screen_h;
extern BYTE *w32_screen;
extern PALETTEENTRY w32_syspal[256];
extern int w32_screen_dirty;
void w32_screen_resize(int w, int h);
BYTE w32_nearest(COLORREF c);
BYTE w32_nearest_logical(COLORREF c);  /* in the game's palette */
extern BYTE w32_palmap[256];     /* the game's palette entries in the hardware palette */
/* text in the port's font (w32_gdi.c) */
int w32_text_width(HDC dc, const char *text, int n);
int w32_line_height(HDC dc);
void w32_fill(HDC dc, const RECT *r, COLORREF c);
void w32_frame3d(HDC dc, const RECT *r, int sunken);
int w32_is_stock(HGDIOBJ o);
HDC w32_new_dc(HWND hwnd);

/* the main window, the desktop (w32_user.c) */
extern HWND w32_main_window;
extern int w32_desktop_w, w32_desktop_h;
void w32_pump_events(void);
void w32_post_key(WPARAM vk, int down);  /* a key, as from the keyboard (--press, gamepads) */
void w32_post_click(int x, int y, int right); /* a click (--click) */
void w32_view(RECT *v);          /* the part of the desktop the windows cover */
void port_mouse(int wx, int wy, int *x, int *y);     /* from the SDL window to the desktop */
void port_toggle_fullscreen(void);    /* F11, Alt+Enter */
int port_is_fullscreen(void);
void w32_post_down(int x, int y);
void w32_post_touch(int x, int y, int phase);   /* 1: down, 0: moved, 2: up */
void w32_post_move(int x, int y);         /* the pointer moved (--move) */
void w32_post_char(int c);               /* a typed character (--type) */
/* which window each screen pixel shows (slot + 1; 0: none), for clipping DCs */
const BYTE *w32_owner_map(void);
int w32_slot(HWND hwnd);
void w32_dc_slots(HDC dc, BYTE allowed[256]);
void w32_client_rect_screen(HWND h, RECT *r);  /* the client area in screen-buffer pixels */
void w32_window_rect_buffer(HWND h, RECT *r);  /* the window in screen-buffer pixels */
void w32_nc_insets(HWND h, RECT *in);
void w32_about_port(HWND owner);   /* Help > About Odell Port... */
void w32_close_droplists(HWND clicked);
HWND w32_create_control(HWND dlg, const char *cls, const char *text, DWORD style, int x, int y,
                        int w, int h, int id);
LRESULT w32_control_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
int w32_is_control_class(const char *cls);
HFONT w32_new_control_font(void);  /* the font of the control that is being made */
LRESULT w32_dialog_wndproc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
HWND w32_next_window(HWND after);  /* every window, in creation order */
void w32_paint_nc(HWND h);
int w32_is_descendant(HWND h, HWND of);

/* menus (w32_menu.c) */
int w32_menu_bar_height(HWND h);
int w32_menu_enabled(HMENU m, UINT id);
void w32_menu_paint_bar(HWND h, HDC dc, int x, int y, int w);
LRESULT w32_menu_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
int w32_menu_bar_hit(HWND h, int sx, int sy);  /* screen coordinates: the bar item, or -1 */
void w32_menu_track(HWND owner, int item, int keyboard, int ch);
int w32_menu_tracking(void);
void w32_menu_quit(void);       /* closes the open menu, then the main window */
/* a dialog, message box or menu is open: the mouse is given back while it is */
void w32_modal_enter(void);
void w32_modal_leave(void);

/* files (w32_kernel.c) */
const char *w32_path(const char *winpath, int for_write);
void w32_set_dirs(const char *game_dir, const char *user_dir);
int w32_folder_ready(const char *dir);         /* there or made now, and writable */
int w32_folder_exists(const char *dir);
int w32_folder_has_files(const char *dir);
void w32_remove_empty(const char *dir);
int w32_copy_folder(const char *from, const char *to);
int w32_list_dir(const char *winpattern, char ***names);

/* between the game's Windows 3.1 and this (w16.c) */
void w16_forget(void *p);        /* an object is gone: so is its 16-bit handle */
extern int w16_speed;            /* the game's clock, times the real one */
void w16_timers(void);           /* posts the WM_TIMERs that are due */
void w16_mouse_over(HWND h);     /* the pointer's shape belongs to the window it is over */
void w16_cursor_scale(float times);
void w16_music_poll(void);       /* sound.c: posts MM_MCINOTIFY */

/* the port's settings, menu and input (port.c) */
#include "port.h"
int w32_modal(void);             /* a dialog, message box or menu is open */
int w32_overlays(RECT *r, int max);     /* the windows over the main one */
HMENU w32_menu_new(void);
void w32_menu_add(HMENU m, UINT id, const char *text, HMENU sub);   /* no text, no id: a line */
void w32_menu_text(HMENU m, UINT id, const char *text);
HMENU port_menu(void);           /* made with the game's */
void port_menu_refresh(HMENU bar);      /* before it opens */
int port_event(const void *sdl_event);  /* 1: taken */
void port_input_step(void);
void port_settings_load(const char *dir);
int port_setting(const char *name_value);       /* name=value, as in port.ini. 0: no such setting */
void port_set_value(const char *name, int v);
int port_bind(const char *action_name, int pad);        /* bite=F, or a gamepad's button; 0: not one */
void port_settings_once(void);  /* what was set since loading is for this run, and isn't written to port.ini */
int option_set(const char *option, const char *arg);    /* options.c. 0: not a setting, -1: arg is wrong */
int option_size(const char *arg, int *w, int *h);
void option_help(void);
void option_version(void);
void port_controls(HWND owner); /* the Controls dialog (w32_dialog.c) */
int port_action_count(void);
const char *port_action_name(int i);
const char *port_action_text(int i, char *buf, int n);
void port_action_listen(int i); /* the next key or button becomes this action's; -1: stop */
int port_action_listening(void);
void port_actions_reset(void);
int port_camera(int nearer);     /* 1 or -1 */
void port_touch_action(const char *name, int down);
int touch_event(const SDL_Event *e);    /* touch.c */
void touch_draw(SDL_Renderer *r, const SDL_Rect *shown);
void touch_forget(void);
void touch_release(void);
int touch_big_menus(void);
void touch_pad(void);                  /* a gamepad is used: no buttons until a finger comes back */
int w32_menu_open(void);
int port_bar_hidden(void);             /* the menu bar isn't shown now */
int port_beyond(int x, int y);         /* a place where the reef goes on outside the game's window, on a wide or tall display */
int port_row(int y);                   /* a row of the desktop, to one of the picture with the rows of a tall display ... */
int port_row_back(int x, int row);     /* ... and back */
void w32_pointer_area(RECT *r);
void port_from_pixels(float px, float py, int *x, int *y);      /* the renderer's, to the desktop */
void port_note(const char *text);       /* a line over the game for a moment */

typedef struct {
    int fullscreen, scaling, filter;    /* scaling: 0 sharp, 1 smooth, 2 whole multiples */
    int speed;
    int touch;                  /* buttons: 0 none, 1 when a finger was used last, 2 always, with large menus */
    int text;                   /* smooth text (smooth.c) */
    int wide;                   /* the picture fills the display: 0 no, 1 darker sides, 2 the living reef in every view */
    int shape;                  /* 0: the window's; or one of the list in display.c */
    int hide_bar;               /* no menu bar in a game, until the menu is opened */
} PortSettings;
extern PortSettings port_settings;

/* the window (display.c) */
extern int port_headless;               /* there is none, for tests */
int display_open(int scale, int w, int h, int full);    /* w 0: by scale; that 0: what fits. 0: failed */
void display_resize(int w, int h);
void display_shape(int centre);         /* port_settings.shape was chosen: the window takes it */
int display_save(const char *path);     /* a .bmp; 0: failed */
void port_present(void);
void port_textures_lost(void);
void port_set_title(const char *t);
void port_warp_mouse(int x, int y);

/* the test options (script.c) */
int script_option(const char *option, const char *arg);     /* 0: not one of them, or arg is wrong */
void script_start(void);
void script_step(void);

#endif
