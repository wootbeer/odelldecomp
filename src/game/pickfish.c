#include "odell.h"


/* 3:0cdc */
BOOL DlgPickAFish(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    i16 part;
    i16 first;
    i16 i;
    char *titles[3] = { "Pick a Fish", "Challenge Fish List", "Tournament Fish List" };
    /* the compiler's temporary for a switch is at switch_temp_a */

    switch (msg) {
    case WM_INITDIALOG:
        g_pickNames = GuideFish_Open(dlg);
        SetWindowText(dlg, titles[g_gameKind]);
        if (g_gameKind == GAME_PRACTICE)
            g_pickListRes = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(RC_PLAYABLE),
                RT_RCDATA));
        else
            g_pickListRes = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(RC_TOURNAMENT),
                RT_RCDATA));
        g_pickList = LockResource(g_pickListRes);
        switch (g_gameKind) {
        case GAME_PRACTICE:
            g_pickCount = *g_pickList;
            GuideFish_Pick(dlg, g_pickList[1]);
            break;
        case GAME_CHALLENGE:
            if (g_fishNumber == 0) {
                part = *g_pickList + 4 - 1 >> 2;
                first = 0;
                for (i = 0; i < 4; i++) {
                    if (first + part > *g_pickList)
                        part = *g_pickList - first;
                    g_challengeFish[i] = rand() % part + first + 1;
                    first += part;
                }
            }
            g_pickCount = 4;
            GuideFish_Pick(dlg, g_pickList[g_challengeFish[g_fishNumber]]);
            break;
        case GAME_TOURNAMENT:
            if (g_fishNumber == 0)
                g_challengeFish[0] = *g_pickList;
            g_pickCount = g_challengeFish[0];
            GuideFish_Pick(dlg, g_pickList[g_fishNumber + 1]);
            break;
        default:
            return 0;
        }
        for (i = 0; i < g_pickCount; i++)
            SendDlgItemMessage(dlg, ID_PICK_LIST, CB_ADDSTRING, 0, 0);
        SendDlgItemMessage(dlg, ID_PICK_LIST, CB_SETCURSEL, g_fishNumber, 0);
        Dlg_Centre(dlg);
        return 1;
    case WM_DRAWITEM:
        if (wParam == ID_PICK_LIST) {
            PickFish_DrawItem((DRAWITEMSTRUCT *)lParam, g_pickList);
            return 1;
        } else
            break;
    case WM_CTLCOLOR:
        return GuideFish_Colours(wParam, lParam);
    case WM_KILLFOCUS:
        Music_Stop();
        break;
    case WM_TIMER:
        return GuideFish_Timer(dlg, wParam);
    case WM_PAINT:
        GuideFish_Paint(dlg);
        break;
    case WM_COMMAND:
        switch (wParam) {
        case IDOK:
            PickFish_Done(dlg, g_pickList);
            return 1;
        case IDCANCEL:
            switch (g_gameKind) {
            case GAME_PRACTICE:
                g_pickCancelled = (i16)SendDlgItemMessage(dlg, ID_PICK_LIST, CB_GETCURSEL, 0, 0) + 1;
                break;
            case GAME_CHALLENGE:
                g_pickCancelled = g_challengeFish[g_fishNumber];
                break;
            case GAME_TOURNAMENT:
                g_pickCancelled = g_fishNumber + 1;
                break;
            }
            g_pickCancelled = g_pickList[g_pickCancelled];
            g_pickCancelled = GuideFish_Species(g_pickCancelled);
            EndDialog(dlg, -1);
            return 1;
        case ID_PICK_LIST:
            if (g_gameKind == GAME_PRACTICE) {
                switch (HIWORD(lParam)) {
                case CBN_SELCHANGE:
                    i = (i16)SendDlgItemMessage(dlg, ID_PICK_LIST, CB_GETCURSEL, 0, 0);
                    GuideFish_Pick(dlg, g_pickList[i + 1]);
                    break;
                case CBN_DBLCLK:
                    PickFish_Done(dlg, g_pickList);
                    return 1;
                default:
                    return 0;
                }
            } else {
                switch (HIWORD(lParam)) {
                case CBN_SELCHANGE:
                case CBN_DBLCLK:
                    SendDlgItemMessage(dlg, ID_PICK_LIST, CB_SETCURSEL, g_fishNumber, 0);
                    return 1;
                default:
                    return 0;
                }
            }
            break;
        }
        break;
    case WM_DESTROY:
        GlobalUnlock(g_pickListRes);
        FreeResource(g_pickListRes);
        GuideFish_Close(dlg);
        return 1;
    }
    return 0;
}

/* 3:105e */
void PickFish_Done(i16 dlg, u16 *list)
{
    i16 pick;

    switch (g_gameKind) {
    case GAME_PRACTICE:
        pick = (i16)SendDlgItemMessage(dlg, ID_PICK_LIST, CB_GETCURSEL, 0, 0) + 1;
        break;
    case GAME_CHALLENGE:
        pick = g_challengeFish[g_fishNumber];
        break;
    case GAME_TOURNAMENT:
        pick = g_fishNumber + 1;
        break;
    }
    pick = list[pick];
    pick = GuideFish_Species(pick);
    EndDialog(dlg, pick);
}

/* 3:10d0 */
void PickFish_DrawItem(DRAWITEMSTRUCT *item, u16 *list)
{
    i16 brush;
    i32 oldText;
    i32 oldBack;
    i32 back;
    i16 grey;
    char name[36];

    oldText = GetTextColor(item->hDC);
    back = GetBkColor(item->hDC);
    oldBack = back;
    if (item->itemState & ODS_SELECTED) {
        SetTextColor(item->hDC, GetSysColor(COLOR_HIGHLIGHTTEXT));
        back = GetSysColor(COLOR_HIGHLIGHT);
        SetBkColor(item->hDC, back);
    }
    brush = CreateSolidBrush(back);
    FillRect(item->hDC, &item->rcItem, brush);
    DeleteObject(brush);
    switch (g_gameKind) {
    case GAME_PRACTICE:
        LoadString(g_pickNames, list[item->itemID + 1] + STR_GUIDE_NAME, name, 35);
        break;
    case GAME_CHALLENGE:
        LoadString(g_pickNames, list[g_challengeFish[item->itemID]] + STR_GUIDE_NAME, name, 35);
        break;
    case GAME_TOURNAMENT:
        LoadString(g_pickNames, list[item->itemID + 1] + STR_GUIDE_NAME, name, 35);
        break;
    default:
        name[0] = 0;
        break;
    }
    grey = 0;
    if (g_gameKind != GAME_PRACTICE)
        grey = item->itemID != g_fishNumber;
    if (grey != 0)
        SetTextColor(item->hDC, GetSysColor(COLOR_GRAYTEXT));
    DrawText(item->hDC, name, lstrlen(name), &item->rcItem, 0);
    SetTextColor(item->hDC, oldText);
    SetBkColor(item->hDC, oldBack);
}
