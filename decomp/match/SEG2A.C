#include "ODELL.H"

long g_activatedAt = 0;
int g_rulerListPicked;
int g_modeBefore;
int g_quitAsked;
unsigned g_cursor;
unsigned g_cursorPlay;
unsigned g_cursorInfo;
unsigned g_cursorHidden;
unsigned g_cursorArrow;
int g_metric;
Image far *g_backdrop;
char g_unused_0caa[2];
int g_mode;
unsigned g_imgRes;
int g_gameKind;
int g_dayNight;
int g_fishNumber;
int g_challengeFish[4];
long g_score;
long g_goal;
unsigned g_extras;
char g_ownName[20];
unsigned g_ownSpeed;
unsigned g_ownEndurance;
unsigned g_ownAgility;
unsigned g_ownShape;
int g_ownSize;
int g_ownAbility;
int g_ownSpecial;
int g_ownModel;
int g_ownDayNight;
int g_ownColour;
Dib far *g_screenDib;
int g_verbose;
int g_soundOn;
int g_musicOn;
unsigned g_smallFont;
HWND g_hwnd;
char far *g_appName;
unsigned g_fishRes;
unsigned g_dataRes;
unsigned g_instance;

/* 2:0000 */
int FAR PASCAL WinMain(unsigned instance, unsigned previous, char far *cmdLine, int show)
{
    int done;
    long nextTick;
    MSG msg;
    LOGFONT font;

    g_imgRes = LoadLibrary("IMGRES.DLL");
    g_fishRes = LoadLibrary("FISHRES.DLL");
    g_dataRes = LoadLibrary("DATARES.DLL");
    g_screenDib = NULL;
    g_palette = 0;
    g_instance = instance;
    g_appName = "Odell Down Under";
    if (previous == 0 && App_RegisterClass(g_instance) == 0)
        return 1;
    g_screenDib = Dib_Create(512, 342);
    font.lfHeight = 10;
    font.lfWidth = 0;
    font.lfEscapement = 0;
    font.lfOrientation = 0;
    font.lfWeight = 100;
    font.lfItalic = 0;
    font.lfUnderline = 0;
    font.lfStrikeOut = 0;
    font.lfCharSet = 0;
    font.lfOutPrecision = 4;
    font.lfClipPrecision = 0;
    font.lfQuality = 2;
    font.lfPitchAndFamily = 32;
    strncpy(font.lfFaceName, "Arial", 31);
    g_smallFont = CreateFontIndirect(&font);
    srand((int)time(NULL));
    Music_Init();
    g_soundOn = 1;
    g_verbose = 1;
    g_metric = 0;
    g_cursorArrow = LoadCursor(0, MAKEINTRESOURCE(0x7f00));
    SetCursor(g_cursorArrow);
    g_cursorInfo = LoadCursor(instance, MAKEINTRESOURCE(101));
    g_cursorPlay = LoadCursor(instance, MAKEINTRESOURCE(102));
    g_cursorHidden = LoadCursor(instance, MAKEINTRESOURCE(103));
    while (PeekMessage(&msg, 0, 0, 0, 1) != 0) {
    }
    g_backdrop = NULL;
    App_CreateWindow(instance, show);
    Sprites_Init();
    Data_Load();
    Grid_Init();
    Title_Start(0, 0);
    nextTick = GetTickCount();
    done = 0;
    while (done == 0) {
        if (PeekMessage(&msg, 0, 0, 0, 1) != 0) {
            if (msg.message == 18)
                done = 1;
            else {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        } else if (g_mode != 5) {
            Music_Pump();
            switch (g_mode) {
            case 0:
            case 1:
                Title_Tick();
                break;
            case 2:
                if (GetTickCount() > nextTick) {
                    g_quitAsked = 0;
                    nextTick = GetTickCount() + 50;
                    Game_Tick();
                    if (g_quitAsked != 0)
                        Game_End(3);
                }
                break;
            case 4:
                Info_HideOutside(g_hwnd);
                break;
            default:
                break;
            }
        }
    }
    return msg.wParam;
}

/* 2:025e */
long FAR PASCAL MainWndProc(unsigned hwnd, unsigned msg, unsigned wParam, long lParam)
{
    FARPROC guideProc;
    FARPROC proc;
    int far *option;
    int result;
    int dc;
    int changed;
    int mode;

    mode = g_mode;
    switch (msg) {
    case 15:
{ RECT area; PAINTSTRUCT ps;
        g_needsPaint = 0;
        dc = BeginPaint(hwnd, &ps);
        if (g_mode == 5)
            mode = g_modeBefore;
        if (mode != 0 && mode != 1) {
            if (g_screenDib != NULL) {
                if (g_stage != NULL) {
                    area.top = area.left = 0;
                    area.bottom = 320;
                    area.right = 512;
                    Stage_Draw(g_stage, g_screenDib, g_backdrop, dc, 1, &area);
                } else
                    Dib_Show(dc, g_screenDib, 0, 0, 0, 0, 512, 320);
            }
            Status_Draw(dc, 1);
        } else if (g_screenDib != NULL)
            Dib_Show(dc, g_screenDib, 0, 0, 0, 0, 512, 342);
        EndPaint(hwnd, &ps);
        g_needsPaint = 0;
        } break;
    case 1:
        File_InitDialog(hwnd);
        return 0;
    case 16:
        if (g_mode == 5)
            mode = g_modeBefore;
        App_Cleanup(mode);
        DestroyWindow(hwnd);
        return 0;
    case 2:
        PostQuitMessage(0);
        return 0;
    case 28:
        if (wParam != 0) {
            if (g_mode == 5) {
                g_mode = g_modeBefore;
                g_activatedAt = GetTickCount();
            }
        } else {
            g_modeBefore = g_mode;
            Music_Stop();
            g_mode = 5;
        }
        return 0;
    case 953:
        switch (wParam) {
        case 4:
            if (Music_Pump() == 0)
                Music_Stop();
            break;
        case 1:
            Music_Repeat();
            break;
        default:
            Music_Stop();
            break;
        }
        return 0;
    case 512:
        return Cursor_Set(lParam, wParam);
    case 513:
    case 514:
    case 516:
    case 517:
    case 519:
    case 520:
        if (GetActiveWindow() == hwnd && g_mode != 5 && GetTickCount() > g_activatedAt + 500)
            return Mouse_Button(hwnd, msg, lParam, wParam);
        else
            return 1;
    case 258:
        if (g_mode != 5) {
            return Key_Down(lParam, wParam);
        } else
            return 1;
    case 785:
        if (wParam == hwnd)
            return 0;
    case 783:
        if (g_palette != 0) {
            dc = GetDC(hwnd);
            SelectPalette(dc, g_palette, 0);
            changed = RealizePalette(dc);
            ReleaseDC(hwnd, dc);
            if (changed > 0) {
                InvalidateRect(hwnd, NULL, 1);
                return 1;
            }
        }
        return 0;
    case 273:
        if (g_mode != 5) {
            switch (wParam) {
            case 0x1388:
                Key_Down(0, 27);
                SetFocus(hwnd);
                break;
            case 105:
                PostMessage(hwnd, 16, 0, 0);
                break;
            case 109:
                Game_End(3);
                break;
            case 104:
            case 120:
                Game_Save(hwnd, wParam);
                break;
            case 101:
            case 108:
                Game_New(hwnd, wParam);
                break;
            case 115:
            case 116:
            case 119:
            case 121:
                switch (wParam) {
                case 115:
                    option = &g_musicOn;
                    break;
                case 116:
                    option = &g_soundOn;
                    break;
                case 119:
                    option = &g_verbose;
                    break;
                case 121:
                    option = &g_metric;
                    break;
                }
                if (*option != 0)
                    result = 0;
                else
                    result = 8;
                *option = !*option;
                CheckMenuItem(GetMenu(hwnd), wParam, result);
                if (wParam == 115 && g_musicOn == 0)
                    Music_Stop();
                break;
            case 110:
            case 111:
            case 114:
                Help_Command(hwnd, wParam);
                break;
            case 112:
                proc = MakeProcInstance((FARPROC)DlgReefRulers, g_instance);
                DialogBox(g_instance, MAKEINTRESOURCE(108), hwnd, proc);
                FreeProcInstance(proc);
                break;
            case 117:
                proc = MakeProcInstance((FARPROC)DlgPickRulerList, g_instance);
                g_rulerListPicked = DialogBox(g_instance, MAKEINTRESOURCE(110), hwnd, proc);
                FreeProcInstance(proc);
                if (g_rulerListPicked >= 0)
                    Title_ShowRulers(g_rulerListPicked);
                break;
            case 113:
                guideProc = MakeProcInstance((FARPROC)DlgFieldGuide, g_instance);
                result = DialogBox(g_instance, MAKEINTRESOURCE(123), hwnd, guideProc);
                FreeProcInstance(guideProc);
                if (result >= 0) {
                    guideProc = MakeProcInstance((FARPROC)DlgFieldGuidePage, g_instance);
                    DialogBoxParam(g_instance, MAKEINTRESOURCE(125), hwnd, guideProc, (long)(unsigned)result);
                    FreeProcInstance(guideProc);
                }
                break;
            default:
                return DefWindowProc(hwnd, msg, wParam, lParam);
            }
        }
        return 0;
    default: return DefWindowProc(hwnd, msg, wParam, lParam);
    }
 return 0;
}

/* 2:0795 */
void far App_Cleanup(int mode)
{
    int dc;

    Music_Stop();
    Sound_Stop();
    if (mode == 0 || mode == 1)
        Title_Stop();
    else if (mode == 2 || mode == 3 || mode == 4)
        Game_End(0);
    DeleteObject(g_smallFont);
    Dib_Free(g_screenDib);
    Sprites_Free();
    if (g_backdrop != NULL)
        Res_Free(g_backdrop);
    Data_Free();
    DestroyCursor(g_cursorInfo);
    DestroyCursor(g_cursorPlay);
    DestroyCursor(g_cursorHidden);
    if (g_imgRes > 32)
        FreeLibrary(g_imgRes);
    if (g_fishRes > 32)
        FreeLibrary(g_fishRes);
    if (g_dataRes > 32)
        FreeLibrary(g_dataRes);
    if (IsWindow(g_hwnd) != 0) {
        dc = GetDC(g_hwnd);
        if (dc != 0) {
            Pal_Free(dc);
            ReleaseDC(g_hwnd, dc);
        }
    }
}

/* 2:0890 */
long far Time_Ticks60(void)
{
    return (long)(GetTickCount() * 6) / 100;
}

/* 2:08bd */
void far * far Mem_Lock(int handle)
{
    void far *p;

    p = GlobalLock(handle);
    if (handle == 0 || p == NULL)
        ;
    else
        ;
    return p;
}

/* 2:08f5 */
void far * far Mem_LockResource(int handle)
{
    void far *p;

    p = LockResource(handle);
    if (handle == 0 || p == NULL)
        ;
    else
        ;
    return p;
}

/* 2:092d */
void far Cursor_Show(int cursor)
{
    SetCursor(cursor);
}
