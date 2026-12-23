#include "odell.h"

/* 7:0e60 */
i16 Mouse_Button(i16 hwnd, i16 msg, i32 lParam, i16 buttons)
{
    POINT at;
    i16 result;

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
i16 Info_HideOutside(i16 hwnd)
{
    POINT mouse;
    RECT rect;
    i16 top;

    GetCursorPos(&mouse);
    GetWindowRect(hwnd, &rect);
    top = rect.top + GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15);
    if (PtInRect(&rect, mouse) == 0 || mouse.y < top || mouse.y - top > 320)
        Info_Hide(hwnd);
    return 1;
}

/* 7:0fab */
i16 Key_Down(i32 lParam, i16 key)
{
    char *labels[2] = { "Info", "Continue" };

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
i16 Cursor_Set(i32 lParam, i16 buttons)
{
    POINT at;
    i16 slot;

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
void Mouse_ToWindow(i16 hwnd, void *at)
{
    RECT rect;

    GetWindowRect(hwnd, &rect);
    *(i16 *)at -= rect.left;
    *(i16 *)((char *)at + 2) -= rect.top + GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15);
}

/* 7:115e */
void Mouse_ToReef(void *at)
{
    *(i16 *)at = *(i16 *)at + ((u16)g_fish->screen % 3 << 9);
    *(i16 *)((char *)at + 2) = *(i16 *)((char *)at + 2) + (u16)g_fish->screen / 3 * 320;
}
