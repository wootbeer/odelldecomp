#include "ODELL.H"

Image far *g_0d0a;
Dib far *g_0d0e;
int g_0d12;
int g_0d14;
RECT g_0d16;
unsigned g_0d1e;
unsigned g_0d20;
int g_0d22[4];
int g_0d2a;
int g_0d2c;
int g_0d2e;
Image far *g_0d30;
Dib far *g_0d34;
unsigned g_0d38;

/* 2:160e */
void far sub_2_160e(int a_6, int a_8)
{
    FARPROC v_6;

    switch (a_8) {
    case 110:
        v_6 = MakeProcInstance((FARPROC)DlgIntroduction, g_0d06);
        DialogBox(g_0d06, MAKEINTRESOURCE(112), a_6, v_6);
        FreeProcInstance(v_6);
        return;
    case 111:
        v_6 = MakeProcInstance((FARPROC)DlgHelp, g_0d06);
        DialogBoxParam(g_0d06, MAKEINTRESOURCE(114), a_6, v_6, 0);
        FreeProcInstance(v_6);
        break;
    case 114:
        v_6 = MakeProcInstance((FARPROC)sub_2_16b1, g_0d06);
        DialogBox(g_0d06, MAKEINTRESOURCE(107), a_6, v_6);
        FreeProcInstance(v_6);
        break;
    }
}

/* 2:16b1 */
int FAR PASCAL sub_2_16b1(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    int v_4;
    long v_8;
    unsigned v_a;
    unsigned v_c;
    unsigned v_e;
    /* the compiler's temporary for a switch is at switch_temp_10 */

    v_a = (int)GetDialogBaseUnits();
    v_c = HIWORD(GetDialogBaseUnits());
    switch (a_c) {
    case 272:
        g_0d1e = CreateSolidBrush(0xffffff);
        g_0d0e = Dib_Create(250, 75);
        g_0d0a = Res_Lock(g_0d06, MAKEINTRESOURCE(23), "IMAGE");
        if (g_0d0a != NULL)
            sub_2_0e19(g_0d0e, g_0d0a, 0, 0, 0, 0, 0, 0, 0, -1, 0);
        g_0d12 = 0;
        g_0d14 = 9;
        v_8 = (long)v_c * 55;
        g_0d16.top = (int)(v_8 / 8);
        v_8 = (long)v_c * 80;
        g_0d16.bottom = g_0d16.top + (int)(v_8 / 8);
        v_8 = (long)v_a << 3;
        g_0d16.left = (int)(v_8 / 4);
        v_8 = (long)v_a * 188;
        g_0d16.right = g_0d16.left + (int)(v_8 / 4);
        sub_2_1eae(a_e);
        sub_10_0ed2(a_e, 0);
        return 1;
    case 25:
        switch (HIWORD(a_6)) {
        case 3:
            if (GetDlgItem(a_e, -1) == LOWORD(a_6)) {
                SetTextColor(a_a, 0);
                SetBkColor(a_a, 0xffffff);
                return g_0d1e;
            } else
                return 0;
        case 4:
            return g_0d1e;
        case 6:
            SetTextColor(a_a, 0);
            SetBkColor(a_a, 0xffffff);
            return g_0d1e;
        }
        return 0;
    case 15:
        {
        PAINTSTRUCT v_30;
        char v_54[36];
        char v_190[316];
        
        v_4 = BeginPaint(a_e, &v_30);
        if (g_0d0e != NULL)
            Dib_Show(v_4, g_0d0e, 0, 0, 10, 20, 210, 55);
        lstrcpy(v_190, "\0");
        for (v_e = g_0d12; v_e < g_0d14; v_e++) {
            LoadString(g_0d06, v_e + 10, v_54, 35);
            lstrcat(v_190, v_54);
            lstrcat(v_190, "\r\n");
        }
        DrawText(v_4, v_190, lstrlen(v_190), &g_0d16, 576);
        EndPaint(a_e, &v_30);
        return 0;
        }
    case 273:
        if (a_a == 1)
            EndDialog(a_e, 1);
        return 0;
    case 2:
        DeleteObject(g_0d1e);
        if (g_0d0a != NULL)
            Res_Free(g_0d0a);
        Dib_Free(g_0d0e);
        return 1;
    default:
        break;
    }
    return 0;
}

/* 2:1989 */
int FAR PASCAL DlgIntroduction(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    void far *v_6;

    switch (a_c) {
    case 272:
        g_0d20 = LoadResource(g_0d06, FindResource(g_0d06, MAKEINTRESOURCE(113), MAKEINTRESOURCE(10)));
        v_6 = LockResource(g_0d20);
        SetWindowText(GetDlgItem(a_e, 0x3fe), v_6);
        sub_2_1eae(a_e);
        return 1;
    case 273:
        if (a_a == 1 || a_a == 2) {
            EndDialog(a_e, 1);
            break;
        }
    case 2:
        GlobalUnlock(g_0d20);
        FreeResource(g_0d20);
        return 1;
    }
    return 0;
}

