#include "ODELL.H"

unsigned g_0dd6;
unsigned far *g_0dd8;
unsigned g_0ddc;
Image far *g_0dde;
Dib far *g_0de2;
RECT g_0de6;
int g_0dee[6];
int g_0dfa;
unsigned g_0dfc;

/* 4:150a */
int FAR PASCAL DlgFieldGuide(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    int v_4;
    int v_6;
    FARPROC v_a;
    /* the compiler's temporary for a switch is at switch_temp_c */

    switch (a_c) {
    case 272:
        SendDlgItemMessage(a_e, 0x414, 0x401, 1, 0);
        sub_2_1eae(a_e);
        return 1;
    case 273:
        switch (a_a) {
        case 1:
            v_4 = 0x414;
            while (v_4 <= 0x417 && SendDlgItemMessage(a_e, v_4, 0x400, 0, 0) != 1)
                v_4++;
            switch (v_4) {
            case 0x414:
                v_6 = 131;
                break;
            case 0x415:
                v_6 = 128;
                break;
            case 0x416:
                v_6 = 130;
                break;
            default:
                break;
            }
            EndDialog(a_e, v_6);
            return 1;
        case 2:
            EndDialog(a_e, -1);
            return 1;
        case 3:
            EndDialog(a_e, 124);
            return 1;
        case 0x413:
            v_a = MakeProcInstance((FARPROC)DlgGlossary, g_0d06);
            DialogBox(g_0d06, MAKEINTRESOURCE(144), a_e, v_a);
            FreeProcInstance(v_a);
            return 1;
        }
    }
    return 0;
}

/* 4:1631 */
int FAR PASCAL DlgFieldGuidePage(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    unsigned v_4;
    unsigned v_6;
    int v_8;
    /* the compiler's temporary for a switch is at switch_temp_a */

    switch (a_c) {
    case 272:
        g_0dfc = sub_7_11ac(a_e);
        g_0dd6 = LoadResource(g_0d06, FindResource(g_0d06, (LPSTR)(unsigned)LOWORD(a_6), MAKEINTRESOURCE(10)));
        g_0dd8 = LockResource(g_0dd6);
        v_4 = *g_0dd8;
        for (v_6 = 1; v_6 <= v_4; v_6++) {
            char v_2e[36];
            
            LoadString(g_0dfc, g_0dd8[v_6] + 64, v_2e, 35);
            SendDlgItemMessage(a_e, 0x415, 0x403, 0, v_2e);
        }
        SendDlgItemMessage(a_e, 0x415, 0x40e, HIWORD(a_6), 0);
        v_8 = (int)SendDlgItemMessage(a_e, 0x415, 0x407, 0, 0);
        v_8 = g_0dd8[v_8 + 1];
        sub_7_14bb(a_e, v_8);
        sub_2_1eae(a_e);
        return 1;
    case 25:
        return sub_7_12d2(a_a, a_6);
    case 8:
        Music_Stop();
        break;
    case 275:
        return sub_7_1318(a_e, a_a);
    case 15:
        sub_7_136d(a_e);
        break;
    case 273:
        switch (a_a) {
        case 1:
            EndDialog(a_e, 0);
            return 1;
        case 2:
            EndDialog(a_e, -1);
            return 1;
        case 0x415:
            if (HIWORD(a_6) == 1) {
                v_8 = (int)SendDlgItemMessage(a_e, 0x415, 0x407, 0, 0);
                v_8 = g_0dd8[v_8 + 1];
                sub_7_14bb(a_e, v_8);
                return 1;
            }
            break;
        }
        break;
    case 2:
        GlobalUnlock(g_0dd6);
        FreeResource(g_0dd6);
        sub_7_1426(a_e);
        return 1;
    }
    return 0;
}

