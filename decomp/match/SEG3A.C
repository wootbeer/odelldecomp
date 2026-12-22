#include "ODELL.H"

int g_0d3a;

/* 3:0000 */
int FAR PASCAL DlgReefRulers(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    int v_4;
    long v_8;
    /* the compiler's temporary for a switch is at switch_temp_a */

    switch (a_c) {
    case 272:
        SendDlgItemMessage(a_e, 0x3ed, 0x401, 1, 0);
        g_0d3a = -1;
        sub_2_1eae(a_e);
        if (sub_3_025c() != 0) {
            sub_3_01fd(a_e, 0);
            return 1;
        } else
            break;
    case 273:
        switch (a_a) {
        case 1:
            sub_3_03b1(a_e, g_0d3a);
            sub_3_0597();
        case 2:
            sub_3_0315();
            EndDialog(a_e, 1);
            break;
        case 0x3ed:
            sub_3_01fd(a_e, 0);
            break;
        case 0x3eb:
            sub_3_01fd(a_e, 1);
            break;
        case 0x3ec:
            sub_3_01fd(a_e, 2);
            break;
        case 0x3f1:
            v_4 = (int)SendDlgItemMessage(a_e, 0x3ee, 0x409, 0, 0);
            if (v_4 >= 0) {
                SendDlgItemMessage(a_e, 0x3ee, 0x403, v_4, 0);
                v_4 = (v_4 != 0) * (v_4 - 1);
                sub_3_0191(a_e, v_4);
            }
            InvalidateRect(g_hwnd, NULL, 0);
            break;
        case 0x3f0:
            sub_3_02e7();
            v_8 = SendDlgItemMessage(a_e, 0x3ee, 0x409, 0, 0) + 1;
            while (v_8 != -1)
                v_8 = SendDlgItemMessage(a_e, 0x3ee, 0x403, (int)v_8 - 1, 0);
            break;
        default:
            break;
        }
    }
    return 0;
}

/* 3:0191 */
void far sub_3_0191(int a_6, int a_8)
{
    int v_4;
    int v_6;

    v_4 = (int)SendDlgItemMessage(a_6, 0x3ee, 0x40c, 0, 0);
    if (v_4 != 0) {
        SendDlgItemMessage(a_6, 0x3ee, 0x407, a_8, 0);
        v_6 = GetDlgItem(a_6, 0x3f1);
        EnableWindow(v_6, 1);
    } else {
        v_6 = GetDlgItem(a_6, 0x3f1);
        EnableWindow(v_6, 0);
    }
}

/* 3:01fd */
void far sub_3_01fd(int a_6, int a_8)
{
    if (a_8 != g_0d3a) {
        if (g_0d3a >= 0)
            sub_3_03b1(a_6, g_0d3a);
        SendDlgItemMessage(a_6, 0x3ee, 0x405, 0, 0);
        g_0d3a = a_8;
        sub_3_0342(a_6, g_0d3a);
        sub_3_0191(a_6, 0);
    }
}
