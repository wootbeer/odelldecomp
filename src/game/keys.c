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
    case MODE_TITLE:
    case MODE_RULERS:
        if (msg == WM_LBUTTONDOWN || msg == WM_MBUTTONDOWN || msg == WM_RBUTTONDOWN) {
            Game_New(hwnd, CMD_NEW);
            result = 0;
        }
        break;
    case MODE_PLAYING:
    case MODE_PAUSED:
        if (msg == WM_LBUTTONDOWN || msg == WM_MBUTTONDOWN || msg == WM_RBUTTONDOWN)
            Stage_Click(&at);
        break;
    case MODE_INFO:
        if ((msg == WM_LBUTTONUP || msg == WM_MBUTTONUP || msg == WM_RBUTTONUP) &&
            !(buttons & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON))) {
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
    top = rect.top + GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYBORDER) + GetSystemMetrics(SM_CYMENU);
    if (reef_wide) {
        mouse.x -= rect.left;
        mouse.y -= top;
        if (!Reef_Over(mouse))
            Info_Hide(hwnd);
        return 1;
    }
    if (PtInRect(&rect, mouse) == 0 || mouse.y < top || mouse.y - top > SCREEN_H)
        Info_Hide(hwnd);
    return 1;
}

/* 7:0fab */
i16 Key_Down(i32 lParam, i16 key)
{
    char *labels[2] = { "Info", "Continue" };

    switch (key) {
    case VK_ESCAPE:
        if (g_mode == MODE_PLAYING) {
            g_mode = MODE_PAUSED;
            SetWindowText(g_infoButton, labels[1]);
        } else if (g_mode == MODE_PAUSED) {
            g_mode = MODE_PLAYING;
            SetWindowText(g_infoButton, labels[0]);
        }
        return 0;
    case VK_SPACE:
        if (g_mode == MODE_PLAYING) {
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
    case MODE_PAUSED:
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
    case MODE_INFO:
        SetCursor(0);
        return 0;
    case MODE_PLAYING:
        if (g_fish->state & STATE_HIDDEN) {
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
void Mouse_ToWindow(i16 hwnd, POINT *at)
{
    RECT rect;

    GetWindowRect(hwnd, &rect);
    at->x -= rect.left;
    at->y -= rect.top + GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYBORDER) + GetSystemMetrics(SM_CYMENU);
}

/* 7:115e */
void Mouse_ToReef(POINT *at)
{
    at->x = at->x + ((u16)g_fish->screen % 3 << 9);
    at->y = at->y + (u16)g_fish->screen / 3 * SCREEN_H;
}
