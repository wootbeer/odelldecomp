#include "ODELL.H"

int g_rulerListShown;

/* 3:0000 */
int FAR PASCAL DlgReefRulers(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    int line;
    long left;
    /* the compiler's temporary for a switch is at switch_temp_a */

    switch (msg) {
    case WM_INITDIALOG:
        SendDlgItemMessage(dlg, ID_RULERS_CHALLENGE, BM_SETCHECK, 1, 0);
        g_rulerListShown = -1;
        Dlg_Centre(dlg);
        if (Rulers_Load() != 0) {
            Rulers_ShowList(dlg, 0);
            return 1;
        } else
            break;
    case WM_COMMAND:
        switch (wParam) {
        case IDOK:
            Rulers_ReadListbox(dlg, g_rulerListShown);
            Rulers_Save();
        case IDCANCEL:
            Rulers_Unload();
            EndDialog(dlg, 1);
            break;
        case ID_RULERS_CHALLENGE:
            Rulers_ShowList(dlg, 0);
            break;
        case ID_RULERS_TOURNAMENT:
            Rulers_ShowList(dlg, 1);
            break;
        case ID_RULERS_CREATE:
            Rulers_ShowList(dlg, 2);
            break;
        case ID_RULERS_DELETE:
            line = (int)SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_GETCURSEL, 0, 0);
            if (line >= 0) {
                SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_DELETESTRING, line, 0);
                line = (line != 0) * (line - 1);
                Rulers_SelectLine(dlg, line);
            }
            InvalidateRect(g_hwnd, NULL, 0);
            break;
        case ID_RULERS_CLEAR:
            Rulers_Clear();
            left = SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_GETCURSEL, 0, 0) + 1;
            while (left != -1)
                left = SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_DELETESTRING, (int)left - 1, 0);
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

    count = (int)SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_GETCOUNT, 0, 0);
    if (count != 0) {
        SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_SETCURSEL, line, 0);
        button = GetDlgItem(dlg, ID_RULERS_DELETE);
        EnableWindow(button, 1);
    } else {
        button = GetDlgItem(dlg, ID_RULERS_DELETE);
        EnableWindow(button, 0);
    }
}

/* 3:01fd */
void far Rulers_ShowList(int dlg, int list)
{
    if (list != g_rulerListShown) {
        if (g_rulerListShown >= 0)
            Rulers_ReadListbox(dlg, g_rulerListShown);
        SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_RESETCONTENT, 0, 0);
        g_rulerListShown = list;
        Rulers_FillListbox(dlg, g_rulerListShown);
        Rulers_SelectLine(dlg, 0);
    }
}
