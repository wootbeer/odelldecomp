#include "ODELL.H"

/* 5:0e1a */
long far sub_5_0e1a(unsigned a_6, unsigned char a_8)
{
    long v_6;
    MCI_OPEN_PARMS v_1a;
    MCI_STATUS_PARMS v_2a;
    char v_3e[20];

    if (g_0cf8 != 0) {
        v_1a.dwCallback = (DWORD)a_6;
        v_1a.lpstrDeviceType = "sequencer";
        LoadString(g_0d06, a_8 + 1, v_3e, 20);
        v_1a.lpstrElementName = v_3e;
        v_6 = mciSendCommand(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_OPEN_ELEMENT | 2, (DWORD)(LPVOID)&v_1a);
        if (v_6 != 0)
            return v_6;
        g_0eb7 = v_1a.wDeviceID;
        v_2a.dwItem = 0x4003;
        v_6 = mciSendCommand(g_0eb7, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)(LPVOID)&v_2a);
        if (v_6 != 0)
            return 0;
        if (LOWORD(v_2a.dwReturn) != -1)
            return 0;
        g_0eab.dwCallback = (DWORD)a_6;
        g_0eab.dwFrom = g_0330;
        g_0eab.dwTo = 0;
        v_6 = mciSendCommand(g_0eb7, MCI_PLAY, MCI_NOTIFY | MCI_FROM, (DWORD)(LPVOID)&g_0eab);
        if (v_6 != 0) {
            mciSendCommand(g_0eb7, MCI_CLOSE, 0, 0);
            return v_6;
        }
    }
    return 0;
}

/* 5:0f2c */
long far sub_5_0f2c(void)
{
    long v_6;

    g_0eab.dwFrom = 0;
    g_0eab.dwTo = 0;
    v_6 = mciSendCommand(g_0eb7, 0x806, 5, &g_0eab);
    if (v_6 != 0)
        mciSendCommand(g_0eb7, 0x804, 0, 0);
    return v_6;
}

/* 5:0f90 */
long far sub_5_0f90(void)
{
    long v_6;

    v_6 = mciSendCommand(g_0eb7, MCI_STOP, MCI_WAIT, 0);
    v_6 = mciSendCommand(g_0eb7, MCI_CLOSE, MCI_WAIT, 0);
    return v_6;
}
