#include "ODELL.H"

/* 3:0cdc */
int FAR PASCAL DlgPickAFish(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    int v_4;
    int v_6;
    int v_8;
    char far *v_16[3] = { "Pick a Fish", "Challenge Fish List", "Tournament Fish List" };
    /* the compiler's temporary for a switch is at switch_temp_a */

    switch (a_c) {
    case 272:
        g_0d5c = sub_7_11ac(a_e);
        SetWindowText(a_e, v_16[g_0cb0]);
        if (g_0cb0 == 0)
            g_0d52 = LoadResource(g_0d06, FindResource(g_0d06, MAKEINTRESOURCE(127), MAKEINTRESOURCE(10)));
        else
            g_0d52 = LoadResource(g_0d06, FindResource(g_0d06, MAKEINTRESOURCE(137), MAKEINTRESOURCE(10)));
        g_0d54 = LockResource(g_0d52);
        switch (g_0cb0) {
        case 0:
            g_0d58 = *g_0d54;
            sub_7_14bb(a_e, g_0d54[1]);
            break;
        case 1:
            if (g_0cb4 == 0) {
                v_4 = *g_0d54 + 4 - 1 >> 2;
                v_6 = 0;
                for (v_8 = 0; v_8 < 4; v_8++) {
                    if (v_6 + v_4 > *g_0d54)
                        v_4 = *g_0d54 - v_6;
                    g_0cb6[v_8] = rand() % v_4 + v_6 + 1;
                    v_6 += v_4;
                }
            }
            g_0d58 = 4;
            sub_7_14bb(a_e, g_0d54[g_0cb6[g_0cb4]]);
            break;
        case 2:
            if (g_0cb4 == 0)
                g_0cb6[0] = *g_0d54;
            g_0d58 = g_0cb6[0];
            sub_7_14bb(a_e, g_0d54[g_0cb4 + 1]);
            break;
        default:
            return 0;
        }
        for (v_8 = 0; v_8 < g_0d58; v_8++)
            SendDlgItemMessage(a_e, 0x418, 0x403, 0, 0);
        SendDlgItemMessage(a_e, 0x418, 0x40e, g_0cb4, 0);
        sub_2_1eae(a_e);
        return 1;
    case 43:
        if (a_a == 0x418) {
            sub_3_10d0(a_6, g_0d54);
            return 1;
        } else
            break;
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
            sub_3_105e(a_e, g_0d54);
            return 1;
        case 2:
            switch (g_0cb0) {
            case 0:
                g_0d5a = (int)SendDlgItemMessage(a_e, 0x418, 0x407, 0, 0) + 1;
                break;
            case 1:
                g_0d5a = g_0cb6[g_0cb4];
                break;
            case 2:
                g_0d5a = g_0cb4 + 1;
                break;
            }
            g_0d5a = g_0d54[g_0d5a];
            g_0d5a = sub_7_134f(g_0d5a);
            EndDialog(a_e, -1);
            return 1;
        case 0x418:
            if (g_0cb0 == 0) {
                switch (HIWORD(a_6)) {
                case 1:
                    v_8 = (int)SendDlgItemMessage(a_e, 0x418, 0x407, 0, 0);
                    sub_7_14bb(a_e, g_0d54[v_8 + 1]);
                    break;
                case 2:
                    sub_3_105e(a_e, g_0d54);
                    return 1;
                default:
                    return 0;
                }
            } else {
                switch (HIWORD(a_6)) {
                case 1:
                case 2:
                    SendDlgItemMessage(a_e, 0x418, 0x40e, g_0cb4, 0);
                    return 1;
                default:
                    return 0;
                }
            }
            break;
        }
        break;
    case 2:
        GlobalUnlock(g_0d52);
        FreeResource(g_0d52);
        sub_7_1426(a_e);
        return 1;
    }
    return 0;
}
