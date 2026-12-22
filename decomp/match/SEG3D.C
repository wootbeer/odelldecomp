#include "ODELL.H"

/* 3:093e */
int FAR PASCAL DlgPickRulerList(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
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
void far sub_3_09c7(int a_6, int a_8, RECT far *a_a)
{
    long v_6;
    int v_8;
    int v_a = 0;
    int v_c;
    RECT v_14;
    int v_16 = 0;
    int v_18;
    char v_22[10];
    char far *v_26;
    char pad_26[1];           /* not used */
    TEXTMETRIC v_46;
    char v_aa[100];
    char far *v_b6[3] = { "Challenge", "Tournament", "Create-A-Fish" };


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
        lstrcpy(&v_aa, v_b6[a_8]);
        lstrcat(&v_aa, " Reef Rulers");
        DrawText(a_6, &v_aa, lstrlen(&v_aa), a_a, 0xb11);
        v_8 = a_a->top + 40;
        v_26 = sub_3_060a(a_8);
        for (; v_a < 10; v_a++) {
            lstrcpy(&v_aa, v_26);
            TextOut(a_6, a_a->left, v_8, &v_aa, lstrlen(&v_aa));
            v_26 = v_26 + 16;
            if (v_aa[0] != 0) {
                lstrcpy(&v_aa, "9999999");
                SetRect(&v_14, a_a->left + 225, v_8, a_a->left + (int)GetTextExtent(a_6, &v_aa, lstrlen(&v_aa)) + 225, a_a->bottom);
                v_16 = 1;
                lstrcpy(&v_aa, ltoa(*(long far *)v_26, &v_22, 10));
                DrawText(a_6, &v_aa, lstrlen(&v_aa), &v_14, 0xb12);
                LoadString(g_0d06, sub_3_0c88(*(long far *)v_26, v_c) + 0x56f, &v_aa, 20);
                TextOut(a_6, a_a->left + 350, v_8, &v_aa, lstrlen(&v_aa));
            }
            v_8 += v_46.tmExternalLeading + v_46.tmHeight;
            v_26 = v_26 + 4;
        }
        if (v_16 == 0) {
            SetRect(&v_14, a_a->left, (a_a->bottom - a_a->top) / 2, a_a->right, a_a->bottom);
            lstrcpy(&v_aa, "There are currently no Reef Rulers.");
            DrawText(a_6, &v_aa, lstrlen(&v_aa), &v_14, 785);
        }
        SetTextColor(a_6, v_6);
        SetBkMode(a_6, v_18);
        sub_3_0315();
    }
}

/* 3:0c88 */
int far sub_3_0c88(long a_6, int a_a)
{
    int v_4;

    v_4 = 1;
    while ((long)a_a * ((long)(v_4 * v_4)) < a_6)
        v_4++;
    v_4 = 11 - v_4;
    if (v_4 < 1)
        v_4 = 1;
    return v_4 - 1;
}
