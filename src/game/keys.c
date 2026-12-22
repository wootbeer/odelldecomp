#include "odell.h"

/* 7:0e60 */
i16 sub_7_0e60(i16 a_6, i16 a_8, i32 a_a, i16 a_e)
{
    POINT v_6;
    i16 v_8;

    v_8 = 1;
    v_6.x = LOWORD(a_a);
    v_6.y = HIWORD(a_a);
    switch (g_0cac) {
    case 0:
    case 1:
        if (a_8 == 513 || a_8 == 519 || a_8 == 516) {
            Game_New(a_6, 108);
            v_8 = 0;
        }
        break;
    case 2:
    case 3:
        if (a_8 == 513 || a_8 == 519 || a_8 == 516)
            sub_11_0012(&v_6);
        break;
    case 4:
        if ((a_8 == 514 || a_8 == 520 || a_8 == 517) && !(a_e & 19)) {
            sub_7_0cba(a_6);
            SetCursor(g_0c9a);
        }
        break;
    default:
        break;
    }
    return v_8;
}

/* 7:0f2b */
i16 sub_7_0f2b(i16 a_6)
{
    POINT v_6;
    RECT v_e;
    i16 v_10;

    GetCursorPos(&v_6);
    GetWindowRect(a_6, &v_e);
    v_10 = v_e.top + GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15);
    if (PtInRect(&v_e, v_6) == 0 || v_6.y < v_10 || v_6.y - v_10 > 320)
        sub_7_0cba(a_6);
    return 1;
}

/* 7:0fab */
i16 Key_Down(i32 a_6, i16 a_a)
{
    char *v_a[2] = { "Info", "Continue" };

    switch (a_a) {
    case 27:
        if (g_0cac == 2) {
            g_0cac = 3;
            SetWindowText(g_0dfe, v_a[1]);
        } else if (g_0cac == 3) {
            g_0cac = 2;
            SetWindowText(g_0dfe, v_a[0]);
        }
        return 0;
    case 32:
        if (g_0cac == 2) {
            sub_8_0544();
            return 0;
        }
        return 0;
    default:
        break;
    }
    return 1;
}

/* 7:102b */
i16 Cursor_Set(i32 a_6, i16 a_a)
{
    POINT v_6;
    i16 v_8;

    switch (g_0cac) {
    case 3:
        v_6.x = LOWORD(a_6);
        v_6.y = HIWORD(a_6);
        if (sub_7_0cea(&v_6) >= 0) {
            SetCursor(g_0c9e);
            g_0c9a = g_0c9e;
        } else if (sub_7_0d86(&v_6) >= 0) {
            SetCursor(g_0c9e);
            g_0c9a = g_0c9e;
        } else if (sub_11_1466(&v_6, &v_8) != 0) {
            SetCursor(g_0c9e);
            g_0c9a = g_0c9e;
        } else {
            SetCursor(g_0ca2);
            g_0c9a = g_0ca2;
        }
        return 0;
    case 4:
        SetCursor(0);
        return 0;
    case 2:
        if (g_fish->state & 256) {
            SetCursor(g_0ca0);
            g_0c9a = g_0ca0;
        } else {
            SetCursor(g_0c9c);
            g_0c9a = g_0c9c;
        }
        return 0;
    }
    SetCursor(g_0ca2);
    return 1;
}

/* 7:110b */
void sub_7_110b(i16 a_6, void *a_8)
{
    RECT v_a;

    GetWindowRect(a_6, &v_a);
    *(i16 *)a_8 -= v_a.left;
    *(i16 *)((char *)a_8 + 2) -= v_a.top + GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15);
}

/* 7:115e */
void sub_7_115e(void *a_6)
{
    *(i16 *)a_6 = *(i16 *)a_6 + ((u16)g_fish->screen % 3 << 9);
    *(i16 *)((char *)a_6 + 2) = *(i16 *)((char *)a_6 + 2) + (u16)g_fish->screen / 3 * 320;
}
