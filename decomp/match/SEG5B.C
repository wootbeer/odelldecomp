#include "ODELL.H"

/* 5:0c44 */
void far sub_5_0c44(void)
{
    if (g_0ea6 != 0) {
        sndPlaySound(NULL, 0);
        GlobalUnlock(g_0ea6);
        FreeResource(g_0ea6);
        g_0ea6 = 0;
    }
}

/* 5:0c7b */
void far Sound_Play(int a_6)
{
    void far *v_6;

    if (g_0cf6 != 0) {
        if (g_0ea6 != 0) {
            sndPlaySound(NULL, 0);
            GlobalUnlock(g_0ea6);
            FreeResource(g_0ea6);
            g_0ea6 = 0;
        }
        g_0ea6 = LoadResource(g_0d06, FindResource(g_0d06, (LPCSTR)a_6, "SOUND"));
        if (g_0ea6 != 0) {
            v_6 = LockResource(g_0ea6);
            sndPlaySound(v_6, 5);
        }
    }
}

/* 5:0cfa */
int far Music_Pump(void)
{
    if (g_0cf8 != 0 && g_0ea8 == 0) {
        if (g_0cac != 5)
            Music_Start();
        return 1;
    } else
        return 0;
}

/* 5:0d2d */
void far Music_Init(void)
{
    g_0cf8 = 1;
    g_0ea8 = 0;
    g_0eaa = 4;
    g_0330 = 0;
    g_0ea6 = 0;
}

/* 5:0d5b */
void far Music_Stop(void)
{
    long v_6;
    MCI_STATUS_PARMS v_16;

    if (g_0ea8 != 0) {
        v_16.dwItem = MCI_STATUS_POSITION;
        v_6 = mciSendCommand(g_0eb7, MCI_STATUS, MCI_STATUS_ITEM, (DWORD)(LPVOID)&v_16);
        g_0330 = v_16.dwReturn;
        sub_5_0f90();
        g_0ea8 = 0;
    }
}

/* 5:0db0 */
void far Music_Start(void)
{
    if (g_0ea8 == 0 && g_0cf8 != 0) {
        sub_5_0e1a(g_hwnd, g_0eaa);
        g_0ea8 = 1;
    }
}

/* 5:0de2 */
void far Music_Select(int a_6)
{
    Music_Stop();
    g_0330 = 0;
    if (a_6 < 0)
        g_0eaa = rand() % 8;
    else
        g_0eaa = *(char far *)&a_6;
}