/* 4:182a */
int FAR PASCAL DlgGlossary(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    int v_4;
    int v_6;
    int v_8;
    void far *v_c;
    long v_10;
    unsigned v_12;
    unsigned v_14;
    /* the compiler's temporary for a switch is at switch_temp_18 */
    /* the compiler's temporary for a switch is at switch_temp_16 */

    v_8 = 0;
    v_12 = (int)GetDialogBaseUnits();
    v_14 = HIWORD(GetDialogBaseUnits());
    switch (a_c) {
    case 272:
        g_0ddc = LoadLibrary("INFORES.DLL");
        for (v_6 = 0; v_6 < 5; v_6++) {
            g_0dee[v_8] = LoadResource(g_0ddc, FindResource(g_0ddc, (LPSTR)(unsigned)(v_6 + 700), MAKEINTRESOURCE(10)));
            v_8++;
        }
        SetFocus(GetDlgItem(a_e, 0x3f7));
        g_0dfa = 0;
        v_c = LockResource(g_0dee[g_0dfa]);
        SetWindowText(GetDlgItem(a_e, 0x3e8), v_c);
        ShowWindow(GetDlgItem(a_e, 0x406), 0);
        GlobalUnlock(g_0dee[g_0dfa]);
        g_0de2 = Dib_Create(400, 200);
        g_0dde = Res_Lock(g_0cae, MAKEINTRESOURCE(0x3e9), "IMAGE");
        if (g_0dde != NULL)
            sub_2_0e19(g_0de2, g_0dde, 0, 0, 0, 0, 0, 0, 0, -1, 0);
        v_10 = (long)v_14 * 10;
        g_0de6.top = (int)(v_10 / 8);
        v_10 = (long)v_14 * 120;
        g_0de6.top = g_0de6.top + (int)((v_10 / 8 - (long)Img_CellHeight(g_0dde, 0)) / 2);
        g_0de6.bottom = g_0de6.top + Img_CellHeight(g_0dde, 0);
        v_10 = (long)v_12;
        g_0de6.left = (int)(v_10 / 4);
        v_10 = (long)v_12 * 220;
        g_0de6.left = g_0de6.left + (int)((v_10 / 4 - (long)Img_CellWidth(g_0dde, 0)) / 2);
        g_0de6.right = g_0de6.left + Img_CellWidth(g_0dde, 0);
        sub_2_1eae(a_e);
        return 1;
    case 15:
        {
        PAINTSTRUCT v_38;
        
        v_4 = BeginPaint(a_e, &v_38);
        if (g_0dfa == 5) {
            if (g_0de2 != NULL)
                Dib_Show(v_4, g_0de2, 0, 0, g_0de6.left, g_0de6.top, g_0de6.right - g_0de6.left, g_0de6.bottom - g_0de6.top);
        } else
            FillRect(v_4, &g_0de6, GetStockObject(0));
        EndPaint(a_e, &v_38);
        break;
        }
    case 273:
        switch (a_a) {
        case 2:
        case 0x3f8:
            EndDialog(a_e, 1);
            return 1;
        case 0x3f6:
            g_0dfa--;
            EnableWindow(GetDlgItem(a_e, 0x3f7), 1);
            if (g_0dfa == 0) {
                EnableWindow(GetDlgItem(a_e, 0x3f6), 0);
                SetFocus(GetDlgItem(a_e, 0x3f7));
            }
            ShowWindow(GetDlgItem(a_e, 0x406), 0);
            ShowWindow(GetDlgItem(a_e, 0x3e8), 5);
            v_c = LockResource(g_0dee[g_0dfa]);
            SetWindowText(GetDlgItem(a_e, 0x3e8), v_c);
            GlobalUnlock(g_0dee[g_0dfa]);
            InvalidateRect(a_e, &g_0de6, 0);
            break;
        case 0x3f7:
            g_0dfa++;
            EnableWindow(GetDlgItem(a_e, 0x3f6), 1);
            if (g_0dfa > 4) {
                EnableWindow(GetDlgItem(a_e, 0x3f7), 0);
                SetFocus(GetDlgItem(a_e, 0x3f8));
            }
            if (g_0dfa == 5) {
                ShowWindow(GetDlgItem(a_e, 0x3e8), 0);
                ShowWindow(GetDlgItem(a_e, 0x406), 5);
                SetWindowText(GetDlgItem(a_e, 0x3e8), "The Basic Fish Parts:");
                InvalidateRect(a_e, NULL, 1);
            } else {
                ShowWindow(GetDlgItem(a_e, 0x3e8), 5);
                v_c = LockResource(g_0dee[g_0dfa]);
                SetWindowText(GetDlgItem(a_e, 0x3e8), v_c);
                GlobalUnlock(g_0dee[g_0dfa]);
            }
            break;
        }
        break;
    case 2:
        for (v_6 = 0; v_6 < 5; v_6++)
            FreeResource(g_0dee[v_6]);
        if (g_0dde != NULL)
            Res_Free(g_0dde);
        Dib_Free(g_0de2);
        if (g_0ddc > 32) {
            FreeLibrary(g_0ddc);
            return 1;
        }
        return 1;
    }
    return 0;
}
