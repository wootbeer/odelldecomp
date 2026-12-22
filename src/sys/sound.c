/* sound.c: the game's sounds (8-bit WAVEs) and its MIDI music, mixed into one SDL audio stream. Music plays on the
 * built-in OPL3 emulation (opl_music.cpp), or on TinySoundFont if there is a SoundFont. */
#include <SDL.h>

#include "opl_music.h"
#include "sound.h"
#include "w32_internal.h"

#define TSF_IMPLEMENTATION
#define TSF_STATIC
#include "vendor/tsf.h"
#define TML_IMPLEMENTATION
#define TML_STATIC
#include "vendor/tml.h"

#define RATE 44100
#define MM_MCINOTIFY 0x3B9

SoundSettings sound_settings = {100, 100, 100};

static SDL_AudioDeviceID dev;
static void lock(void) { if (dev) SDL_LockAudioDevice(dev); }
static void unlock(void) { if (dev) SDL_UnlockAudioDevice(dev); }

/* --- sounds -------------------------------------------------------------------------------- */

static uint8_t *wave;           /* mono, 8 bits */
static uint32_t wave_len;
static double wave_pos, wave_step;

static uint32_t rd32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

void sound_play(const uint8_t *w)
{
    uint32_t p, end, rate = 11025, len = 0;
    const uint8_t *data = NULL;

    lock();
    free(wave);
    wave = NULL;
    if (w && !memcmp(w, "RIFF", 4)) {
        end = rd32(w + 4) + 8;
        for (p = 12; p + 8 <= end; p += 8 + rd32(w + p + 4) + (rd32(w + p + 4) & 1)) {
            if (!memcmp(w + p, "fmt ", 4))
                rate = rd32(w + p + 12);
            else if (!memcmp(w + p, "data", 4)) {
                data = w + p + 8;
                len = rd32(w + p + 4);
                if (p + 8 + len > end)
                    len = end - p - 8;
                break;
            }
        }
        if (data && len && (wave = (uint8_t *)malloc(len)) != NULL) {
            memcpy(wave, data, len);
            wave_len = len;
            wave_pos = 0;
            wave_step = (double)rate / RATE;
        }
    }
    unlock();
}

/* --- music --------------------------------------------------------------------------------- */

static tsf *sf;
static OplMusic *opl;
static unsigned char *mid;
static size_t mid_size;
static tml_message *song, *at;  /* for the SoundFont */
static int playing, ended;
static double ms;               /* position */
static HWND notify_to;

static void quiet(void)
{
    int c;

    if (sf) {
        tsf_note_off_all(sf);
        for (c = 0; c < 16; c++)
            tsf_channel_midi_control(sf, c, 121, 0);
    }
}

static void event(const tml_message *m)
{
    int ch = m->channel & 15;

    switch (m->type) {
    case TML_PROGRAM_CHANGE: tsf_channel_set_presetnumber(sf, ch, m->program, ch == 9); break;
    case TML_NOTE_ON: tsf_channel_note_on(sf, ch, m->key, m->velocity / 127.0f); break;
    case TML_NOTE_OFF: tsf_channel_note_off(sf, ch, m->key); break;
    case TML_PITCH_BEND: tsf_channel_set_pitchwheel(sf, ch, m->pitch_bend); break;
    case TML_CONTROL_CHANGE: tsf_channel_midi_control(sf, ch, m->control, m->control_value); break;
    }
}

void music_open(unsigned char *d, size_t n)
{
    music_stop();
    lock();
    tml_free(song);
    SDL_free(mid);
    mid = d;
    mid_size = n;
    song = sf ? tml_load_memory(d, (int)n) : NULL;
    unlock();
}

void music_play(uint32_t from, void *notify)
{
    static short skip[2 * 4096];

    lock();
    quiet();
    ended = 0;
    ms = from;
    notify_to = (HWND)notify;
    if (sf) {
        for (at = song; at && at->time < from; at = at->next)
            if (at->type != TML_NOTE_ON && at->type != TML_NOTE_OFF)
                event(at);
        playing = song != NULL;
    } else if (opl && mid && opl_load(opl, mid, mid_size)) {
        /* the chip can't jump: it plays the part before, unheard */
        long long left = (long long)from * RATE / 1000;
        for (; left > 0 && !opl_at_end(opl); left -= 4096)
            opl_render(opl, skip, left < 4096 ? (unsigned)left : 4096);
        playing = 1;
    }
    unlock();
}

