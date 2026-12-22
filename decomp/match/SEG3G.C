#include "ODELL.H"

/* 3:105e */
void far sub_3_105e(int a_6, void far *a_8)
{
    int v_4;

    switch (g_0cb0) {
    case 0:
        v_4 = (int)SendDlgItemMessage(a_6, 0x418, 0x407, 0, 0) + 1;
        break;
    case 1:
        v_4 = g_0cb6[g_0cb4];
        break;
    case 2:
        v_4 = g_0cb4 + 1;
        break;
    }
    v_4 = *(int far *)((char far *)a_8 + v_4 * 2);
    v_4 = sub_7_134f(v_4);
    EndDialog(a_6, v_4);
}

/* 3:10d0 */
void far sub_3_10d0(DRAWITEMSTRUCT far *a_6, unsigned far *a_a)
{
    int v_4;
    long v_8;
    long v_c;
    long v_10;
    int v_12;
    char v_30[30];

    v_8 = GetTextColor(a_6->hDC);
    v_10 = GetBkColor(a_6->hDC);
    v_c = v_10;
    if (a_6->itemState & 1) {
        SetTextColor(a_6->hDC, GetSysColor(14));
        v_10 = GetSysColor(13);
        SetBkColor(a_6->hDC, v_10);
    }
    v_4 = CreateSolidBrush(v_10);
    FillRect(a_6->hDC, &a_6->rcItem, v_4);
    DeleteObject(v_4);
    switch (g_0cb0) {
    case 0:
        LoadString(g_0d5c, a_a[a_6->itemID + 1] + 64, &v_30, 35);
        break;
    case 1:
        LoadString(g_0d5c, a_a[g_0cb6[a_6->itemID]] + 64, &v_30, 35);
        break;
    case 2:
        LoadString(g_0d5c, a_a[a_6->itemID + 1] + 64, &v_30, 35);
        break;
    default:
        v_30[0] = 0;
        break;
    }
    v_12 = 0;
    if (g_0cb0 != 0)
        v_12 = a_6->itemID != g_0cb4;
    if (v_12 != 0)
        SetTextColor(a_6->hDC, GetSysColor(17));
    DrawText(a_6->hDC, &v_30, lstrlen(&v_30), &a_6->rcItem, 0);
    SetTextColor(a_6->hDC, v_8);
    SetBkColor(a_6->hDC, v_c);
}
