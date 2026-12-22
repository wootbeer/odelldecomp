#include "ODELL.H"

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
