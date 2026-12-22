#include "ODELL.H"

/* 2:0944 */
int far App_RegisterClass(int a_6)
{
    WNDCLASS v_1c;

    v_1c.style = 64;
    v_1c.lpfnWndProc = MainWndProc;
    v_1c.cbClsExtra = 0;
    v_1c.cbWndExtra = 0;
    v_1c.hInstance = a_6;
    v_1c.hIcon = LoadIcon(v_1c.hInstance, MAKEINTRESOURCE(101));
    v_1c.hCursor = 0;
    v_1c.hbrBackground = GetStockObject(0);
    v_1c.lpszMenuName = (char far *)102;
    v_1c.lpszClassName = g_0cfe;
    return RegisterClass(&v_1c);
}

/* 2:09ae */
int far App_CreateWindow(int a_6, int a_8)
{
    int v_4;
    FARPROC v_8;

    g_hwnd = CreateWindow(g_0cfe, g_0cfe, 0xca0000, GetSystemMetrics(0) - (GetSystemMetrics(5) + 512) >> 1, GetSystemMetrics(1) - (GetSystemMetrics(6) + GetSystemMetrics(15) + 342) >> 1, 512, GetSystemMetrics(4) + GetSystemMetrics(6) + GetSystemMetrics(15) + 342, 0, 0, a_6, NULL);
    if (IsWindow(g_hwnd) != 0) {
        v_4 = GetDC(g_hwnd);
        if (v_4 != 0) {
            Pal_Load(133, 0, v_4);
            ReleaseDC(g_hwnd, v_4);
        }
        v_8 = MakeProcInstance((FARPROC)DlgSplash, g_0d06);
        DialogBox(g_0d06, MAKEINTRESOURCE(143), 0, v_8);
        FreeProcInstance(v_8);
        ShowWindow(g_hwnd, a_8);
        UpdateWindow(g_hwnd);
        return 1;
    }
    return 0;
}
