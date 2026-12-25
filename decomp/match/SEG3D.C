#include "ODELL.H"

/* 3:093e */
int FAR PASCAL DlgPickRulerList(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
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
void far Rulers_DrawList(int dc, int list, RECT far *rect)
{
    long oldColour;
    int y;
    int i = 0;
    int perRank;
    RECT box;
    int any = 0;
    int oldMode;
    char digits[10];
    char far *entry;
    char pad_26[1];           /* not used */
    TEXTMETRIC tm;
    char text[100];
    char far *titles[3] = { "Challenge", "Tournament", "Create-A-Fish" };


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
        lstrcpy(&text, titles[list]);
        lstrcat(&text, " Reef Rulers");
        DrawText(dc, &text, lstrlen(&text), rect, DT_NOPREFIX | DT_EXTERNALLEADING | DT_NOCLIP | DT_WORDBREAK |
            DT_CENTER);
        y = rect->top + 40;
        entry = Rulers_GetList(list);
        for (; i < 10; i++) {
            lstrcpy(&text, entry);
            TextOut(dc, rect->left, y, &text, lstrlen(&text));
            entry = entry + 16;
            if (text[0] != 0) {
                lstrcpy(&text, "9999999");
                SetRect(&box, rect->left + 225, y, rect->left + (int)GetTextExtent(dc, &text, lstrlen(&text)) + 225,
                    rect->bottom);
                any = 1;
                lstrcpy(&text, ltoa(*(long far *)entry, &digits, 10));
                DrawText(dc, &text, lstrlen(&text), &box, DT_NOPREFIX | DT_EXTERNALLEADING | DT_NOCLIP |
                    DT_WORDBREAK |
                    DT_RIGHT);
                LoadString(g_instance, Rulers_Rank(*(long far *)entry, perRank) + STR_RANKS, &text, 20);
                TextOut(dc, rect->left + 350, y, &text, lstrlen(&text));
            }
            y += tm.tmExternalLeading + tm.tmHeight;
            entry = entry + 4;
        }
        if (any == 0) {
            SetRect(&box, rect->left, (rect->bottom - rect->top) / 2, rect->right, rect->bottom);
            lstrcpy(&text, "There are currently no Reef Rulers.");
            DrawText(dc, &text, lstrlen(&text), &box, DT_EXTERNALLEADING | DT_NOCLIP | DT_WORDBREAK | DT_CENTER);
        }
        SetTextColor(dc, oldColour);
        SetBkMode(dc, oldMode);
        Rulers_Unload();
    }
}

/* 3:0c88 */
int far Rulers_Rank(long score, int perRank)
{
    int rank;

    rank = 1;
    while ((long)perRank * ((long)(rank * rank)) < score)
        rank++;
    rank = 11 - rank;
    if (rank < 1)
        rank = 1;
    return rank - 1;
}
