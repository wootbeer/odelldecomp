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
    case 110:
        proc = MakeProcInstance((FARPROC)DlgIntroduction, g_instance);
        DialogBox(g_instance, MAKEINTRESOURCE(112), hwnd, proc);
        FreeProcInstance(proc);
        return;
    case 111:
        proc = MakeProcInstance((FARPROC)DlgHelp, g_instance);
        DialogBoxParam(g_instance, MAKEINTRESOURCE(114), hwnd, proc, 0);
        FreeProcInstance(proc);
        break;
    case 114:
        proc = MakeProcInstance((FARPROC)DlgAbout, g_instance);
        DialogBox(g_instance, MAKEINTRESOURCE(107), hwnd, proc);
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
    case 272:
        g_aboutBrush = CreateSolidBrush(0xffffff);
        g_aboutDib = Dib_Create(250, 75);
        g_aboutImage = Res_Lock(g_instance, MAKEINTRESOURCE(23), "IMAGE");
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
    case 25:
        switch (HIWORD(lParam)) {
        case 3:
            if (GetDlgItem(dlg, -1) == LOWORD(lParam)) {
                SetTextColor(wParam, 0);
                SetBkColor(wParam, 0xffffff);
                return g_aboutBrush;
            } else
                return 0;
        case 4:
            return g_aboutBrush;
        case 6:
            SetTextColor(wParam, 0);
            SetBkColor(wParam, 0xffffff);
            return g_aboutBrush;
        }
        return 0;
    case 15:
        {
        PAINTSTRUCT ps;
        char line[36];
        char text[316];
        
        dc = BeginPaint(dlg, &ps);
        if (g_aboutDib != NULL)
            Dib_Show(dc, g_aboutDib, 0, 0, 10, 20, 210, 55);
        lstrcpy(text, "\0");
        for (i = g_aboutFirstLine; i < g_aboutEndLine; i++) {
            LoadString(g_instance, i + 10, line, 35);
            lstrcat(text, line);
            lstrcat(text, "\r\n");
        }
        DrawText(dc, text, lstrlen(text), &g_aboutRect, 576);
        EndPaint(dlg, &ps);
        return 0;
        }
    case 273:
        if (wParam == 1)
            EndDialog(dlg, 1);
        return 0;
    case 2:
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
    case 272:
        g_introText = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(113), MAKEINTRESOURCE(10)));
        text = LockResource(g_introText);
        SetWindowText(GetDlgItem(dlg, 0x3fe), text);
        Dlg_Centre(dlg);
        return 1;
    case 273:
        if (wParam == 1 || wParam == 2) {
            EndDialog(dlg, 1);
            break;
        }
    case 2:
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
    case 272:
        g_helpPages = 3;
        if (lParam == 1) {
            g_helpText[n] = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(117),
                MAKEINTRESOURCE(10)));
            n++;
            g_helpPages = 4;
        }
        for (i = 0; i < 3; i++) {
            g_helpText[n] = LoadResource(g_instance, FindResource(g_instance, (LPSTR)(unsigned)(i + 114),
                MAKEINTRESOURCE(10)));
            n++;
        }
        button = GetDlgItem(dlg, 0x3f7);
        SetFocus(button);
        g_helpPage = 0;
        g_helpTitle = 0x59f - g_helpPages + 1;
        i = LoadString(g_instance, g_helpTitle + g_helpPage, &title, 35);
        SetWindowText(GetDlgItem(dlg, 0x3fd), &title);
        text = LockResource(g_helpText[g_helpPage]);
        SetWindowText(GetDlgItem(dlg, 0x3e8), text);
        GlobalUnlock(g_helpText[g_helpPage]);
        Dlg_Centre(dlg);
        return 0;
    case 273:
        switch (wParam) {
        case 2:
        case 0x3f8:
            EndDialog(dlg, 1);
            break;
        case 0x3f6:
            g_helpPage--;
            button = GetDlgItem(dlg, 0x3f7);
            EnableWindow(button, 1);
            if (g_helpPage == 0) {
                button = GetDlgItem(dlg, 0x3f6);
                EnableWindow(button, 0);
                button = GetDlgItem(dlg, 0x3f7);
                SetFocus(button);
            }
            LoadString(g_instance, g_helpTitle + g_helpPage, &title, 35);
            SetWindowText(GetDlgItem(dlg, 0x3fd), &title);
            text = LockResource(g_helpText[g_helpPage]);
            SetWindowText(GetDlgItem(dlg, 0x3e8), text);
            GlobalUnlock(g_helpText[g_helpPage]);
            return 1;
        case 0x3f7:
            g_helpPage++;
            button = GetDlgItem(dlg, 0x3f6);
            EnableWindow(button, 1);
            if (g_helpPages - 2 < g_helpPage) {
                button = GetDlgItem(dlg, 0x3f7);
                EnableWindow(button, 0);
                button = GetDlgItem(dlg, 0x3f8);
                SetFocus(button);
                }
            LoadString(g_instance, g_helpTitle + g_helpPage, &title, 35);
            SetWindowText(GetDlgItem(dlg, 0x3fd), &title);
            text = LockResource(g_helpText[g_helpPage]);
            SetWindowText(GetDlgItem(dlg, 0x3e8), text);
            GlobalUnlock(g_helpText[g_helpPage]);
            return 1;
        }
        return 1;
    case 2:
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
    case 272:
        g_splashBrush = CreateSolidBrush(0xffffff);
        g_splashDib = Dib_Create(250, 75);
        g_splashImage = Res_Lock(g_instance, MAKEINTRESOURCE(23), "IMAGE");
        if (g_splashImage != NULL)
            Img_Draw(g_splashDib, g_splashImage, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        Dlg_Centre(dlg);
        About_ReadProduct(dlg, 1);
        SetTimer(dlg, 399, 0xfa0, 0);
        return 1;
    case 25:
        switch (HIWORD(lParam)) {
        case 4:
            return g_splashBrush;
        case 6:
            SetTextColor(wParam, 0);
            SetBkColor(wParam, 0xffffff);
            return g_splashBrush;
        }
        return 0;
    case 15:
        {
        PAINTSTRUCT ps;
        
        dc = BeginPaint(dlg, &ps);
        if (g_splashDib != NULL)
            Dib_Show(dc, g_splashDib, 0, 0, 10, 20, 210, 55);
        EndPaint(dlg, &ps);
        return 0;
        }
    case 256:
    case 257:
    case 273:
    case 275:
    case 513:
    case 514:
    case 516:
    case 517:
        KillTimer(dlg, 399);
        EndDialog(dlg, 1);
        return 0;
    case 2:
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
