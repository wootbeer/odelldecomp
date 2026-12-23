#include "ODELL.H"

int g_rulerListShown;

/* 3:0000 */
int FAR PASCAL DlgReefRulers(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    int line;
    long left;
    /* the compiler's temporary for a switch is at switch_temp_a */

    switch (msg) {
    case 272:
        SendDlgItemMessage(dlg, 0x3ed, 0x401, 1, 0);
        g_rulerListShown = -1;
        Dlg_Centre(dlg);
        if (Rulers_Load() != 0) {
            Rulers_ShowList(dlg, 0);
            return 1;
        } else
            break;
    case 273:
        switch (wParam) {
        case 1:
            Rulers_ReadListbox(dlg, g_rulerListShown);
            Rulers_Save();
        case 2:
            Rulers_Unload();
            EndDialog(dlg, 1);
            break;
        case 0x3ed:
            Rulers_ShowList(dlg, 0);
            break;
        case 0x3eb:
            Rulers_ShowList(dlg, 1);
            break;
        case 0x3ec:
            Rulers_ShowList(dlg, 2);
            break;
        case 0x3f1:
            line = (int)SendDlgItemMessage(dlg, 0x3ee, 0x409, 0, 0);
            if (line >= 0) {
                SendDlgItemMessage(dlg, 0x3ee, 0x403, line, 0);
                line = (line != 0) * (line - 1);
                Rulers_SelectLine(dlg, line);
            }
            InvalidateRect(g_hwnd, NULL, 0);
            break;
        case 0x3f0:
            Rulers_Clear();
            left = SendDlgItemMessage(dlg, 0x3ee, 0x409, 0, 0) + 1;
            while (left != -1)
                left = SendDlgItemMessage(dlg, 0x3ee, 0x403, (int)left - 1, 0);
            break;
        default:
            break;
        }
    }
    return 0;
}

/* 3:0191 */
void far Rulers_SelectLine(int dlg, int line)
{
    int count;
    int button;

    count = (int)SendDlgItemMessage(dlg, 0x3ee, 0x40c, 0, 0);
    if (count != 0) {
        SendDlgItemMessage(dlg, 0x3ee, 0x407, line, 0);
        button = GetDlgItem(dlg, 0x3f1);
        EnableWindow(button, 1);
    } else {
        button = GetDlgItem(dlg, 0x3f1);
        EnableWindow(button, 0);
    }
}

/* 3:01fd */
void far Rulers_ShowList(int dlg, int list)
{
    if (list != g_rulerListShown) {
        if (g_rulerListShown >= 0)
            Rulers_ReadListbox(dlg, g_rulerListShown);
        SendDlgItemMessage(dlg, 0x3ee, 0x405, 0, 0);
        g_rulerListShown = list;
        Rulers_FillListbox(dlg, g_rulerListShown);
        Rulers_SelectLine(dlg, 0);
    }
}
