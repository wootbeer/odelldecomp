#include "odell.h"

/* 3:093e */
BOOL DlgPickRulerList(HWND a_e, UINT a_c, WPARAM a_a, LPARAM a_6)
{
    /* the compiler's temporary for a switch is at switch_temp_4 */

    switch (a_c) {
    case 272:
        sub_2_1eae(a_e);
        return 1;
    case 273:
        switch (a_a) {
        case 0x3f5:
            EndDialog(a_e, 0);
            break;
        case 0x3f6:
            EndDialog(a_e, 1);
            break;
        case 0x3f7:
            EndDialog(a_e, 2);
            break;
        case 2:
            EndDialog(a_e, -1);
            break;
        default:
            break;
        }
        return 1;
    }
    return 0;
}

/* 3:09c7 */
void sub_3_09c7(i16 a_6, i16 a_8, RECT *a_a)
{
    i32 v_6;
    i16 v_8;
    i16 v_a = 0;
    i16 v_c;
    RECT v_14;
    i16 v_16 = 0;
    i16 v_18;
    char v_22[10];
    char *v_26;
    char pad_26[1];           /* not used */
    TEXTMETRIC v_46;
    char v_aa[100];
    char *v_b6[3] = { "Challenge", "Tournament", "Create-A-Fish" };


    if (g_0cb0 == 1)
        v_c = 500;
    else if (g_0cb0 == 2)
        v_c = 0x7d0;
    else
        v_c = 0x1388;
    if (sub_3_025c() != 0) {
        GetTextMetrics(a_6, &v_46);
        v_18 = GetBkMode(a_6);
        SetBkMode(a_6, 1);
        v_6 = GetTextColor(a_6);
        SetTextColor(a_6, 0x10000e2);
        lstrcpy(v_aa, v_b6[a_8]);
        lstrcat(v_aa, " Reef Rulers");
        DrawText(a_6, v_aa, lstrlen(v_aa), a_a, 0xb11);
        v_8 = a_a->top + 40;
        v_26 = sub_3_060a(a_8);
        for (; v_a < 10; v_a++) {
            lstrcpy(v_aa, v_26);
            TextOut(a_6, a_a->left, v_8, v_aa, lstrlen(v_aa));
            v_26 = v_26 + 16;
            if (v_aa[0] != 0) {
                lstrcpy(v_aa, "9999999");
                SetRect(&v_14, a_a->left + 225, v_8, a_a->left + (i16)GetTextExtent(a_6, v_aa, lstrlen(v_aa)) + 225, a_a->bottom);
                v_16 = 1;
                lstrcpy(v_aa, ltoa(*(i32 *)v_26, v_22, 10));
                DrawText(a_6, v_aa, lstrlen(v_aa), &v_14, 0xb12);
                LoadString(g_0d06, sub_3_0c88(*(i32 *)v_26, v_c) + 0x56f, v_aa, 20);
                TextOut(a_6, a_a->left + 350, v_8, v_aa, lstrlen(v_aa));
            }
            v_8 += v_46.tmExternalLeading + v_46.tmHeight;
            v_26 = v_26 + 4;
        }
        if (v_16 == 0) {
            SetRect(&v_14, a_a->left, (a_a->bottom - a_a->top) / 2, a_a->right, a_a->bottom);
            lstrcpy(v_aa, "There are currently no Reef Rulers.");
            DrawText(a_6, v_aa, lstrlen(v_aa), &v_14, 785);
        }
        SetTextColor(a_6, v_6);
        SetBkMode(a_6, v_18);
        sub_3_0315();
    }
}

/* 3:0c88 */
i16 sub_3_0c88(i32 a_6, i16 a_a)
{
    i16 v_4;

    v_4 = 1;
    while ((i32)a_a * ((i32)(v_4 * v_4)) < a_6)
        v_4++;
    v_4 = 11 - v_4;
    if (v_4 < 1)
        v_4 = 1;
    return v_4 - 1;
}
