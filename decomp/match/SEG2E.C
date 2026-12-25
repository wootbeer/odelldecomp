#include "ODELL.H"

Image far *g_aboutImage;
Dib far *g_aboutDib;
int g_aboutFirstLine;
int g_aboutEndLine;
RECT g_aboutRect;
unsigned g_aboutBrush;
unsigned g_introText;
int g_helpText[4];
int g_helpPage;
int g_helpPages;
int g_helpTitle;
Image far *g_splashImage;
Dib far *g_splashDib;
unsigned g_splashBrush;

/* 2:160e */
void far Help_Command(int hwnd, int command)
{
    FARPROC proc;

    switch (command) {
    case CMD_INTRODUCTION:
        proc = MakeProcInstance((FARPROC)DlgIntroduction, g_instance);
        DialogBox(g_instance, MAKEINTRESOURCE(DLG_INTRODUCTION), hwnd, proc);
        FreeProcInstance(proc);
        return;
    case CMD_INSTRUCTIONS:
        proc = MakeProcInstance((FARPROC)DlgHelp, g_instance);
        DialogBoxParam(g_instance, MAKEINTRESOURCE(DLG_HELP), hwnd, proc, 0);
        FreeProcInstance(proc);
        break;
    case CMD_ABOUT:
        proc = MakeProcInstance((FARPROC)DlgAbout, g_instance);
        DialogBox(g_instance, MAKEINTRESOURCE(DLG_ABOUT), hwnd, proc);
        FreeProcInstance(proc);
        break;
    }
}

/* 2:16b1 */
int FAR PASCAL DlgAbout(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    int dc;
    long units;
    unsigned unitX;
    unsigned unitY;
    unsigned i;
    /* the compiler's temporary for a switch is at switch_temp_10 */

    unitX = (int)GetDialogBaseUnits();
    unitY = HIWORD(GetDialogBaseUnits());
    switch (msg) {
    case WM_INITDIALOG:
        g_aboutBrush = CreateSolidBrush(RGB(255, 255, 255));
        g_aboutDib = Dib_Create(250, 75);
        g_aboutImage = Res_Lock(g_instance, MAKEINTRESOURCE(IMG_MECC), "IMAGE");
        if (g_aboutImage != NULL)
            Img_Draw(g_aboutDib, g_aboutImage, 0, 0, 0, 0, 0, 0, 0, -1, 0);
        g_aboutFirstLine = 0;
        g_aboutEndLine = 9;
        units = (long)unitY * 55;
        g_aboutRect.top = (int)(units / 8);
        units = (long)unitY * 80;
        g_aboutRect.bottom = g_aboutRect.top + (int)(units / 8);
        units = (long)unitX << 3;
        g_aboutRect.left = (int)(units / 4);
        units = (long)unitX * 188;
        g_aboutRect.right = g_aboutRect.left + (int)(units / 4);
        Dlg_Centre(dlg);
        About_ReadProduct(dlg, 0);
        return 1;
    case WM_CTLCOLOR:
        switch (HIWORD(lParam)) {
        case CTLCOLOR_BTN:
            if (GetDlgItem(dlg, -1) == LOWORD(lParam)) {
                SetTextColor(wParam, 0);
                SetBkColor(wParam, RGB(255, 255, 255));
                return g_aboutBrush;
            } else
                return 0;
        case CTLCOLOR_DLG:
            return g_aboutBrush;
        case CTLCOLOR_STATIC:
            SetTextColor(wParam, 0);
            SetBkColor(wParam, RGB(255, 255, 255));
            return g_aboutBrush;
        }
        return 0;
    case WM_PAINT:
        {
        PAINTSTRUCT ps;
        char line[36];
        char text[316];
        
        dc = BeginPaint(dlg, &ps);
        if (g_aboutDib != NULL)
            Dib_Show(dc, g_aboutDib, 0, 0, 10, 20, 210, 55);
        lstrcpy(text, "\0");
        for (i = g_aboutFirstLine; i < g_aboutEndLine; i++) {
            LoadString(g_instance, i + STR_CREDITS, line, 35);
            lstrcat(text, line);
            lstrcat(text, "\r\n");
        }
        DrawText(dc, text, lstrlen(text), &g_aboutRect, DT_EXTERNALLEADING | DT_EXPANDTABS);
        EndPaint(dlg, &ps);
        return 0;
        }
    case WM_COMMAND:
        if (wParam == 1)
            EndDialog(dlg, 1);
        return 0;
    case WM_DESTROY:
        DeleteObject(g_aboutBrush);
        if (g_aboutImage != NULL)
            Res_Free(g_aboutImage);
        Dib_Free(g_aboutDib);
        return 1;
    default:
        break;
    }
    return 0;
}

/* 2:1989 */
int FAR PASCAL DlgIntroduction(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    void far *text;

    switch (msg) {
    case WM_INITDIALOG:
        g_introText = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(TXT_INTRODUCTION),
            RT_RCDATA));
        text = LockResource(g_introText);
        SetWindowText(GetDlgItem(dlg, ID_INTRO_TEXT), text);
        Dlg_Centre(dlg);
        return 1;
    case WM_COMMAND:
        if (wParam == IDOK || wParam == IDCANCEL) {
            EndDialog(dlg, 1);
            break;
        }
    case WM_DESTROY:
        GlobalUnlock(g_introText);
        FreeResource(g_introText);
        return 1;
    }
    return 0;
}