void music_stop(void)
{
    lock();
    playing = 0;
    ended = 0;
    quiet();
    unlock();
    if (notify_to)
        w32_PostMessage(notify_to, MM_MCINOTIFY, 4, 1);     /* MCI_NOTIFY_ABORTED */
    notify_to = NULL;
}

uint32_t music_position(void) { return (uint32_t)ms; }

void w16_music_poll(void)
{
    HWND to = notify_to;

    if (!ended)
        return;
    ended = 0;
    notify_to = NULL;
    if (to)
        w32_PostMessage(to, MM_MCINOTIFY, 1, 1);            /* MCI_NOTIFY_SUCCESSFUL */
}

/* --- the mixer ----------------------------------------------------------------------------- */

static void SDLCALL mix(void *user, Uint8 *stream, int bytes)
{
    static float buf[2 * 1024];
    static short fm[2 * 1024];
    int16_t *out = (int16_t *)stream;
    int frames = bytes / 4, n, i;

    (void)user;
    for (; frames > 0; frames -= n, out += 2 * n) {
        float fx = sound_settings.master * sound_settings.effects / 10000.0f * 0.8f;
        float mu = sound_settings.master * sound_settings.music / 10000.0f;

        n = frames < 1024 ? frames : 1024;
        memset(buf, 0, sizeof(float) * 2 * (size_t)n);
        for (i = 0; i < n && wave; i++) {
            uint32_t k = (uint32_t)wave_pos;
            float a, b, s;
            if (k >= wave_len) {
                free(wave);
                wave = NULL;
                break;
            }
            a = (float)wave[k] - 128;
            b = k + 1 < wave_len ? (float)wave[k + 1] - 128 : a;
            s = (a + (b - a) * (float)(wave_pos - k)) / 128 * fx;
            buf[2 * i] += s;
            buf[2 * i + 1] += s;
            wave_pos += wave_step;
        }
        if (sf) {
            tsf_set_volume(sf, mu);
            for (i = 0; i < n; i += 64) {       /* in small steps, so that notes start close to their time */
                int step = n - i < 64 ? n - i : 64;
                if (playing) {
                    ms += step * 1000.0 / RATE;
                    for (; at && at->time <= ms; at = at->next)
                        event(at);
                    if (!at)
                        playing = 0, ended = 1;
                }
                tsf_render_float(sf, buf + 2 * i, step, 1);
            }
        } else if (opl && playing) {
            opl_render(opl, fm, (unsigned)n);
            ms += n * 1000.0 / RATE;
            for (i = 0; i < 2 * n; i++)
                buf[i] += fm[i] * mu * 0.55f / 32768;
            if (opl_at_end(opl))
                playing = 0, ended = 1;
        }
        for (i = 0; i < 2 * n; i++) {
            int v = (int)(buf[i] * 32767);
            out[i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
        }
    }
}

void sound_init(const char *game_dir)
{
    SDL_AudioSpec want, have;
    char path[1200];
    void *d;
    size_t n;

    snprintf(path, sizeof path, "%s/soundfont.sf2", game_dir);
    if ((d = SDL_LoadFile(path, &n)) != NULL) {
        sf = tsf_load_memory(d, (int)n);
        SDL_free(d);
    }
    if (sf) {
        tsf_set_output(sf, TSF_STEREO_INTERLEAVED, RATE, -6.0f);
        tsf_set_max_voices(sf, 96);
        tsf_channel_set_bank_preset(sf, 9, 128, 0);
    } else
        opl = opl_new(RATE);
    SDL_zero(want);
    want.freq = RATE;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = 1024;
    want.callback = mix;
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) == 0)
        dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (dev)
        SDL_PauseAudioDevice(dev, 0);
    else
        fprintf(stderr, "odell: no sound: %s\n", SDL_GetError());
}

void sound_quit(void)
{
    if (dev)
        SDL_CloseAudioDevice(dev);
    dev = 0;
}
