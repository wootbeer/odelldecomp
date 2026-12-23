#include "ODELL.H"

/* 7:0e60 */
int far Mouse_Button(int hwnd, int msg, long lParam, int buttons)
{
    POINT at;
    int result;

    result = 1;
    at.x = LOWORD(lParam);
    at.y = HIWORD(lParam);
    switch (g_mode) {
    case 0:
    case 1:
        if (msg == 513 || msg == 519 || msg == 516) {
            Game_New(hwnd, 108);
            result = 0;
        }
        break;
    case 2:
    case 3:
        if (msg == 513 || msg == 519 || msg == 516)
            Stage_Click(&at);
        break;
    case 4:
        if ((msg == 514 || msg == 520 || msg == 517) && !(buttons & 19)) {
            Info_Hide(hwnd);
            SetCursor(g_cursor);
        }
        break;
    default:
        break;
    }
    return result;
}

/* 7:0f2b */
int far Info_HideOutside(int hwnd)
{
    POINT mouse;
    RECT rect;
    int top;

    GetCursorPos(&mouse);
    GetWindowRect(hwnd, &rect);
    top = rect.top + GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15);
    if (PtInRect(&rect, mouse) == 0 || mouse.y < top || mouse.y - top > 320)
        Info_Hide(hwnd);
    return 1;
}

/* 7:0fab */
int far Key_Down(long lParam, int key)
{
    char far *labels[2] = { "Info", "Continue" };

    switch (key) {
    case 27:
        if (g_mode == 2) {
            g_mode = 3;
            SetWindowText(g_infoButton, labels[1]);
        } else if (g_mode == 3) {
            g_mode = 2;
            SetWindowText(g_infoButton, labels[0]);
        }
        return 0;
    case 32:
        if (g_mode == 2) {
            Player_UseSpecial();
            return 0;
        }
        return 0;
    default:
        break;
    }
    return 1;
}

/* 7:102b */
int far Cursor_Set(long lParam, int buttons)
{
    POINT at;
    int slot;

    switch (g_mode) {
    case 3:
        at.x = LOWORD(lParam);
        at.y = HIWORD(lParam);
        if (Stage_SlotAt(&at) >= 0) {
            SetCursor(g_cursorInfo);
            g_cursor = g_cursorInfo;
        } else if (Painted_At(&at) >= 0) {
            SetCursor(g_cursorInfo);
            g_cursor = g_cursorInfo;
        } else if (Sponge_At(&at, &slot) != 0) {
            SetCursor(g_cursorInfo);
            g_cursor = g_cursorInfo;
        } else {
            SetCursor(g_cursorArrow);
            g_cursor = g_cursorArrow;
        }
        return 0;
    case 4:
        SetCursor(0);
        return 0;
    case 2:
        if (g_fish->state & 256) {
            SetCursor(g_cursorHidden);
            g_cursor = g_cursorHidden;
        } else {
            SetCursor(g_cursorPlay);
            g_cursor = g_cursorPlay;
        }
        return 0;
    }
    SetCursor(g_cursorArrow);
    return 1;
}

/* 7:110b */
void far Mouse_ToWindow(int hwnd, void far *at)
{
    RECT rect;

    GetWindowRect(hwnd, &rect);
    *(int far *)at -= rect.left;
    *(int far *)((char far *)at + 2) -= rect.top + GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15);
}

/* 7:115e */
void far Mouse_ToReef(void far *at)
{
    *(int far *)at = *(int far *)at + ((unsigned)g_fish->screen % 3 << 9);
    *(int far *)((char far *)at + 2) = *(int far *)((char far *)at + 2) + (unsigned)g_fish->screen / 3 * 320;
}
