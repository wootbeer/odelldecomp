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
    g_screenDib = Dib_Create(SCREEN_W, WINDOW_H);
    font.lfHeight = 10;
    font.lfWidth = 0;
    font.lfEscapement = 0;
    font.lfOrientation = 0;
    font.lfWeight = FW_THIN;
    font.lfItalic = 0;
    font.lfUnderline = 0;
    font.lfStrikeOut = 0;
    font.lfCharSet = 0;
    font.lfOutPrecision = OUT_TT_PRECIS;
    font.lfClipPrecision = 0;
    font.lfQuality = PROOF_QUALITY;
    font.lfPitchAndFamily = FF_SWISS;
    strncpy(font.lfFaceName, "Arial", 31);
    g_smallFont = CreateFontIndirect(&font);
    srand((int)time(NULL));
    Music_Init();
    g_soundOn = 1;
    g_verbose = 1;
    g_metric = 0;
    g_cursorArrow = LoadCursor(0, IDC_ARROW);
    SetCursor(g_cursorArrow);
    g_cursorInfo = LoadCursor(instance, MAKEINTRESOURCE(CUR_INFO));
    g_cursorPlay = LoadCursor(instance, MAKEINTRESOURCE(CUR_PLAY));
    g_cursorHidden = LoadCursor(instance, MAKEINTRESOURCE(CUR_HIDDEN));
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
            if (msg.message == WM_QUIT)
                done = 1;
            else {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        } else if (g_mode != MODE_MINIMISED) {
            Music_Pump();
            switch (g_mode) {
            case MODE_TITLE:
            case MODE_RULERS:
                Title_Tick();
                break;
            case MODE_PLAYING:
                if (GetTickCount() > nextTick) {
                    g_quitAsked = 0;
                    nextTick = GetTickCount() + 50;
                    Game_Tick();
                    if (g_quitAsked != 0)
                        Game_End(END_CLOSED);
                }
                break;
            case MODE_INFO:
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
    case WM_PAINT:
{ RECT area; PAINTSTRUCT ps;
        g_needsPaint = 0;
        dc = BeginPaint(hwnd, &ps);
        if (g_mode == MODE_MINIMISED)
            mode = g_modeBefore;
        if (mode != 0 && mode != 1) {
            if (g_screenDib != NULL) {
                if (g_stage != NULL) {
                    area.top = area.left = 0;
                    area.bottom = SCREEN_H;
                    area.right = SCREEN_W;
                    Stage_Draw(g_stage, g_screenDib, g_backdrop, dc, 1, &area);
                } else
                    Dib_Show(dc, g_screenDib, 0, 0, 0, 0, SCREEN_W, SCREEN_H);
            }
            Status_Draw(dc, 1);
        } else if (g_screenDib != NULL)
            Dib_Show(dc, g_screenDib, 0, 0, 0, 0, SCREEN_W, WINDOW_H);
        EndPaint(hwnd, &ps);
        g_needsPaint = 0;
        } break;
    case WM_CREATE:
        File_InitDialog(hwnd);
        return 0;
    case WM_CLOSE:
        if (g_mode == MODE_MINIMISED)
            mode = g_modeBefore;
        App_Cleanup(mode);
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_ACTIVATEAPP:
        if (wParam != 0) {
            if (g_mode == MODE_MINIMISED) {
                g_mode = g_modeBefore;
                g_activatedAt = GetTickCount();
            }
        } else {
            g_modeBefore = g_mode;
            Music_Stop();
            g_mode = MODE_MINIMISED;
        }
        return 0;
    case MM_MCINOTIFY:
        switch (wParam) {
        case MCI_NOTIFY_ABORTED:
            if (Music_Pump() == 0)
                Music_Stop();
            break;
        case MCI_NOTIFY_SUCCESSFUL:
            Music_Repeat();
            break;
        default:
            Music_Stop();
            break;
        }
        return 0;
    case WM_MOUSEMOVE:
        return Cursor_Set(lParam, wParam);
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
    case WM_MBUTTONDOWN:
    case WM_MBUTTONUP:
        if (GetActiveWindow() == hwnd && g_mode != MODE_MINIMISED && GetTickCount() > g_activatedAt + 500)
            return Mouse_Button(hwnd, msg, lParam, wParam);
        else
            return 1;
    case WM_CHAR:
        if (g_mode != MODE_MINIMISED) {
            return Key_Down(lParam, wParam);
        } else
            return 1;
    case WM_PALETTECHANGED:
        if (wParam == hwnd)
            return 0;
    case WM_QUERYNEWPALETTE:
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
    case WM_COMMAND:
        if (g_mode != MODE_MINIMISED) {
            switch (wParam) {
            case CMD_INFO:
                Key_Down(0, VK_ESCAPE);
                SetFocus(hwnd);
                break;
            case CMD_EXIT:
                PostMessage(hwnd, WM_CLOSE, 0, 0);
                break;
            case CMD_CLOSE:
                Game_End(END_CLOSED);
                break;
            case CMD_SAVE:
            case CMD_SAVE_AS:
                Game_Save(hwnd, wParam);
                break;
            case CMD_LOAD:
            case CMD_NEW:
                Game_New(hwnd, wParam);
                break;
            case CMD_MUSIC:
            case CMD_SOUND:
            case CMD_VERBOSE:
            case CMD_METRIC:
                switch (wParam) {
                case CMD_MUSIC:
                    option = &g_musicOn;
                    break;
                case CMD_SOUND:
                    option = &g_soundOn;
                    break;
                case CMD_VERBOSE:
                    option = &g_verbose;
                    break;
                case CMD_METRIC:
                    option = &g_metric;
                    break;
                }
                if (*option != 0)
                    result = 0;
                else
                    result = 8;
                *option = !*option;
                CheckMenuItem(GetMenu(hwnd), wParam, result);
                if (wParam == CMD_MUSIC && g_musicOn == 0)
                    Music_Stop();
                break;
            case CMD_INTRODUCTION:
            case CMD_INSTRUCTIONS:
            case CMD_ABOUT:
                Help_Command(hwnd, wParam);
                break;
            case CMD_EDIT_RULERS:
                proc = MakeProcInstance((FARPROC)DlgReefRulers, g_instance);
                DialogBox(g_instance, MAKEINTRESOURCE(DLG_REEF_RULERS), hwnd, proc);
                FreeProcInstance(proc);
                break;
            case CMD_VIEW_RULERS:
                proc = MakeProcInstance((FARPROC)DlgPickRulerList, g_instance);
                g_rulerListPicked = DialogBox(g_instance, MAKEINTRESOURCE(DLG_PICK_RULER_LIST), hwnd, proc);
                FreeProcInstance(proc);
                if (g_rulerListPicked >= 0)
                    Title_ShowRulers(g_rulerListPicked);
                break;
            case CMD_FIELD_GUIDE:
                guideProc = MakeProcInstance((FARPROC)DlgFieldGuide, g_instance);
                result = DialogBox(g_instance, MAKEINTRESOURCE(DLG_FIELD_GUIDE), hwnd, guideProc);
                FreeProcInstance(guideProc);
                if (result >= 0) {
                    guideProc = MakeProcInstance((FARPROC)DlgFieldGuidePage, g_instance);
                    DialogBoxParam(g_instance, MAKEINTRESOURCE(DLG_GUIDE_PAGE), hwnd, guideProc,
                        (long)(unsigned)result);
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
    if (mode == MODE_TITLE || mode == MODE_RULERS)
        Title_Stop();
    else if (mode == MODE_PLAYING || mode == MODE_PAUSED || mode == MODE_INFO)
        Game_End(END_EXIT);
    DeleteObject(g_smallFont);
    Dib_Free(g_screenDib);
    Sprites_Free();
    if (g_backdrop != NULL)
        Res_Free(g_backdrop);
    Data_Free();
    DestroyCursor(g_cursorInfo);
    DestroyCursor(g_cursorPlay);
    DestroyCursor(g_cursorHidden);
    if (g_imgRes > HINSTANCE_ERROR)
        FreeLibrary(g_imgRes);
    if (g_fishRes > HINSTANCE_ERROR)
        FreeLibrary(g_fishRes);
    if (g_dataRes > HINSTANCE_ERROR)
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