/* 2:1a2d */
int FAR PASCAL DlgHelp(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    void far *v_6;
    int v_8;
    int v_a;
    int v_c;
    char v_32[36];
    /* the compiler's temporary for a switch is at switch_temp_e */

    v_a = 0;
    v_c = 0;
    switch (a_c) {
    case 272:
        g_0d2c = 3;
        if (a_6 == 1) {
            g_0d22[v_c] = LoadResource(g_0d06, FindResource(g_0d06, MAKEINTRESOURCE(117), MAKEINTRESOURCE(10)));
            v_c++;
            g_0d2c = 4;
        }
        for (v_a = 0; v_a < 3; v_a++) {
            g_0d22[v_c] = LoadResource(g_0d06, FindResource(g_0d06, (LPSTR)(unsigned)(v_a + 114), MAKEINTRESOURCE(10)));
            v_c++;
        }
        v_8 = GetDlgItem(a_e, 0x3f7);
        SetFocus(v_8);
        g_0d2a = 0;
        g_0d2e = 0x59f - g_0d2c + 1;
        v_a = LoadString(g_0d06, g_0d2e + g_0d2a, &v_32, 35);
        SetWindowText(GetDlgItem(a_e, 0x3fd), &v_32);
        v_6 = LockResource(g_0d22[g_0d2a]);
        SetWindowText(GetDlgItem(a_e, 0x3e8), v_6);
        GlobalUnlock(g_0d22[g_0d2a]);
        sub_2_1eae(a_e);
        return 0;
    case 273:
        switch (a_a) {
        case 2:
        case 0x3f8:
            EndDialog(a_e, 1);
            break;
        case 0x3f6:
            g_0d2a--;
            v_8 = GetDlgItem(a_e, 0x3f7);
            EnableWindow(v_8, 1);
            if (g_0d2a == 0) {
                v_8 = GetDlgItem(a_e, 0x3f6);
                EnableWindow(v_8, 0);
                v_8 = GetDlgItem(a_e, 0x3f7);
                SetFocus(v_8);
            }
            LoadString(g_0d06, g_0d2e + g_0d2a, &v_32, 35);
            SetWindowText(GetDlgItem(a_e, 0x3fd), &v_32);
            v_6 = LockResource(g_0d22[g_0d2a]);
            SetWindowText(GetDlgItem(a_e, 0x3e8), v_6);
            GlobalUnlock(g_0d22[g_0d2a]);
            return 1;
        case 0x3f7:
            g_0d2a++;
            v_8 = GetDlgItem(a_e, 0x3f6);
            EnableWindow(v_8, 1);
            if (g_0d2c - 2 < g_0d2a) {
                v_8 = GetDlgItem(a_e, 0x3f7);
                EnableWindow(v_8, 0);
                v_8 = GetDlgItem(a_e, 0x3f8);
                SetFocus(v_8);
                }
            LoadString(g_0d06, g_0d2e + g_0d2a, &v_32, 35);
            SetWindowText(GetDlgItem(a_e, 0x3fd), &v_32);
            v_6 = LockResource(g_0d22[g_0d2a]);
            SetWindowText(GetDlgItem(a_e, 0x3e8), v_6);
            GlobalUnlock(g_0d22[g_0d2a]);
            return 1;
        }
        return 1;
    case 2:
        for (v_a = 0; v_a < g_0d2c; v_a++)
            FreeResource(g_0d22[v_a]);
        return 1;
    }
    return 0;
}

/* 2:1ce8 */
int FAR PASCAL DlgSplash(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    int v_4;
    /* the compiler's temporary for a switch is at switch_temp_6 */

    switch (a_c) {
    case 272:
        g_0d38 = CreateSolidBrush(0xffffff);
        g_0d34 = Dib_Create(250, 75);
        g_0d30 = Res_Lock(g_0d06, MAKEINTRESOURCE(23), "IMAGE");
        if (g_0d30 != NULL)
            sub_2_0e19(g_0d34, g_0d30, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        sub_2_1eae(a_e);
        sub_10_0ed2(a_e, 1);
        SetTimer(a_e, 399, 0xfa0, 0);
        return 1;
    case 25:
        switch (HIWORD(a_6)) {
        case 4:
            return g_0d38;
        case 6:
            SetTextColor(a_a, 0);
            SetBkColor(a_a, 0xffffff);
            return g_0d38;
        }
        return 0;
    case 15:
        {
        PAINTSTRUCT v_26;
        
        v_4 = BeginPaint(a_e, &v_26);
        if (g_0d34 != NULL)
            Dib_Show(v_4, g_0d34, 0, 0, 10, 20, 210, 55);
        EndPaint(a_e, &v_26);
        return 0;
        }
    case 256:
    case 257:
    case 273:
    case 275:
    case 513:
    case 514:
    case 516:
    case 517:
        KillTimer(a_e, 399);
        EndDialog(a_e, 1);
        return 0;
    case 2:
        DeleteObject(g_0d38);
        if (g_0d30 != NULL)
            Res_Free(g_0d30);
        Dib_Free(g_0d34);
        return 1;
    default:
        break;
    }
    return 0;
}

/* 2:1eae */
void far sub_2_1eae(int a_6)
{
    RECT v_a;
    RECT v_12;
    int v_14;
    int v_16;

    GetWindowRect(a_6, &v_a);
    GetWindowRect(g_hwnd, &v_12);
    v_14 = v_a.right - v_a.left;
    v_16 = v_a.bottom - v_a.top;
    MoveWindow(a_6, (v_12.right - v_12.left - v_14) / 2 + v_12.left, (v_12.bottom - v_12.top - v_16) / 2 + v_12.top, v_14, v_16, 0);
}
