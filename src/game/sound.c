#include "odell.h"

i32 g_musicPosition = 0;

/* 5:0c44 */
void Sound_Stop(void)
{
    if (g_sound != 0) {
        sndPlaySound(NULL, 0);
        GlobalUnlock(g_sound);
        FreeResource(g_sound);
        g_sound = 0;
    }
}

/* 5:0c7b */
void Sound_Play(i16 id)
{
    void *wave;

    if (g_soundOn != 0) {
        if (g_sound != 0) {
            sndPlaySound(NULL, 0);
            GlobalUnlock(g_sound);
            FreeResource(g_sound);
            g_sound = 0;
        }
        g_sound = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(id), "SOUND"));
        if (g_sound != 0) {
            wave = LockResource(g_sound);
            sndPlaySound(wave, SND_ASYNC | SND_MEMORY);
        }
    }
}

/* 5:0cfa */
i16 Music_Pump(void)
{
    if (g_musicOn != 0 && g_musicPlaying == 0) {
        if (g_mode != MODE_MINIMISED)
            Music_Start();
        return 1;
    } else
        return 0;
}

/* 5:0d2d */
void Music_Init(void)
{
    g_musicOn = 1;
    g_musicPlaying = 0;
    g_tune = TUNE_MAIN;
    g_musicPosition = 0;
    g_sound = 0;
}

/* 5:0d5b */
void Music_Stop(void)
{
    i32 err;
    MCI_STATUS_PARMS status;

    if (g_musicPlaying != 0) {
        status.dwItem = MCI_STATUS_POSITION;
        err = mciSendCommand(g_musicDevice, MCI_STATUS, MCI_STATUS_ITEM, &status);
        g_musicPosition = status.dwReturn;
        Music_Close();
        g_musicPlaying = 0;
    }
}

/* 5:0db0 */
void Music_Start(void)
{
    if (g_musicPlaying == 0 && g_musicOn != 0) {
        Music_Open(g_hwnd, g_tune);
        g_musicPlaying = 1;
    }
}

/* 5:0de2 */
void Music_Select(i16 tune)
{
    Music_Stop();
    g_musicPosition = 0;
    if (tune < 0)
        g_tune = rand() % TUNE_SUCCESS;
    else
        g_tune = (char)tune;
}

/* 5:0e1a */
i32 Music_Open(u16 hwnd, u8 tune)
{
    i32 err;
    MCI_OPEN_PARMS opening;
    MCI_STATUS_PARMS status;
    char name[20];

    if (g_musicOn != 0) {
        opening.dwCallback = (DWORD)hwnd;
        opening.lpstrDeviceType = "sequencer";
        LoadString(g_instance, tune + STR_TUNES, name, 20);
        opening.lpstrElementName = name;
        err = mciSendCommand(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_OPEN_ELEMENT | 2, &opening);
        if (err != 0)
            return err;
        g_musicDevice = opening.wDeviceID;
        status.dwItem = MCI_SEQ_STATUS_PORT;
        err = mciSendCommand(g_musicDevice, MCI_STATUS, MCI_STATUS_ITEM, &status);
        if (err != 0)
            return 0;
        if (LOWORD(status.dwReturn) != 0xffff)
            return 0;
        g_musicPlay.dwCallback = (DWORD)hwnd;
        g_musicPlay.dwFrom = g_musicPosition;
        g_musicPlay.dwTo = 0;
        err = mciSendCommand(g_musicDevice, MCI_PLAY, MCI_NOTIFY | MCI_FROM, &g_musicPlay);
        if (err != 0) {
            mciSendCommand(g_musicDevice, MCI_CLOSE, 0, 0);
            return err;
        }
    }
    return 0;
}

/* 5:0f2c */
i32 Music_Repeat(void)
{
    i32 err;

    g_musicPlay.dwFrom = 0;
    g_musicPlay.dwTo = 0;
    err = mciSendCommand(g_musicDevice, MCI_PLAY, MCI_NOTIFY | MCI_FROM, &g_musicPlay);
    if (err != 0)
        mciSendCommand(g_musicDevice, MCI_CLOSE, 0, 0);
    return err;
}

/* 5:0f90 */
i32 Music_Close(void)
{
    i32 err;

    err = mciSendCommand(g_musicDevice, MCI_STOP, MCI_WAIT, 0);
    err = mciSendCommand(g_musicDevice, MCI_CLOSE, MCI_WAIT, 0);
    return err;
}
