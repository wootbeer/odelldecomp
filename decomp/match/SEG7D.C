#include "ODELL.H"

/* 7:0e60 */
int far sub_7_0e60(int a_6, int a_8, long a_a, int a_e)
{
    POINT v_6;
    int v_8;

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
int far sub_7_0f2b(int a_6)
{
    POINT v_6;
    RECT v_e;
    int v_10;

    GetCursorPos(&v_6);
    GetWindowRect(a_6, &v_e);
    v_10 = v_e.top + GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15);
    if (PtInRect(&v_e, v_6) == 0 || v_6.y < v_10 || v_6.y - v_10 > 320)
        sub_7_0cba(a_6);
    return 1;
}

/* 7:0fab */
int far Key_Down(long a_6, int a_a)
{
    RECT v_a = { -1, 0, -1, 0 };

    switch (a_a) {
    case 27:
        if (g_0cac == 2) {
            g_0cac = 3;
            SetWindowText(g_0dfe, *(long far *)&v_a.right);
        } else if (g_0cac == 3) {
            g_0cac = 2;
            SetWindowText(g_0dfe, *(long far *)&v_a.left);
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
int far Cursor_Set(long a_6, int a_a)
{
    POINT v_6;
    int v_8;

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
void far sub_7_110b(int a_6, void far *a_8)
{
    RECT v_a;

    GetWindowRect(a_6, &v_a);
    *(int far *)a_8 -= v_a.left;
    *(int far *)((char far *)a_8 + 2) -= v_a.top + GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15);
}

/* 7:115e */
void far sub_7_115e(void far *a_6)
{
    *(int far *)a_6 = *(int far *)a_6 + ((unsigned)g_fish->screen % 3 << 9);
    *(int far *)((char far *)a_6 + 2) = *(int far *)((char far *)a_6 + 2) + (unsigned)g_fish->screen / 3 * 320;
}
