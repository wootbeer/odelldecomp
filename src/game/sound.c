#include "odell.h"

i32 g_0330 = 0;

/* 5:0c44 */
void sub_5_0c44(void)
{
    if (g_0ea6 != 0) {
        sndPlaySound(NULL, 0);
        GlobalUnlock(g_0ea6);
        FreeResource(g_0ea6);
        g_0ea6 = 0;
    }
}

/* 5:0c7b */
void Sound_Play(i16 a_6)
{
    void *v_6;

    if (g_0cf6 != 0) {
        if (g_0ea6 != 0) {
            sndPlaySound(NULL, 0);
            GlobalUnlock(g_0ea6);
            FreeResource(g_0ea6);
            g_0ea6 = 0;
        }
        g_0ea6 = LoadResource(g_0d06, FindResource(g_0d06, MAKEINTRESOURCE(a_6), "SOUND"));
        if (g_0ea6 != 0) {
            v_6 = LockResource(g_0ea6);
            sndPlaySound(v_6, 5);
        }
    }
}

/* 5:0cfa */
i16 Music_Pump(void)
{
    if (g_0cf8 != 0 && g_0ea8 == 0) {
        if (g_0cac != 5)
            Music_Start();
        return 1;
    } else
        return 0;
}

/* 5:0d2d */
void Music_Init(void)
{
    g_0cf8 = 1;
    g_0ea8 = 0;
    g_0eaa = 4;
    g_0330 = 0;
    g_0ea6 = 0;
}

/* 5:0d5b */
void Music_Stop(void)
{
    i32 v_6;
    MCI_STATUS_PARMS v_16;

    if (g_0ea8 != 0) {
        v_16.dwItem = MCI_STATUS_POSITION;
        v_6 = mciSendCommand(g_0eb7, MCI_STATUS, MCI_STATUS_ITEM, &v_16);
        g_0330 = v_16.dwReturn;
        sub_5_0f90();
        g_0ea8 = 0;
    }
}

/* 5:0db0 */
void Music_Start(void)
{
    if (g_0ea8 == 0 && g_0cf8 != 0) {
        sub_5_0e1a(g_hwnd, g_0eaa);
        g_0ea8 = 1;
    }
}

/* 5:0de2 */
void Music_Select(i16 a_6)
{
    Music_Stop();
    g_0330 = 0;
    if (a_6 < 0)
        g_0eaa = rand() % 8;
    else
        g_0eaa = *(char *)&a_6;
}

/* 5:0e1a */
i32 sub_5_0e1a(u16 a_6, u8 a_8)
{
    i32 v_6;
    MCI_OPEN_PARMS v_1a;
    MCI_STATUS_PARMS v_2a;
    char v_3e[20];

    if (g_0cf8 != 0) {
        v_1a.dwCallback = (DWORD)a_6;
        v_1a.lpstrDeviceType = "sequencer";
        LoadString(g_0d06, a_8 + 1, v_3e, 20);
        v_1a.lpstrElementName = v_3e;
        v_6 = mciSendCommand(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_OPEN_ELEMENT | 2, &v_1a);
        if (v_6 != 0)
            return v_6;
        g_0eb7 = v_1a.wDeviceID;
        v_2a.dwItem = 0x4003;
        v_6 = mciSendCommand(g_0eb7, MCI_STATUS, MCI_STATUS_ITEM, &v_2a);
        if (v_6 != 0)
            return 0;
        if (LOWORD(v_2a.dwReturn) != 0xffff)
            return 0;
        g_0eab.dwCallback = (DWORD)a_6;
        g_0eab.dwFrom = g_0330;
        g_0eab.dwTo = 0;
        v_6 = mciSendCommand(g_0eb7, MCI_PLAY, MCI_NOTIFY | MCI_FROM, &g_0eab);
        if (v_6 != 0) {
            mciSendCommand(g_0eb7, MCI_CLOSE, 0, 0);
            return v_6;
        }
    }
    return 0;
}

/* 5:0f2c */
i32 sub_5_0f2c(void)
{
    i32 v_6;

    g_0eab.dwFrom = 0;
    g_0eab.dwTo = 0;
    v_6 = mciSendCommand(g_0eb7, 0x806, 5, &g_0eab);
    if (v_6 != 0)
        mciSendCommand(g_0eb7, 0x804, 0, 0);
    return v_6;
}

/* 5:0f90 */
i32 sub_5_0f90(void)
{
    i32 v_6;

    v_6 = mciSendCommand(g_0eb7, MCI_STOP, MCI_WAIT, 0);
    v_6 = mciSendCommand(g_0eb7, MCI_CLOSE, MCI_WAIT, 0);
    return v_6;
}
