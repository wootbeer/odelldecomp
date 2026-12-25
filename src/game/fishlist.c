#include "odell.h"

/* 3:093e */
BOOL DlgPickRulerList(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    /* the compiler's temporary for a switch is at switch_temp_4 */

    switch (msg) {
    case WM_INITDIALOG:
        Dlg_Centre(dlg);
        return 1;
    case WM_COMMAND:
        switch (wParam) {
        case ID_LIST_CHALLENGE:
            EndDialog(dlg, 0);
            break;
        case ID_LIST_TOURNAMENT:
            EndDialog(dlg, 1);
            break;
        case ID_LIST_CREATE:
            EndDialog(dlg, 2);
            break;
        case IDCANCEL:
            EndDialog(dlg, -1);
            break;
        default:
            break;
        }
        return 1;
    }
    return 0;
}

/* 3:09c7 */
void Rulers_DrawList(i16 dc, i16 list, RECT *rect)
{
    i32 oldColour;
    i16 y;
    i16 i = 0;
    i16 perRank;
    RECT box;
    i16 any = 0;
    i16 oldMode;
    char digits[10];
    char *entry;
    char pad_26[1];           /* not used */
    TEXTMETRIC tm;
    char text[100];
    char *titles[3] = { "Challenge", "Tournament", "Create-A-Fish" };


    if (g_gameKind == GAME_CHALLENGE)
        perRank = 500;
    else if (g_gameKind == GAME_TOURNAMENT)
        perRank = 2000;
    else
        perRank = 5000;
    if (Rulers_Load() != 0) {
        GetTextMetrics(dc, &tm);
        oldMode = GetBkMode(dc);
        SetBkMode(dc, 1);
        oldColour = GetTextColor(dc);
        SetTextColor(dc, PALETTEINDEX(226));
        lstrcpy(text, titles[list]);
        lstrcat(text, " Reef Rulers");
        DrawText(dc, text, lstrlen(text), rect, DT_NOPREFIX | DT_EXTERNALLEADING | DT_NOCLIP | DT_WORDBREAK |
            DT_CENTER);
        y = rect->top + 40;
        entry = Rulers_GetList(list);
        for (; i < 10; i++) {
            lstrcpy(text, entry);
            TextOut(dc, rect->left, y, text, lstrlen(text));
            entry = entry + 16;
            if (text[0] != 0) {
                lstrcpy(text, "9999999");
                SetRect(&box, rect->left + 225, y, rect->left + (i16)GetTextExtent(dc, text, lstrlen(text)) + 225,
                    rect->bottom);
                any = 1;
                lstrcpy(text, ltoa(*(i32 *)entry, digits, 10));
                DrawText(dc, text, lstrlen(text), &box, DT_NOPREFIX | DT_EXTERNALLEADING | DT_NOCLIP | DT_WORDBREAK |
                    DT_RIGHT);
                LoadString(g_instance, Rulers_Rank(*(i32 *)entry, perRank) + STR_RANKS, text, 20);
                TextOut(dc, rect->left + 350, y, text, lstrlen(text));
            }
            y += tm.tmExternalLeading + tm.tmHeight;
            entry = entry + 4;
        }
        if (any == 0) {
            SetRect(&box, rect->left, (rect->bottom - rect->top) / 2, rect->right, rect->bottom);
            lstrcpy(text, "There are currently no Reef Rulers.");
            DrawText(dc, text, lstrlen(text), &box, DT_EXTERNALLEADING | DT_NOCLIP | DT_WORDBREAK | DT_CENTER);
        }
        SetTextColor(dc, oldColour);
        SetBkMode(dc, oldMode);
        Rulers_Unload();
    }
}

/* 3:0c88 */
i16 Rulers_Rank(i32 score, i16 perRank)
{
    i16 rank;

    rank = 1;
    while ((i32)perRank * ((i32)(rank * rank)) < score)
        rank++;
    rank = 11 - rank;
    if (rank < 1)
        rank = 1;
    return rank - 1;
}