/* 2:1a2d */
int FAR PASCAL DlgHelp(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    void far *text;
    int button;
    int i;
    int n;
    char title[36];
    /* the compiler's temporary for a switch is at switch_temp_e */

    i = 0;
    n = 0;
    switch (msg) {
    case WM_INITDIALOG:
        g_helpPages = 3;
        if (lParam == 1) {
            g_helpText[n] = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(TXT_CHOOSE_GAME),
                RT_RCDATA));
            n++;
            g_helpPages = 4;
        }
        for (i = 0; i < 3; i++) {
            g_helpText[n] = LoadResource(g_instance, FindResource(g_instance, (LPSTR)(unsigned)(i + TXT_HELP),
                RT_RCDATA));
            n++;
        }
        button = GetDlgItem(dlg, ID_HELP_NEXT);
        SetFocus(button);
        g_helpPage = 0;
        g_helpTitle = STR_LAST_HELP_TITLE - g_helpPages + 1;
        i = LoadString(g_instance, g_helpTitle + g_helpPage, &title, 35);
        SetWindowText(GetDlgItem(dlg, ID_HELP_TITLE), &title);
        text = LockResource(g_helpText[g_helpPage]);
        SetWindowText(GetDlgItem(dlg, ID_HELP_TEXT), text);
        GlobalUnlock(g_helpText[g_helpPage]);
        Dlg_Centre(dlg);
        return 0;
    case WM_COMMAND:
        switch (wParam) {
        case IDCANCEL:
        case ID_HELP_DONE:
            EndDialog(dlg, 1);
            break;
        case ID_HELP_BACK:
            g_helpPage--;
            button = GetDlgItem(dlg, ID_HELP_NEXT);
            EnableWindow(button, 1);
            if (g_helpPage == 0) {
                button = GetDlgItem(dlg, ID_HELP_BACK);
                EnableWindow(button, 0);
                button = GetDlgItem(dlg, ID_HELP_NEXT);
                SetFocus(button);
            }
            LoadString(g_instance, g_helpTitle + g_helpPage, &title, 35);
            SetWindowText(GetDlgItem(dlg, ID_HELP_TITLE), &title);
            text = LockResource(g_helpText[g_helpPage]);
            SetWindowText(GetDlgItem(dlg, ID_HELP_TEXT), text);
            GlobalUnlock(g_helpText[g_helpPage]);
            return 1;
        case ID_HELP_NEXT:
            g_helpPage++;
            button = GetDlgItem(dlg, ID_HELP_BACK);
            EnableWindow(button, 1);
            if (g_helpPages - 2 < g_helpPage) {
                button = GetDlgItem(dlg, ID_HELP_NEXT);
                EnableWindow(button, 0);
                button = GetDlgItem(dlg, ID_HELP_DONE);
                SetFocus(button);
                }
            LoadString(g_instance, g_helpTitle + g_helpPage, &title, 35);
            SetWindowText(GetDlgItem(dlg, ID_HELP_TITLE), &title);
            text = LockResource(g_helpText[g_helpPage]);
            SetWindowText(GetDlgItem(dlg, ID_HELP_TEXT), text);
            GlobalUnlock(g_helpText[g_helpPage]);
            return 1;
        }
        return 1;
    case WM_DESTROY:
        for (i = 0; i < g_helpPages; i++)
            FreeResource(g_helpText[i]);
        return 1;
    }
    return 0;
}

/* 2:1ce8 */
int FAR PASCAL DlgSplash(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    int dc;
    /* the compiler's temporary for a switch is at switch_temp_6 */

    switch (msg) {
    case WM_INITDIALOG:
        g_splashBrush = CreateSolidBrush(RGB(255, 255, 255));
        g_splashDib = Dib_Create(250, 75);
        g_splashImage = Res_Lock(g_instance, MAKEINTRESOURCE(IMG_MECC), "IMAGE");
        if (g_splashImage != NULL)
            Img_Draw(g_splashDib, g_splashImage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Dlg_Centre(dlg);
        About_ReadProduct(dlg, 1);
        SetTimer(dlg, TIMER_SPLASH, 4000, 0);
        return 1;
    case WM_CTLCOLOR:
        switch (HIWORD(lParam)) {
        case CTLCOLOR_DLG:
            return g_splashBrush;
        case CTLCOLOR_STATIC:
            SetTextColor(wParam, 0);
            SetBkColor(wParam, RGB(255, 255, 255));
            return g_splashBrush;
        }
        return 0;
    case WM_PAINT:
        {
        PAINTSTRUCT ps;
        
        dc = BeginPaint(dlg, &ps);
        if (g_splashDib != NULL)
            Dib_Show(dc, g_splashDib, 0, 0, 10, 20, 210, 55);
        EndPaint(dlg, &ps);
        return 0;
        }
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_COMMAND:
    case WM_TIMER:
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
        KillTimer(dlg, TIMER_SPLASH);
        EndDialog(dlg, 1);
        return 0;
    case WM_DESTROY:
        DeleteObject(g_splashBrush);
        if (g_splashImage != NULL)
            Res_Free(g_splashImage);
        Dib_Free(g_splashDib);
        return 1;
    default:
        break;
    }
    return 0;
}

/* 2:1eae */
void far Dlg_Centre(int dlg)
{
    RECT rect;
    RECT parent;
    int w;
    int h;

    GetWindowRect(dlg, &rect);
    GetWindowRect(g_hwnd, &parent);
    w = rect.right - rect.left;
    h = rect.bottom - rect.top;
    MoveWindow(dlg, (parent.right - parent.left - w) / 2 + parent.left,
        (parent.bottom - parent.top - h) / 2 + parent.top, w, h, 0);
}
