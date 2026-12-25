#include "ODELL.H"

unsigned g_pageListRes;
unsigned far *g_pageList;
unsigned g_glossaryLib;
Image far *g_glossaryImage;
Dib far *g_glossaryDib;
RECT g_glossaryRect;
int g_glossaryText[6];
int g_glossaryPage;
unsigned g_pageNames;

/* 4:150a */
int FAR PASCAL DlgFieldGuide(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    int button;
    int page;
    FARPROC proc;
    /* the compiler's temporary for a switch is at switch_temp_c */

    switch (msg) {
    case WM_INITDIALOG:
        SendDlgItemMessage(dlg, ID_GUIDE_FISH, BM_SETCHECK, 1, 0);
        Dlg_Centre(dlg);
        return 1;
    case WM_COMMAND:
        switch (wParam) {
        case IDOK:
            button = ID_GUIDE_FISH;
            while (button <= ID_GUIDE_OTHERS + 1 && SendDlgItemMessage(dlg, button, BM_GETCHECK, 0, 0) != 1)
                button++;
            switch (button) {
            case ID_GUIDE_FISH:
                page = RC_GUIDE_FISH;
                break;
            case ID_GUIDE_CORALS:
                page = RC_GUIDE_CORALS;
                break;
            case ID_GUIDE_OTHERS:
                page = RC_GUIDE_OTHERS;
                break;
            default:
                break;
            }
            EndDialog(dlg, page);
            return 1;
        case IDCANCEL:
            EndDialog(dlg, -1);
            return 1;
        case ID_GUIDE_INDEX:
            EndDialog(dlg, RC_GUIDE_INDEX);
            return 1;
        case ID_GUIDE_GLOSSARY:
            proc = MakeProcInstance((FARPROC)DlgGlossary, g_instance);
            DialogBox(g_instance, MAKEINTRESOURCE(DLG_GLOSSARY), dlg, proc);
            FreeProcInstance(proc);
            return 1;
        }
    }
    return 0;
}

/* 4:1631 */
int FAR PASCAL DlgFieldGuidePage(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    unsigned count;
    unsigned i;
    int pick;
    /* the compiler's temporary for a switch is at switch_temp_a */

    switch (msg) {
    case WM_INITDIALOG:
        g_pageNames = GuideFish_Open(dlg);
        g_pageListRes = LoadResource(g_instance, FindResource(g_instance, (LPSTR)(unsigned)LOWORD(lParam),
            RT_RCDATA));
        g_pageList = LockResource(g_pageListRes);
        count = *g_pageList;
        for (i = 1; i <= count; i++) {
            char name[36];
            
            LoadString(g_pageNames, g_pageList[i] + STR_GUIDE_NAME, name, 35);
            SendDlgItemMessage(dlg, ID_PAGE_LIST, CB_ADDSTRING, 0, name);
        }
        SendDlgItemMessage(dlg, ID_PAGE_LIST, CB_SETCURSEL, HIWORD(lParam), 0);
        pick = (int)SendDlgItemMessage(dlg, ID_PAGE_LIST, CB_GETCURSEL, 0, 0);
        pick = g_pageList[pick + 1];
        GuideFish_Pick(dlg, pick);
        Dlg_Centre(dlg);
        return 1;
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
            EndDialog(dlg, 0);
            return 1;
        case IDCANCEL:
            EndDialog(dlg, -1);
            return 1;
        case ID_PAGE_LIST:
            if (HIWORD(lParam) == 1) {
                pick = (int)SendDlgItemMessage(dlg, ID_PAGE_LIST, CB_GETCURSEL, 0, 0);
                pick = g_pageList[pick + 1];
                GuideFish_Pick(dlg, pick);
                return 1;
            }
            break;
        }
        break;
    case WM_DESTROY:
        GlobalUnlock(g_pageListRes);
        FreeResource(g_pageListRes);
        GuideFish_Close(dlg);
        return 1;
    }
    return 0;
}

