#include "odell.h"

i32 g_0056 = 0;
char g_0caa[2];

/* 2:0000 */
i16  WinMain(u16 a_e, u16 a_c, char *a_8, i16 a_6)
{
    i16 v_4;
    i32 v_8;
    MSG v_1a;
    LOGFONT v_4c;

    g_0cae = LoadLibrary("IMGRES.DLL");
    g_0d02 = LoadLibrary("FISHRES.DLL");
    g_0d04 = LoadLibrary("DATARES.DLL");
    g_0cf0 = NULL;
    g_0094 = 0;
    g_0d06 = a_e;
    g_0cfe = "Odell Down Under";
    if (a_c == 0 && App_RegisterClass(g_0d06) == 0)
        return 1;
    g_0cf0 = Dib_Create(512, 342);
    v_4c.lfHeight = 10;
    v_4c.lfWidth = 0;
    v_4c.lfEscapement = 0;
    v_4c.lfOrientation = 0;
    v_4c.lfWeight = 100;
    v_4c.lfItalic = 0;
    v_4c.lfUnderline = 0;
    v_4c.lfStrikeOut = 0;
    v_4c.lfCharSet = 0;
    v_4c.lfOutPrecision = 4;
    v_4c.lfClipPrecision = 0;
    v_4c.lfQuality = 2;
    v_4c.lfPitchAndFamily = 32;
    strncpy(v_4c.lfFaceName, "Arial", 31);
    g_0cfa = CreateFontIndirect(&v_4c);
    srand((i16)time(NULL));
    Music_Init();
    g_0cf6 = 1;
    g_0cf4 = 1;
    g_0ca4 = 0;
    g_0ca2 = LoadCursor(0, MAKEINTRESOURCE(0x7f00));
    SetCursor(g_0ca2);
    g_0c9e = LoadCursor(a_e, MAKEINTRESOURCE(101));
    g_0c9c = LoadCursor(a_e, MAKEINTRESOURCE(102));
    g_0ca0 = LoadCursor(a_e, MAKEINTRESOURCE(103));
    while (PeekMessage(&v_1a, 0, 0, 0, 1) != 0) {
    }
    g_0ca6 = NULL;
    App_CreateWindow(a_e, a_6);
    Sprites_Init();
    Data_Load();
    Grid_Init();
    sub_10_0000(0, 0);
    v_8 = GetTickCount();
    v_4 = 0;
    while (v_4 == 0) {
        if (PeekMessage(&v_1a, 0, 0, 0, 1) != 0) {
            if (v_1a.message == 18)
                v_4 = 1;
            else {
                TranslateMessage(&v_1a);
                DispatchMessage(&v_1a);
            }
        } else if (g_0cac != 5) {
            Music_Pump();
            switch (g_0cac) {
            case 0:
            case 1:
                Title_Tick();
                break;
            case 2:
                if (GetTickCount() > v_8) {
                    g_0c98 = 0;
                    v_8 = GetTickCount() + 50;
                    if (port_rewinding()) {
                        Rewind_Step(1);
                        v_8 = GetTickCount() + 120;
                        break;
                    }
                    Game_Tick();
                    Rewind_Note();
                    if (g_0c98 != 0)
                        Game_End(3);
                }
                break;
            case 4:
                sub_7_0f2b(g_hwnd);
                break;
            default:
                break;
            }
        }
    }
    return v_1a.wParam;
}

