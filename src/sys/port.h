/* port.h: what the port adds to the game, between the game's files and the system's */
#ifndef PORT_H
#define PORT_H

#include <stdint.h>

/* --- the reef's views (src/game/reefview.c) --- */

enum { REEF_SCREENS, REEF_SCROLL, REEF_WHOLE };    /* one of nine screens, as in 1994; a camera; all of it */

#define REEF_ZOOMS 5

extern int reef_view;           /* what the player asked for */
extern int reef_zoom;           /* how much of the reef the camera shows, 0 the closest */
extern int reef_blend;          /* the nine paintings' colours meet */
extern int reef_mark;           /* an arrow over the player's fish, in the whole reef */
extern int reef_smooth;         /* creatures move between the game's 20 steps a second */
extern int reef_wide;           /* the reef is one place now: not REEF_SCREENS */

extern int reef_hole;           /* the colour the window has where the reef goes */

void Reef_SetView(int view);    /* at any time */
void Reef_SetZoom(int zoom);

extern int reef_side;           /* how much more than its 512 pixels the window shows on each side, on a wide display */

/* The reef's picture now: 8-bit pixels in the game's palette, w + 1 by h + 1. The view is w by h of it, from fx, fy
   (0 to 1). shade: what to add to each pixel's red, green and blue (and one more byte), or NULL.
   The middle of it, `base` pixels, goes to the 512 of the game's window; the rest is for the sides. At most the whole
   reef's width, 1536: beyond that it begins again. 0 when the game's own picture is to be shown. */
int Reef_Frame(const uint8_t **pix, const int8_t **shade, int *w, int *h, int *base, float *fx, float *fy);

/* a row of what belongs next to the game's own picture: n pixels to the left of it, the nearest first, or to the right.
   Returns how bright it is there, at most 255, and in *fade how many pixels away it ends; 0: nothing */
int Game_Beside(int y, int right, uint8_t *out, int n, int *fade);

/* what the game is doing */
int Game_Ready(void);           /* the program has started */
int Game_Playing(void);         /* a game goes on: not paused */
int Game_Running(void);         /* there is a game, paused or not */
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
