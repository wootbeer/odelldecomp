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
        if (g_gameKind == 2 && how != 3 && how != 4) {
            proc = MakeProcInstance((FARPROC)DlgCongratulations, inst);
            ok = DialogBox(inst, MAKEINTRESOURCE(111), hwnd, proc);
            FreeProcInstance(proc);
        } else
            ok = 1;
        if (ok != 0) {
            proc = MakeProcInstance((FARPROC)DlgEnterName, inst);
            ok = DialogBox(inst, MAKEINTRESOURCE(109), hwnd, proc);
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
    case 272:
        Dlg_Centre(dlg);
        return 0;
    case 273:
        switch (wParam) {
        case 0x405:
            EndDialog(dlg, 0);
            break;
        case 0x404:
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
    case 272:
        edit = GetDlgItem(dlg, 0x3f2);
        SetFocus(edit);
        SendDlgItemMessage(dlg, 0x3f2, 0x415, 15, 0);
        Dlg_Centre(dlg);
        return 0;
    case 273:
        switch (wParam) {
        case 1:
            *(int far *)g_rulerName = 15;
            len = (int)SendDlgItemMessage(dlg, 0x3f2, 0x414, 0, g_rulerName);
            if (len == 0)
                lstrcpy(g_rulerName, "Unknown Fish");
            else
                g_rulerName[len] = 0;
            EndDialog(dlg, 1);
            return 0;
        case 2:
            EndDialog(dlg, 0);
        }
        break;
    }
    return 0;
}