/* 2:025e */
LRESULT MainWndProc(HWND a_e, UINT a_c, WPARAM a_a, LPARAM a_6)
{
    FARPROC v_6;
    FARPROC v_a;
    i16 *v_e;
    i16 v_10;
    i16 v_12;
    i16 v_14;
    i16 v_16;

    v_16 = g_0cac;
    switch (a_c) {
    case 15:
{ RECT v_22; PAINTSTRUCT v_42;
        g_4712 = 0;
        v_12 = BeginPaint(a_e, &v_42);
        if (g_0cac == 5)
            v_16 = g_0c96;
        if (v_16 != 0 && v_16 != 1) {
            if (g_0cf0 != NULL) {
                if (g_stage != NULL) {
                    v_22.top = v_22.left = 0;
                    v_22.bottom = 320;
                    v_22.right = 512;
                    Stage_Draw(g_stage, g_0cf0, g_0ca6, v_12, 1, &v_22);
                } else
                    Dib_Show(v_12, g_0cf0, 0, 0, 0, 0, 512, 320);
            }
            Status_Draw(v_12, 1);
        } else if (g_0cf0 != NULL)
            Dib_Show(v_12, g_0cf0, 0, 0, 0, 0, 512, 342);
        EndPaint(a_e, &v_42);
        g_4712 = 0;
        } break;
    case 1:
        sub_5_0912(a_e);
        return 0;
    case 16:
        if (g_0cac == 5)
            v_16 = g_0c96;
        App_Cleanup(v_16);
        DestroyWindow(a_e);
        return 0;
    case 2:
        PostQuitMessage(0);
        return 0;
    case 28:
        if (a_a != 0) {
            if (g_0cac == 5) {
                g_0cac = g_0c96;
                g_0056 = GetTickCount();
            }
        } else {
            g_0c96 = g_0cac;
            Music_Stop();
            g_0cac = 5;
        }
        return 0;
    case 953:
        switch (a_a) {
        case 4:
            if (Music_Pump() == 0)
                Music_Stop();
            break;
        case 1:
            sub_5_0f2c();
            break;
        default:
            Music_Stop();
            break;
        }
        return 0;
    case 512:
        return Cursor_Set(a_6, a_a);
    case 513:
    case 514:
    case 516:
    case 517:
    case 519:
    case 520:
        if (GetActiveWindow() == a_e && g_0cac != 5 && GetTickCount() > g_0056 + 500)
            return sub_7_0e60(a_e, a_c, a_6, a_a);
        else
            return 1;
    case 258:
        if (g_0cac != 5) {
            return Key_Down(a_6, a_a);
        } else
            return 1;
    case 785:
        if (a_a == a_e)
            return 0;
    case 783:
        if (g_0094 != 0) {
            v_12 = GetDC(a_e);
            SelectPalette(v_12, g_0094, 0);
            v_14 = RealizePalette(v_12);
            ReleaseDC(a_e, v_12);
            if (v_14 > 0) {
                InvalidateRect(a_e, NULL, 1);
                return 1;
            }
        }
        return 0;
    case 273:
        if (g_0cac != 5) {
            switch (a_a) {
            case 0x1388:
                Key_Down(0, 27);
                SetFocus(a_e);
                break;
            case 105:
                PostMessage(a_e, 16, 0, 0);
                break;
            case 109:
                Game_End(3);
                break;
            case 104:
            case 120:
                Game_Save(a_e, a_a);
                break;
            case 101:
            case 108:
                Game_New(a_e, a_a);
                break;
            case 115:
            case 116:
            case 119:
            case 121:
                switch (a_a) {
                case 115:
                    v_e = &g_0cf8;
                    break;
                case 116:
                    v_e = &g_0cf6;
                    break;
                case 119:
                    v_e = &g_0cf4;
                    break;
                case 121:
                    v_e = &g_0ca4;
                    break;
                }
                if (*v_e != 0)
                    v_10 = 0;
                else
                    v_10 = 8;
                *v_e = !*v_e;
                CheckMenuItem(GetMenu(a_e), a_a, v_10);
                if (a_a == 115 && g_0cf8 == 0)
                    Music_Stop();
                break;
            case 110:
            case 111:
            case 114:
                sub_2_160e(a_e, a_a);
                break;
            case 112:
                v_a = MakeProcInstance((FARPROC)DlgReefRulers, g_0d06);
                DialogBox(g_0d06, MAKEINTRESOURCE(108), a_e, v_a);
                FreeProcInstance(v_a);
                break;
            case 117:
                v_a = MakeProcInstance((FARPROC)DlgPickRulerList, g_0d06);
                g_0c94 = DialogBox(g_0d06, MAKEINTRESOURCE(110), a_e, v_a);
                FreeProcInstance(v_a);
                if (g_0c94 >= 0)
                    sub_10_0141(g_0c94);
                break;
            case 113:
                v_6 = MakeProcInstance((FARPROC)DlgFieldGuide, g_0d06);
                v_10 = DialogBox(g_0d06, MAKEINTRESOURCE(123), a_e, v_6);
                FreeProcInstance(v_6);
                if (v_10 >= 0) {
                    v_6 = MakeProcInstance((FARPROC)DlgFieldGuidePage, g_0d06);
                    DialogBoxParam(g_0d06, MAKEINTRESOURCE(125), a_e, v_6, (i32)(u16)v_10);
                    FreeProcInstance(v_6);
                }
                break;
            default:
                if (port_command(a_a) != 0)
                    break;
                return DefWindowProc(a_e, a_c, a_a, a_6);
            }
        }
        return 0;
    default: return DefWindowProc(a_e, a_c, a_a, a_6);
    }
 return 0;
}

/* 2:0795 */
void App_Cleanup(i16 a_6)
{
    i16 v_4;

    Music_Stop();
    sub_5_0c44();
    if (a_6 == 0 || a_6 == 1)
        sub_10_0101();
    else if (a_6 == 2 || a_6 == 3 || a_6 == 4)
        Game_End(0);
    DeleteObject(g_0cfa);
    Dib_Free(g_0cf0);
    sub_8_19ee();
    if (g_0ca6 != NULL)
        Res_Free(g_0ca6);
    sub_7_0365();
    DestroyCursor(g_0c9e);
    DestroyCursor(g_0c9c);
    DestroyCursor(g_0ca0);
    if (g_0cae > 32)
        FreeLibrary(g_0cae);
    if (g_0d02 > 32)
        FreeLibrary(g_0d02);
    if (g_0d04 > 32)
        FreeLibrary(g_0d04);
    if (IsWindow(g_hwnd) != 0) {
        v_4 = GetDC(g_hwnd);
        if (v_4 != 0) {
            Pal_Free(v_4);
            ReleaseDC(g_hwnd, v_4);
        }
    }
}

/* 2:0890 */
i32 Time_Ticks60(void)
{
    return (i32)(GetTickCount() * 6) / 100;
}

/* 2:08bd */
void *sub_2_08bd(i16 a_6)
{
    void *v_6;

    v_6 = GlobalLock(a_6);
    if (a_6 == 0 || v_6 == NULL)
        ;
    else
        ;
    return v_6;
}

/* 2:08f5 */
void *sub_2_08f5(i16 a_6)
{
    void *v_6;

    v_6 = LockResource(a_6);
    if (a_6 == 0 || v_6 == NULL)
        ;
    else
        ;
    return v_6;
}

/* 2:092d */
void sub_2_092d(i16 a_6)
{
    SetCursor(a_6);
}
