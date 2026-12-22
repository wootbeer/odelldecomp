/* sound.h: the port's sound and music (sound.c) */
#ifndef SOUND_H
#define SOUND_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    int master, effects, music;     /* 0 to 100 */
} SoundSettings;

extern SoundSettings sound_settings;

void sound_init(const char *game_dir);  /* a .sf2 file in the game's folder plays the music, else the OPL3 */
void sound_quit(void);
void sound_play(const uint8_t *wav);    /* a RIFF WAVE in memory, or NULL to stop; one sound at a time */

void music_open(unsigned char *mid, size_t size);   /* a MIDI file from SDL_malloc, which it keeps */
void music_play(uint32_t from_ms, void *notify);    /* notify: the window MM_MCINOTIFY goes to */
void music_stop(void);
uint32_t music_position(void);      /* ms */

#endif
