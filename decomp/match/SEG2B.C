#include "ODELL.H"

/* 2:0944 */
int far App_RegisterClass(int instance)
{
    WNDCLASS wc;

    wc.style = CS_CLASSDC;
    wc.lpfnWndProc = MainWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = instance;
    wc.hIcon = LoadIcon(wc.hInstance, MAKEINTRESOURCE(ICON_ODELL));
    wc.hCursor = 0;
    wc.hbrBackground = GetStockObject(0);
    wc.lpszMenuName = (char far *)MENU_ODELL;
    wc.lpszClassName = g_appName;
    return RegisterClass(&wc);
}

/* 2:09ae */
int far App_CreateWindow(int instance, int show)
{
    int dc;
    FARPROC proc;

    g_hwnd = CreateWindow(g_appName, g_appName, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        GetSystemMetrics(SM_CXSCREEN) - (GetSystemMetrics(SM_CXBORDER) + SCREEN_W) >> 1,
        GetSystemMetrics(SM_CYSCREEN) - (GetSystemMetrics(SM_CYBORDER) + GetSystemMetrics(SM_CYMENU) + WINDOW_H) >> 1,
        SCREEN_W, GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYBORDER) + GetSystemMetrics(SM_CYMENU) +
        WINDOW_H, 0, 0, instance, NULL);
    if (IsWindow(g_hwnd) != 0) {
        dc = GetDC(g_hwnd);
        if (dc != 0) {
            Pal_Load(PAL_ODELL, 0, dc);
            ReleaseDC(g_hwnd, dc);
        }
        proc = MakeProcInstance((FARPROC)DlgSplash, g_instance);
        DialogBox(g_instance, MAKEINTRESOURCE(DLG_SPLASH), 0, proc);
        FreeProcInstance(proc);
        ShowWindow(g_hwnd, show);
        UpdateWindow(g_hwnd);
        return 1;
    }
    return 0;
}
