#include "ODELL.H"

/* 3:0742 */
int far Rulers_AddScore(int inst, int hwnd, int list, DWORD score, int how)
{
    int ok;
    FARPROC proc;

    ok = 0;
    if (Rulers_Load() == 0)
        return 0;
    if (Rulers_IsHighScore(score, list) != 0) {
        if (g_gameKind == GAME_TOURNAMENT && how != END_CLOSED && how != END_WON) {
            proc = MakeProcInstance((FARPROC)DlgCongratulations, inst);
            ok = DialogBox(inst, MAKEINTRESOURCE(DLG_CONGRATULATIONS), hwnd, proc);
            FreeProcInstance(proc);
        } else
            ok = 1;
        if (ok != 0) {
            proc = MakeProcInstance((FARPROC)DlgEnterName, inst);
            ok = DialogBox(inst, MAKEINTRESOURCE(DLG_ENTER_NAME), hwnd, proc);
            FreeProcInstance(proc);
            if (ok != 0)
                Rulers_SaveScore(score, list, g_rulerName);
            Rulers_Unload();
            return 1;
        } else {
            Rulers_Unload();
            return 0;
        }
    }
    Rulers_Unload();
    return 0;
}

/* 3:082f */
int FAR PASCAL DlgCongratulations(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    switch (msg) {
    case WM_INITDIALOG:
        Dlg_Centre(dlg);
        return 0;
    case WM_COMMAND:
        switch (wParam) {
        case ID_CONTINUE_ON:
            EndDialog(dlg, 0);
            break;
        case ID_ADD_NAME:
            EndDialog(dlg, 1);
            break;
        default:
            break;
        }
    }
    return 0;
}

/* 3:0881 */
int FAR PASCAL DlgEnterName(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    int len;
    int edit;

    switch (msg) {
    case WM_INITDIALOG:
        edit = GetDlgItem(dlg, ID_RULER_NAME);
        SetFocus(edit);
        SendDlgItemMessage(dlg, ID_RULER_NAME, EM_LIMITTEXT, RULER_NAME - 1, 0);
        Dlg_Centre(dlg);
        return 0;
    case WM_COMMAND:
        switch (wParam) {
        case IDOK:
            *(int far *)g_rulerName = RULER_NAME - 1;
            len = (int)SendDlgItemMessage(dlg, ID_RULER_NAME, EM_GETLINE, 0, g_rulerName);
            if (len == 0)
                lstrcpy(g_rulerName, "Unknown Fish");
            else
                g_rulerName[len] = 0;
            EndDialog(dlg, 1);
            return 0;
        case IDCANCEL:
            EndDialog(dlg, 0);
        }
        break;
    }
    return 0;
}
