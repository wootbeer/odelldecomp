#include "ODELL.H"

/* 2:0944 */
int far App_RegisterClass(int instance)
{
    WNDCLASS wc;

    wc.style = 64;
    wc.lpfnWndProc = MainWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = instance;
    wc.hIcon = LoadIcon(wc.hInstance, MAKEINTRESOURCE(101));
    wc.hCursor = 0;
    wc.hbrBackground = GetStockObject(0);
    wc.lpszMenuName = (char far *)102;
    wc.lpszClassName = g_appName;
    return RegisterClass(&wc);
}

/* 2:09ae */
int far App_CreateWindow(int instance, int show)
{
    int dc;
    FARPROC proc;

    g_hwnd = CreateWindow(g_appName, g_appName, 0xca0000, GetSystemMetrics(0) - (GetSystemMetrics(5) + 512) >> 1,
        GetSystemMetrics(1) - (GetSystemMetrics(6) + GetSystemMetrics(15) + 342) >> 1, 512,
        GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15) + 342, 0, 0, instance, NULL);
    if (IsWindow(g_hwnd) != 0) {
        dc = GetDC(g_hwnd);
        if (dc != 0) {
            Pal_Load(133, 0, dc);
            ReleaseDC(g_hwnd, dc);
        }
        proc = MakeProcInstance((FARPROC)DlgSplash, g_instance);
        DialogBox(g_instance, MAKEINTRESOURCE(143), 0, proc);
        FreeProcInstance(proc);
        ShowWindow(g_hwnd, show);
        UpdateWindow(g_hwnd);
        return 1;
    }
    return 0;
}