/* 4:182a */
int FAR PASCAL DlgGlossary(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    int dc;
    int i;
    int n;
    void far *text;
    long units;
    unsigned unitX;
    unsigned unitY;
    /* the compiler's temporary for a switch is at switch_temp_18 */
    /* the compiler's temporary for a switch is at switch_temp_16 */

    n = 0;
    unitX = (int)GetDialogBaseUnits();
    unitY = HIWORD(GetDialogBaseUnits());
    switch (msg) {
    case WM_INITDIALOG:
        g_glossaryLib = LoadLibrary("INFORES.DLL");
        for (i = 0; i < 5; i++) {
            g_glossaryText[n] = LoadResource(g_glossaryLib, FindResource(g_glossaryLib,
                (LPSTR)(unsigned)(i + TXT_GLOSSARY), RT_RCDATA));
            n++;
        }
        SetFocus(GetDlgItem(dlg, ID_HELP_NEXT));
        g_glossaryPage = 0;
        text = LockResource(g_glossaryText[g_glossaryPage]);
        SetWindowText(GetDlgItem(dlg, ID_HELP_TEXT), text);
        ShowWindow(GetDlgItem(dlg, ID_GLOSSARY_PARTS), SW_HIDE);
        GlobalUnlock(g_glossaryText[g_glossaryPage]);
        g_glossaryDib = Dib_Create(400, 200);
        g_glossaryImage = Res_Lock(g_imgRes, MAKEINTRESOURCE(IMG_FISH_PARTS), "IMAGE");
        if (g_glossaryImage != NULL)
            Img_Draw(g_glossaryDib, g_glossaryImage, 0, 0, 0, 0, 0, 0, 0, -1, 0);
        units = (long)unitY * 10;
        g_glossaryRect.top = (int)(units / 8);
        units = (long)unitY * 120;
        g_glossaryRect.top = g_glossaryRect.top + (int)((units / 8 - (long)Img_CellHeight(g_glossaryImage, 0)) / 2);
        g_glossaryRect.bottom = g_glossaryRect.top + Img_CellHeight(g_glossaryImage, 0);
        units = (long)unitX;
        g_glossaryRect.left = (int)(units / 4);
        units = (long)unitX * 220;
        g_glossaryRect.left = g_glossaryRect.left + (int)((units / 4 - (long)Img_CellWidth(g_glossaryImage, 0)) / 2);
        g_glossaryRect.right = g_glossaryRect.left + Img_CellWidth(g_glossaryImage, 0);
        Dlg_Centre(dlg);
        return 1;
    case WM_PAINT:
        {
        PAINTSTRUCT ps;
        
        dc = BeginPaint(dlg, &ps);
        if (g_glossaryPage == 5) {
            if (g_glossaryDib != NULL)
                Dib_Show(dc, g_glossaryDib, 0, 0, g_glossaryRect.left, g_glossaryRect.top,
                    g_glossaryRect.right - g_glossaryRect.left, g_glossaryRect.bottom - g_glossaryRect.top);
        } else
            FillRect(dc, &g_glossaryRect, GetStockObject(0));
        EndPaint(dlg, &ps);
        break;
        }
    case WM_COMMAND:
        switch (wParam) {
        case IDCANCEL:
        case ID_HELP_DONE:
            EndDialog(dlg, 1);
            return 1;
        case ID_HELP_BACK:
            g_glossaryPage--;
            EnableWindow(GetDlgItem(dlg, ID_HELP_NEXT), 1);
            if (g_glossaryPage == 0) {
                EnableWindow(GetDlgItem(dlg, ID_HELP_BACK), 0);
                SetFocus(GetDlgItem(dlg, ID_HELP_NEXT));
            }
            ShowWindow(GetDlgItem(dlg, ID_GLOSSARY_PARTS), SW_HIDE);
            ShowWindow(GetDlgItem(dlg, ID_HELP_TEXT), SW_SHOW);
            text = LockResource(g_glossaryText[g_glossaryPage]);
            SetWindowText(GetDlgItem(dlg, ID_HELP_TEXT), text);
            GlobalUnlock(g_glossaryText[g_glossaryPage]);
            InvalidateRect(dlg, &g_glossaryRect, 0);
            break;
        case ID_HELP_NEXT:
            g_glossaryPage++;
            EnableWindow(GetDlgItem(dlg, ID_HELP_BACK), 1);
            if (g_glossaryPage > 4) {
                EnableWindow(GetDlgItem(dlg, ID_HELP_NEXT), 0);
                SetFocus(GetDlgItem(dlg, ID_HELP_DONE));
            }
            if (g_glossaryPage == 5) {
                ShowWindow(GetDlgItem(dlg, ID_HELP_TEXT), SW_HIDE);
                ShowWindow(GetDlgItem(dlg, ID_GLOSSARY_PARTS), SW_SHOW);
                SetWindowText(GetDlgItem(dlg, ID_HELP_TEXT), "The Basic Fish Parts:");
                InvalidateRect(dlg, NULL, 1);
            } else {
                ShowWindow(GetDlgItem(dlg, ID_HELP_TEXT), SW_SHOW);
                text = LockResource(g_glossaryText[g_glossaryPage]);
                SetWindowText(GetDlgItem(dlg, ID_HELP_TEXT), text);
                GlobalUnlock(g_glossaryText[g_glossaryPage]);
            }
            break;
        }
        break;
    case WM_DESTROY:
        for (i = 0; i < 5; i++)
            FreeResource(g_glossaryText[i]);
        if (g_glossaryImage != NULL)
            Res_Free(g_glossaryImage);
        Dib_Free(g_glossaryDib);
        if (g_glossaryLib > HINSTANCE_ERROR) {
            FreeLibrary(g_glossaryLib);
            return 1;
        }
        return 1;
    }
    return 0;
}
