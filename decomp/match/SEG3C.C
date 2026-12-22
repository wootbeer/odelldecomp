#include "ODELL.H"

/* 3:062e */
int far sub_3_062e(DWORD a_6, int a_a, char far *a_c)
{
    char far *v_6;
    int v_8;
    int v_a;
    int v_c;
    int v_e;

    v_6 = g_0d3c;
    v_8 = 0;
    v_a = 0;
    v_6 = v_6 + a_a * 10 * sizeof(RulerEntry);
    do {
        if (*v_6 == 0)
            v_8 = 1;
        else {
            v_6 = v_6 + 16;
            if (*(DWORD far *)v_6 <= a_6) {
                v_8 = 1;
                v_6 = v_6 - 16;
            } else {
                v_6 = v_6 + sizeof(DWORD);
                v_a++;
            }
        }
    } while (v_8 == 0 && v_a < 10);
    if (v_8 != 0) {
        for (v_c = 10 - v_a - 1; v_c > 0; v_c--) {
            for (v_e = 0; v_e < 20; v_e++)
                v_6[v_c * sizeof(RulerEntry) + v_e] = v_6[(v_c - 1) * sizeof(RulerEntry) + v_e];
        }
        lstrcpy(v_6, a_c);
        v_6 = v_6 + 16;
        *(DWORD far *)v_6 = a_6;
    }
    return v_8;
}

/* 3:0742 */
int far sub_3_0742(int a_6, int a_8, int a_a, DWORD a_c, int a_10)
{
    int v_4;
    FARPROC v_8;

    v_4 = 0;
    if (sub_3_025c() == 0)
        return 0;
    if (sub_3_0450(a_c, a_a) != 0) {
        if (g_0cb0 == 2 && a_10 != 3 && a_10 != 4) {
            v_8 = MakeProcInstance((FARPROC)DlgCongratulations, a_6);
            v_4 = DialogBox(a_6, MAKEINTRESOURCE(111), a_8, v_8);
            FreeProcInstance(v_8);
        } else
            v_4 = 1;
        if (v_4 != 0) {
            v_8 = MakeProcInstance((FARPROC)DlgEnterName, a_6);
            v_4 = DialogBox(a_6, MAKEINTRESOURCE(109), a_8, v_8);
            FreeProcInstance(v_8);
            if (v_4 != 0)
                sub_3_04de(a_c, a_a, g_0d42);
            sub_3_0315();
            return 1;
        } else {
            sub_3_0315();
            return 0;
        }
    }
    sub_3_0315();
    return 0;
}

/* 3:082f */
int FAR PASCAL DlgCongratulations(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    switch (a_c) {
    case 272:
        sub_2_1eae(a_e);
        return 0;
    case 273:
        switch (a_a) {
        case 0x405:
            EndDialog(a_e, 0);
            break;
        case 0x404:
            EndDialog(a_e, 1);
            break;
        default:
            break;
        }
    }
    return 0;
}

/* 3:0881 */
int FAR PASCAL DlgEnterName(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    int v_4;
    int v_6;

    switch (a_c) {
    case 272:
        v_6 = GetDlgItem(a_e, 0x3f2);
        SetFocus(v_6);
        SendDlgItemMessage(a_e, 0x3f2, 0x415, 15, 0);
        sub_2_1eae(a_e);
        return 0;
    case 273:
        switch (a_a) {
        case 1:
            *(int far *)g_0d42 = 15;
            v_4 = (int)SendDlgItemMessage(a_e, 0x3f2, 0x414, 0, g_0d42);
            if (v_4 == 0)
                lstrcpy(g_0d42, "Unknown Fish");
            else
                g_0d42[v_4] = 0;
            EndDialog(a_e, 1);
            return 0;
        case 2:
            EndDialog(a_e, 0);
        }
        break;
    }
    return 0;
}
