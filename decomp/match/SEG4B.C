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
    case 272:
        SendDlgItemMessage(dlg, 0x414, 0x401, 1, 0);
        Dlg_Centre(dlg);
        return 1;
    case 273:
        switch (wParam) {
        case 1:
            button = 0x414;
            while (button <= 0x417 && SendDlgItemMessage(dlg, button, 0x400, 0, 0) != 1)
                button++;
            switch (button) {
            case 0x414:
                page = 131;
                break;
            case 0x415:
                page = 128;
                break;
            case 0x416:
                page = 130;
                break;
            default:
                break;
            }
            EndDialog(dlg, page);
            return 1;
        case 2:
            EndDialog(dlg, -1);
            return 1;
        case 3:
            EndDialog(dlg, 124);
            return 1;
        case 0x413:
            proc = MakeProcInstance((FARPROC)DlgGlossary, g_instance);
            DialogBox(g_instance, MAKEINTRESOURCE(144), dlg, proc);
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
    case 272:
        g_pageNames = GuideFish_Open(dlg);
        g_pageListRes = LoadResource(g_instance, FindResource(g_instance, (LPSTR)(unsigned)LOWORD(lParam),
            MAKEINTRESOURCE(10)));
        g_pageList = LockResource(g_pageListRes);
        count = *g_pageList;
        for (i = 1; i <= count; i++) {
            char name[36];
            
            LoadString(g_pageNames, g_pageList[i] + 64, name, 35);
            SendDlgItemMessage(dlg, 0x415, 0x403, 0, name);
        }
        SendDlgItemMessage(dlg, 0x415, 0x40e, HIWORD(lParam), 0);
        pick = (int)SendDlgItemMessage(dlg, 0x415, 0x407, 0, 0);
        pick = g_pageList[pick + 1];
        GuideFish_Pick(dlg, pick);
        Dlg_Centre(dlg);
        return 1;
    case 25:
        return GuideFish_Colours(wParam, lParam);
    case 8:
        Music_Stop();
        break;
    case 275:
        return GuideFish_Timer(dlg, wParam);
    case 15:
        GuideFish_Paint(dlg);
        break;
    case 273:
        switch (wParam) {
        case 1:
            EndDialog(dlg, 0);
            return 1;
        case 2:
            EndDialog(dlg, -1);
            return 1;
        case 0x415:
            if (HIWORD(lParam) == 1) {
                pick = (int)SendDlgItemMessage(dlg, 0x415, 0x407, 0, 0);
                pick = g_pageList[pick + 1];
                GuideFish_Pick(dlg, pick);
                return 1;
            }
            break;
        }
        break;
    case 2:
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
    case 272:
        g_glossaryLib = LoadLibrary("INFORES.DLL");
        for (i = 0; i < 5; i++) {
            g_glossaryText[n] = LoadResource(g_glossaryLib, FindResource(g_glossaryLib, (LPSTR)(unsigned)(i + 700),
                MAKEINTRESOURCE(10)));
            n++;
        }
        SetFocus(GetDlgItem(dlg, 0x3f7));
        g_glossaryPage = 0;
        text = LockResource(g_glossaryText[g_glossaryPage]);
        SetWindowText(GetDlgItem(dlg, 0x3e8), text);
        ShowWindow(GetDlgItem(dlg, 0x406), 0);
        GlobalUnlock(g_glossaryText[g_glossaryPage]);
        g_glossaryDib = Dib_Create(400, 200);
        g_glossaryImage = Res_Lock(g_imgRes, MAKEINTRESOURCE(0x3e9), "IMAGE");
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
    case 15:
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
    case 273:
        switch (wParam) {
        case 2:
        case 0x3f8:
            EndDialog(dlg, 1);
            return 1;
        case 0x3f6:
            g_glossaryPage--;
            EnableWindow(GetDlgItem(dlg, 0x3f7), 1);
            if (g_glossaryPage == 0) {
                EnableWindow(GetDlgItem(dlg, 0x3f6), 0);
                SetFocus(GetDlgItem(dlg, 0x3f7));
            }
            ShowWindow(GetDlgItem(dlg, 0x406), 0);
            ShowWindow(GetDlgItem(dlg, 0x3e8), 5);
            text = LockResource(g_glossaryText[g_glossaryPage]);
            SetWindowText(GetDlgItem(dlg, 0x3e8), text);
            GlobalUnlock(g_glossaryText[g_glossaryPage]);
            InvalidateRect(dlg, &g_glossaryRect, 0);
            break;
        case 0x3f7:
            g_glossaryPage++;
            EnableWindow(GetDlgItem(dlg, 0x3f6), 1);
            if (g_glossaryPage > 4) {
                EnableWindow(GetDlgItem(dlg, 0x3f7), 0);
                SetFocus(GetDlgItem(dlg, 0x3f8));
            }
            if (g_glossaryPage == 5) {
                ShowWindow(GetDlgItem(dlg, 0x3e8), 0);
                ShowWindow(GetDlgItem(dlg, 0x406), 5);
                SetWindowText(GetDlgItem(dlg, 0x3e8), "The Basic Fish Parts:");
                InvalidateRect(dlg, NULL, 1);
            } else {
                ShowWindow(GetDlgItem(dlg, 0x3e8), 5);
                text = LockResource(g_glossaryText[g_glossaryPage]);
                SetWindowText(GetDlgItem(dlg, 0x3e8), text);
                GlobalUnlock(g_glossaryText[g_glossaryPage]);
            }
            break;
        }
        break;
    case 2:
        for (i = 0; i < 5; i++)
            FreeResource(g_glossaryText[i]);
        if (g_glossaryImage != NULL)
            Res_Free(g_glossaryImage);
        Dib_Free(g_glossaryDib);
        if (g_glossaryLib > 32) {
            FreeLibrary(g_glossaryLib);
            return 1;
        }
        return 1;
    }
    return 0;
}
