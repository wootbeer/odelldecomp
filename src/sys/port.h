/* port.h: what the port adds to the game, between the game's files and the system's */
#ifndef PORT_H
#define PORT_H

#include <stdint.h>

/* --- the reef's views (src/game/reefview.c) --- */

enum { REEF_SCREENS, REEF_SCROLL, REEF_WHOLE };    /* one of nine screens, as in 1994; a camera that follows; all of it */

#define REEF_ZOOMS 5

extern int reef_view;           /* what the player asked for */
extern int reef_zoom;           /* how much of the reef the camera shows, 0 the closest */
extern int reef_blend;          /* the nine paintings' colours meet */
extern int reef_mark;           /* an arrow over the player's fish, in the whole reef */
extern int reef_smooth;         /* creatures move between the game's 20 steps a second */
extern int reef_native;         /* REEF_SCREENS too shows the living reef around the screen, on a display of another shape */
extern int reef_wide;           /* now all nine screens are one stage: any of the above but the plain REEF_SCREENS */

extern int reef_hole;           /* the colour that marks where the reef goes in the window */

void Reef_SetView(int view);    /* at any time */
void Reef_SetZoom(int zoom);
void Reef_SetNative(int on);

extern int reef_side;           /* pixels shown on each side beyond the window's 512, on a wide display */
int Reef_MoreRows(void);        /* the most reef_tall that there is reef for */
extern int reef_tall;           /* and rows below its 320, on a tall one. The pointer's come after the status line */

/* The reef's picture, or 0 if the game's own is to be shown.
   pix: w + 1 by h + 1 pixels in the game's palette. The view is w by h of them, starting at fx, fy (0 to 1).
   shade: 4 bytes a pixel, to add to its red, green and blue (the last is unused), or NULL.
   base: how much of w fills the game's window, in the middle. The rest is for the sides of a wide display.
   h includes what reef_tall needs. */
int Reef_Frame(const uint8_t **pix, const int8_t **shade, int *w, int *h, int *base, float *fx, float *fy);

/* What to show beside the game's own picture in row y: n pixels, the nearest first. Returns the brightness (up to 255,
   0: nothing), and in *fade after how many pixels it has faded out. */
int Game_Beside(int y, int right, uint8_t *out, int n, int *fade);

/* what the game is doing */
int Game_Ready(void);           /* the program has started */
int Game_Playing(void);         /* in a game, not paused */
int Game_Running(void);         /* in a game, paused or not */
void Game_BiteNearest(void);

/* --- save states and rewinding (src/game/snapshot.c) --- */

#define STATE_SLOTS 5           /* 1 to 5; 0 is saved by itself when a phone puts the game away */

int State_Save(int slot);       /* 0: could not */
int State_Load(int slot);
int State_Label(int slot, char *text, int n);   /* for the menu; 0: empty */
void Rewind_Note(void);         /* after each step of the game */
void Rewind_Forget(void);
int Rewind_Step(int n);         /* n half seconds back; 0: no further */

/* --- the system's side --- */

int port_command(int id);       /* the Port menu's commands; 0: not one of them */
int port_steer(float *x, float *y);     /* keys or a stick steer: -1 to 1 each; 0: the pointer does */
int port_rewinding(void);       /* the rewind key is held */
void port_colour(int i, int rgb[3]);    /* of the game's palette */
void port_idle(void);           /* shows the picture while the game waits by itself */
const char *port_state_file(int slot);
uint32_t port_rand(int set, uint32_t seed);     /* the game's random number */
void port_reef_changed(void);   /* the view was switched */

#endif
