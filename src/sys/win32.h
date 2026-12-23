/* win32.h: the port's window system, shaped like Win32. Started in the Endorfun port.
 *
 * The game doesn't see this: it uses win16.h, and w16.c translates. All functions start with w32_ so they can't
 * clash with a real Windows SDK. Handles are pointers; WPARAM, LPARAM and LRESULT are pointer-sized.
 */
#ifndef WIN32_H
#define WIN32_H

#include <stddef.h>
#include <stdint.h>

/* --- types --------------------------------------------------------------------------------- */

typedef int BOOL;
typedef uint8_t BYTE;
typedef uint16_t WORD;
typedef uint32_t DWORD;
typedef int32_t LONG;
typedef unsigned int UINT;
typedef uintptr_t WPARAM;
typedef intptr_t LPARAM;
typedef intptr_t LRESULT;
typedef uintptr_t DWORD_PTR;
typedef intptr_t INT_PTR;
typedef int HFILE;
typedef char *LPSTR;
typedef const char *LPCSTR;
typedef void *LPVOID;
typedef DWORD COLORREF;

typedef struct w32_object *HANDLE;
typedef HANDLE HWND, HDC, HGLOBAL, HPALETTE, HMENU, HINSTANCE, HICON, HCURSOR, HACCEL, HRSRC,
    HGDIOBJ, HBRUSH, HFONT, HPEN, HBITMAP, HMMIO, HRGN, HMODULE;

typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef INT_PTR (*DLGPROC)(HWND, UINT, WPARAM, LPARAM);
typedef uintptr_t UINT_PTR;
typedef void (*TIMERPROC)(HWND, UINT, UINT_PTR, DWORD);
typedef void *FARPROC;

#define TRUE 1
#define FALSE 0
#define HFILE_ERROR (-1)
#define MAX_PATH 260

#define LOWORD(l) ((WORD)((DWORD_PTR)(l) & 0xffff))
#define HIWORD(l) ((WORD)(((DWORD_PTR)(l) >> 16) & 0xffff))
#define MAKELONG(lo, hi) ((LONG)(((WORD)(lo)) | ((DWORD)((WORD)(hi))) << 16))
#define MAKEINTRESOURCE(i) ((LPCSTR)(uintptr_t)(WORD)(i))
#define RGB(r, g, b) ((COLORREF)(((BYTE)(r) | ((WORD)((BYTE)(g)) << 8)) | (((DWORD)(BYTE)(b)) << 16)))
#define GetRValue(c) ((BYTE)(c))
#define GetGValue(c) ((BYTE)((c) >> 8))
#define GetBValue(c) ((BYTE)((c) >> 16))

typedef struct { LONG x, y; } POINT;
typedef struct { LONG cx, cy; } SIZE;
typedef struct { LONG left, top, right, bottom; } RECT;

typedef struct {
    HWND hwnd;
    UINT message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD time;
    POINT pt;
} MSG;

typedef struct {
    HDC hdc;
    BOOL fErase;
    RECT rcPaint;
    BOOL fRestore;
    BOOL fIncUpdate;
    BYTE rgbReserved[32];
} PAINTSTRUCT;

typedef struct {
    UINT style;
    WNDPROC lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    HINSTANCE hInstance;
    HICON hIcon;
    HCURSOR hCursor;
    HBRUSH hbrBackground;
    LPCSTR lpszMenuName;
    LPCSTR lpszClassName;
} WNDCLASS;

typedef WORD ATOM;

typedef struct {
    LONG lfHeight, lfWidth, lfEscapement, lfOrientation, lfWeight;
    BYTE lfItalic, lfUnderline, lfStrikeOut, lfCharSet;
    BYTE lfOutPrecision, lfClipPrecision, lfQuality, lfPitchAndFamily;
    char lfFaceName[32];
} LOGFONT;

typedef struct {
    BYTE peRed, peGreen, peBlue, peFlags;
} PALETTEENTRY;

typedef struct {
    WORD palVersion;
    WORD palNumEntries;
    PALETTEENTRY palPalEntry[1];
} LOGPALETTE;

typedef struct {
    BYTE rgbBlue, rgbGreen, rgbRed, rgbReserved;
} RGBQUAD;

typedef struct {
    DWORD biSize;
    LONG biWidth;
    LONG biHeight;
    WORD biPlanes;
    WORD biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    LONG biXPelsPerMeter;
    LONG biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
} BITMAPINFOHEADER;

typedef struct {
    BITMAPINFOHEADER bmiHeader;
    RGBQUAD bmiColors[1];
} BITMAPINFO;

typedef struct {
    BYTE cBytes;
    BYTE fFixedDisk;
    WORD nErrCode;
    WORD Reserved1;
    WORD Reserved2;
    char szPathName[128];
} OFSTRUCT;

typedef struct {
    DWORD lStructSize;
    HWND hwndOwner;
    HINSTANCE hInstance;
    LPCSTR lpstrFilter;
    LPSTR lpstrCustomFilter;
    DWORD nMaxCustFilter;
    DWORD nFilterIndex;
    LPSTR lpstrFile;
    DWORD nMaxFile;
    LPSTR lpstrFileTitle;
    DWORD nMaxFileTitle;
    LPCSTR lpstrInitialDir;
    LPCSTR lpstrTitle;
    DWORD Flags;
    WORD nFileOffset;
    WORD nFileExtension;
    LPCSTR lpstrDefExt;
    LPARAM lCustData;
    void *lpfnHook;
    LPCSTR lpTemplateName;
} OPENFILENAME;

/* owner-drawn controls */
typedef struct {
    UINT CtlType, CtlID, itemID, itemAction, itemState;
    HWND hwndItem;
    HDC hDC;
    RECT rcItem;
    DWORD_PTR itemData;
} DRAWITEMSTRUCT;
typedef struct {
    UINT CtlType, CtlID, itemID, itemWidth, itemHeight;
    DWORD_PTR itemData;
} MEASUREITEMSTRUCT;

typedef struct {
    LPVOID lpCreateParams;
    HINSTANCE hInstance;
    HMENU hMenu;
    HWND hwndParent;
    int cy, cx, y, x;
    LONG style;
    LPCSTR lpszName;
    LPCSTR lpszClass;
    DWORD dwExStyle;
} CREATESTRUCT;

typedef struct {
    DWORD style;
    DWORD dwExtendedStyle;
    WORD cdit;
    short x, y, cx, cy;
} DLGTEMPLATE;
typedef const DLGTEMPLATE *LPCDLGTEMPLATE;

/* --- constants ----------------------------------------------------------------------------- */

/* messages */
#define SC_KEYMENU 0xF100
#define WM_NCLBUTTONDOWN 0x00A1
#define HTMENU 5
#define WM_INITMENUPOPUP 0x0117
#define WM_CREATE 0x0001
#define WM_DESTROY 0x0002
#define WM_MOVE 0x0003
#define WM_SIZE 0x0005
#define WM_SETFOCUS 0x0007
#define WM_KILLFOCUS 0x0008
#define WM_ENABLE 0x000A
#define WM_SETTEXT 0x000C
#define WM_GETTEXT 0x000D
#define WM_PAINT 0x000F
#define WM_CLOSE 0x0010
#define WM_QUIT 0x0012
#define WM_ERASEBKGND 0x0014
#define WM_ACTIVATEAPP 0x001C
#define WM_DRAWITEM 0x002B
#define WM_SETFONT 0x0030
#define WM_GETFONT 0x0031
#define WM_KEYDOWN 0x0100
#define WM_KEYUP 0x0101
#define WM_CHAR 0x0102
#define WM_INITDIALOG 0x0110
#define WM_COMMAND 0x0111
#define WM_SYSCOMMAND 0x0112
#define WM_TIMER 0x0113
#define WM_HSCROLL 0x0114
#define WM_VSCROLL 0x0115
#define WM_INITMENU 0x0116
#define WM_CTLCOLORMSGBOX 0x0132
#define WM_CTLCOLOREDIT 0x0133
#define WM_CTLCOLORLISTBOX 0x0134
#define WM_CTLCOLORBTN 0x0135
#define WM_CTLCOLORDLG 0x0136
#define WM_CTLCOLORSCROLLBAR 0x0137
#define WM_CTLCOLORSTATIC 0x0138
#define WM_MOUSEMOVE 0x0200
#define WM_LBUTTONDOWN 0x0201
#define WM_LBUTTONUP 0x0202
#define WM_LBUTTONDBLCLK 0x0203
#define WM_RBUTTONDOWN 0x0204
#define WM_RBUTTONUP 0x0205
#define WM_MDIDESTROY 0x0221
#define WM_USER 0x0400
#define PM_REMOVE 0x0001
#define WM_MEASUREITEM 0x002C
#define SIZE_RESTORED 0
#define SIZE_MAXIMIZED 2
#define WM_NULL 0x0000
#define WM_GETTEXTLENGTH 0x000E
#define WM_GETDLGCODE 0x0087
#define WM_COMPAREITEM 0x0039
#define WM_VKEYTOITEM 0x002E
#define WM_CHARTOITEM 0x002F
#define WM_QUERYDRAGICON 0x0037
#define MK_LBUTTON 0x0001
#define MK_RBUTTON 0x0002

/* keys */
#define VK_F10 0x79
#define VK_BACK 0x08
#define VK_TAB 0x09
#define VK_RETURN 0x0D
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_MENU 0x12
#define VK_PAUSE 0x13
#define VK_ESCAPE 0x1B
#define VK_SPACE 0x20
#define VK_PRIOR 0x21
#define VK_NEXT 0x22
#define VK_END 0x23
#define VK_HOME 0x24
#define VK_LEFT 0x25
#define VK_NUMPAD2 0x62
#define VK_NUMPAD4 0x64
#define VK_NUMPAD6 0x66
#define VK_NUMPAD8 0x68
#define VK_UP 0x26
#define VK_RIGHT 0x27
#define VK_DOWN 0x28
#define VK_INSERT 0x2D
#define VK_DELETE 0x2E
#define VK_F1 0x70
#define VK_F4 0x73

/* windows */
#define WS_POPUP 0x80000000
#define WS_CHILD 0x40000000
#define WS_VISIBLE 0x10000000
#define WS_CAPTION 0x00C00000
#define WS_SYSMENU 0x00080000
#define WS_THICKFRAME 0x00040000
#define WS_CLIPCHILDREN 0x02000000
#define WS_BORDER 0x00800000
#define CW_USEDEFAULT ((int)0x80000000)
#define SW_HIDE 0
#define SW_SHOWNORMAL 1
#define SW_SHOWMAXIMIZED 3
#define SW_SHOW 5
#define CS_DBLCLKS 0x0008
#define SW_MAXIMIZE 3
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define WS_GROUP 0x00020000
#define WS_TABSTOP 0x00010000
#define WS_DLGFRAME 0x00400000
#define WS_VSCROLL 0x00200000
#define WS_DISABLED 0x08000000
#define WS_EX_DLGMODALFRAME 0x00000001
#define WS_EX_CLIENTEDGE 0x00000200
#define SW_SHOWNA 8
#define SW_SHOWNOACTIVATE 4
#define SM_CXBORDER 5
#define SM_CYBORDER 6
#define SM_CYCAPTION 4
#define SM_CXVSCROLL 2
#define SM_CYHSCROLL 3
#define SM_CYMENU 15
#define SM_CXDLGFRAME 7
#define SM_CYDLGFRAME 8

/* menus */
#define MF_POPUP 0x0010
#define MF_HELP 0x4000          /* on a menu bar: at the right end */
#define MF_SEPARATOR 0x0800
#define MF_END 0x0080
#define MF_GRAYED 0x0001
#define MF_DISABLED 0x0002
#define MF_UNCHECKED 0x0000
#define MF_CHECKED 0x0008
#define MF_BYCOMMAND 0x0000
#define MF_BYPOSITION 0x0400

/* dialogs and message boxes */
#define MB_OK 0x0000
#define MB_YESNO 0x0004
#define MB_ICONQUESTION 0x0020
#define MB_ICONEXCLAMATION 0x0030
#define IDOK 1
#define IDCANCEL 2
#define IDYES 6
#define IDNO 7
#define RT_DIALOG MAKEINTRESOURCE(5)
#define DS_ABSALIGN 0x01
#define DS_SETFONT 0x40
#define DS_MODALFRAME 0x80
#define DS_CENTER 0x0800
#define DM_GETDEFID 0x0400
#define DC_HASDEFID 0x534B
#define DLGC_WANTARROWS 0x0001
#define DLGC_WANTTAB 0x0002
#define DLGC_WANTALLKEYS 0x0004
#define DLGC_HASSETSEL 0x0008
#define DLGC_DEFPUSHBUTTON 0x0010
#define DLGC_UNDEFPUSHBUTTON 0x0020
#define DLGC_RADIOBUTTON 0x0040
#define DLGC_WANTCHARS 0x0080
#define DLGC_STATIC 0x0100
#define DLGC_BUTTON 0x2000
#define IDABORT 3
#define IDRETRY 4
#define IDIGNORE 5
#define MB_TYPEMASK 0xF

/* controls */
#define BS_PUSHBUTTON 0x0
#define BS_DEFPUSHBUTTON 0x1
#define BS_AUTOCHECKBOX 0x3
#define BS_RADIOBUTTON 0x4
#define BS_AUTO3STATE 0x6
#define BS_GROUPBOX 0x7
#define BS_AUTORADIOBUTTON 0x9
#define BS_OWNERDRAW 0xB
#define BS_LEFTTEXT 0x20
#define BST_PUSHED 4
#define BST_FOCUS 8
#define BM_GETCHECK 0x00F0
#define BM_SETCHECK 0x00F1
#define BM_GETSTATE 0x00F2
#define BM_SETSTATE 0x00F3
#define BM_SETSTYLE 0x00F4
#define BM_CLICK 0x00F5
#define BN_CLICKED 0
#define SS_LEFT 0x0
#define SS_CENTER 0x1
#define SS_RIGHT 0x2
#define SS_ICON 0x3
#define SS_BLACKRECT 0x4
#define SS_GRAYRECT 0x5
#define SS_WHITERECT 0x6
#define SS_BLACKFRAME 0x7
#define SS_GRAYFRAME 0x8
#define SS_WHITEFRAME 0x9
#define SS_SIMPLE 0xB
#define SS_LEFTNOWORDWRAP 0xC
#define SS_NOPREFIX 0x80
#define LBS_NOTIFY 0x0001
#define LBS_SORT 0x0002
#define LBS_OWNERDRAWFIXED 0x0010
#define LBS_OWNERDRAWVARIABLE 0x0020
#define LBS_HASSTRINGS 0x0040
#define LB_ADDSTRING 0x0180
#define LB_INSERTSTRING 0x0181
#define LB_DELETESTRING 0x0182
#define LB_RESETCONTENT 0x0184
#define LB_SETCURSEL 0x0186
#define LB_GETCURSEL 0x0188
#define LB_GETTEXT 0x0189
#define LB_GETCOUNT 0x018B
#define LB_DIR 0x018D
#define LB_GETITEMDATA 0x0199
#define LB_SETITEMDATA 0x019A
#define LB_GETTEXTLEN 0x018A
#define LB_SELECTSTRING 0x018C
#define LB_GETTOPINDEX 0x018E
#define LB_FINDSTRING 0x018F
#define LB_SETTOPINDEX 0x0197
#define LB_SETITEMHEIGHT 0x01A0
#define LB_GETITEMHEIGHT 0x01A1
#define LB_FINDSTRINGEXACT 0x01A2
#define LB_ERR (-1)
#define LBN_SELCHANGE 1
#define LBN_DBLCLK 2
#define LBN_SETFOCUS 4
#define LBN_KILLFOCUS 5
#define CBS_SORT 0x0100
#define CB_GETLBTEXT 0x0148
#define CB_ADDSTRING 0x0143
#define CB_GETCURSEL 0x0147
#define CB_RESETCONTENT 0x014B
#define CB_SETCURSEL 0x014E
#define CB_FINDSTRINGEXACT 0x0158
#define CB_INSERTSTRING 0x014A
#define CB_SETITEMDATA 0x0151
#define CB_GETITEMDATA 0x0150
#define CB_DELETESTRING 0x0144
#define CB_GETCOUNT 0x0146
#define CB_GETLBTEXTLEN 0x0149
#define CB_FINDSTRING 0x014C
#define CB_SELECTSTRING 0x014D
#define CB_SHOWDROPDOWN 0x014F
#define CB_GETDROPPEDSTATE 0x0157
#define CB_ERR (-1)
#define CBN_SELCHANGE 1
#define CBN_SELENDOK 9
#define CBN_SELENDCANCEL 10
#define CBN_DROPDOWN 7
#define CBN_CLOSEUP 8
#define ES_AUTOHSCROLL 0x0080
#define EM_LIMITTEXT 0x00C5
#define EM_GETSEL 0x00B0
#define EM_SETSEL 0x00B1
#define EN_CHANGE 0x0300
#define SBS_VERT 1
#define SBM_SETPOS 0x00E0
#define SBM_GETPOS 0x00E1
#define SBM_SETRANGE 0x00E2
#define SBM_GETRANGE 0x00E3
#define SBM_SETRANGEREDRAW 0x00E6
#define SB_CTL 2
#define SB_THUMBPOSITION 4
#define SB_THUMBTRACK 5
#define SB_ENDSCROLL 8
#define SB_LINEUP 0
#define SB_LINEDOWN 1
#define SB_PAGEUP 2
#define SB_PAGEDOWN 3
#define SB_TOP 6
#define SB_BOTTOM 7
#define ODT_LISTBOX 2
#define ODT_BUTTON 4
#define ODA_DRAWENTIRE 1
#define ODS_SELECTED 0x0001
#define ODS_FOCUS 0x0010
#define ODS_DISABLED 0x0004

/* drawing */
#define DIB_PAL_COLORS 1
#define WHITE_BRUSH 0
#define NULL_BRUSH 5
#define WHITE_PEN 6
#define BLACK_PEN 7
#define NULL_PEN 8
#define SYSTEM_FONT 13
#define PS_NULL 5
#define DT_BOTTOM 0x0008
#define TRANSPARENT 1
#define OPAQUE 2
#define DT_TOP 0x0000
#define DT_LEFT 0x0000
#define DT_CENTER 0x0001
#define DT_RIGHT 0x0002
#define DT_VCENTER 0x0004
#define DT_WORDBREAK 0x0010
#define DT_SINGLELINE 0x0020
#define DT_NOPREFIX 0x0800
#define DT_CALCRECT 0x0400
#define IDC_WAIT MAKEINTRESOURCE(32514)
#define DEFAULT_PALETTE 15
#define DIB_PAL_INDICES 2
#define PS_SOLID 0
#define FW_BOLD 700

/* files */
#define OF_READ 0x0000
#define OFN_OVERWRITEPROMPT 0x00000002
#define OFN_FILEMUSTEXIST 0x00001000
#define OF_CREATE 0x1000
#define OF_EXIST 0x4000

/* --- functions ----------------------------------------------------------------------------- */

HDC w32_BeginPaint(HWND, PAINTSTRUCT *);
DWORD w32_CheckMenuItem(HMENU, UINT, UINT);
BOOL w32_ClientToScreen(HWND, POINT *);
HPALETTE w32_CreatePalette(const LOGPALETTE *);
HWND w32_CreateWindowEx(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID);
BOOL w32_DeleteObject(HGDIOBJ);
BOOL w32_DestroyWindow(HWND);
int w32_DrawText(HDC, LPCSTR, int, RECT *, UINT);
BOOL w32_EnableMenuItem(HMENU, UINT, UINT);
BOOL w32_EndPaint(HWND, const PAINTSTRUCT *);
int w32_FillRect(HDC, const RECT *, HBRUSH);
BOOL w32_GetClientRect(HWND, RECT *);
BOOL w32_GetCursorPos(POINT *);
HDC w32_GetDC(HWND);
HWND w32_GetDlgItem(HWND, int);
INT_PTR w32_DialogBoxParam(HINSTANCE, LPCSTR, HWND, DLGPROC, LPARAM);
BOOL w32_EndDialog(HWND, INT_PTR);
HWND w32_GetDesktopWindow(void);
short w32_GetKeyState(int);
HMENU w32_GetMenu(HWND);
BOOL w32_GetOpenFileName(OPENFILENAME *);
BOOL w32_GetSaveFileName(OPENFILENAME *);
HGDIOBJ w32_GetStockObject(int);
BOOL w32_GetTextExtentPoint32(HDC, LPCSTR, int, SIZE *);
BOOL w32_GetWindowRect(HWND, RECT *);
BOOL w32_InvalidateRect(HWND, const RECT *, BOOL);
int w32_MessageBox(HWND, LPCSTR, LPCSTR, UINT);
BOOL w32_MoveWindow(HWND, int, int, int, int, BOOL);
HFILE w32_OpenFile(LPCSTR, OFSTRUCT *, UINT);
UINT w32_RealizePalette(HDC);
int w32_ReleaseDC(HWND, HDC);
HGDIOBJ w32_SelectObject(HDC, HGDIOBJ);
HPALETTE w32_SelectPalette(HDC, HPALETTE, BOOL);
LRESULT w32_SendMessage(HWND, UINT, WPARAM, LPARAM);
int w32_SetBkMode(HDC, int);
HWND w32_SetFocus(HWND);
COLORREF w32_SetTextColor(HDC, COLORREF);
int w32_StretchDIBits(HDC, int, int, int, int, int, int, int, int, const void *, const BITMAPINFO *, UINT, DWORD);
int w32__lclose(HFILE);
HFILE w32__lcreat(LPCSTR, int);
LONG w32__llseek(HFILE, LONG, int);
HFILE w32__lopen(LPCSTR, int);
UINT w32__lread(HFILE, void *, UINT);
UINT w32__lwrite(HFILE, const void *, UINT);
DWORD w32_timeGetTime(void);
BOOL w32_DeleteDC(HDC);
UINT w32_GetNearestPaletteIndex(HPALETTE, COLORREF);
HWND w32_GetActiveWindow(void);
BOOL w32_UnionRect(RECT *, const RECT *, const RECT *);
BOOL w32_IntersectRect(RECT *, const RECT *, const RECT *);
BOOL w32_PeekMessage(MSG *, HWND, UINT, UINT, UINT);
BOOL w32_TranslateMessage(const MSG *);
LRESULT w32_DispatchMessage(const MSG *);
void w32_PostQuitMessage(int);
BOOL w32_IsDialogMessage(HWND, MSG *);
HMENU w32_LoadMenu(HINSTANCE, LPCSTR);
BOOL w32_OffsetRect(RECT *, int, int);
HWND w32_GetFocus(void);
BOOL w32_PostMessage(HWND, UINT, WPARAM, LPARAM);
HICON w32_LoadIcon(HINSTANCE, LPCSTR);
ATOM w32_RegisterClass(const WNDCLASS *);
LRESULT w32_DefWindowProc(HWND, UINT, WPARAM, LPARAM);
BOOL w32_ShowWindow(HWND, int);
BOOL w32_UpdateWindow(HWND);
BOOL w32_SetWindowText(HWND, LPCSTR);
BOOL w32_CheckDlgButton(HWND, int, UINT);
HBRUSH w32_CreateSolidBrush(COLORREF);
int w32_GetScrollPos(HWND, int);
DWORD w32_GetSysColor(int);
BOOL w32_ScreenToClient(HWND, POINT *);
LRESULT w32_SendDlgItemMessage(HWND, int, UINT, WPARAM, LPARAM);
int w32_SetScrollPos(HWND, int, int, BOOL);
BOOL w32_SetScrollRange(HWND, int, int, int, BOOL);
BOOL w32_TextOut(HDC, int, int, LPCSTR, int);
BOOL w32_AdjustWindowRectEx(RECT *, DWORD, BOOL, DWORD);
INT_PTR w32_DialogBoxIndirectParam(HINSTANCE, LPCDLGTEMPLATE, HWND, DLGPROC, LPARAM);
HFONT w32_CreateFont(int, int, int, int, int, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, LPCSTR);
HPEN w32_CreatePen(int, int, COLORREF);
LRESULT w32_DefDlgProc(HWND, UINT, WPARAM, LPARAM);
BOOL w32_DrawIcon(HDC, int, int, HICON);
BOOL w32_EnableWindow(HWND, BOOL);
UINT w32_GetDlgItemText(HWND, int, LPSTR, int);
HWND w32_GetNextDlgTabItem(HWND, HWND, BOOL);
HANDLE w32_GetProp(HWND, LPCSTR);
int w32_GetSystemMetrics(int);
HDC w32_GetWindowDC(HWND);
int w32_GetWindowText(HWND, LPSTR, int);
int w32_GetWindowTextLength(HWND);
BOOL w32_IsWindow(HWND);
BOOL w32_IsWindowEnabled(HWND);
BOOL w32_IsWindowVisible(HWND);
BOOL w32_LineTo(HDC, int, int);
BOOL w32_MessageBeep(UINT);
BOOL w32_MoveToEx(HDC, int, int, POINT *);
int w32_MulDiv(int, int, int);
HANDLE w32_RemoveProp(HWND, LPCSTR);
COLORREF w32_SetBkColor(HDC, COLORREF);
HWND w32_SetCapture(HWND);
BOOL w32_ReleaseCapture(void);
HWND w32_GetCapture(void);
BOOL w32_SetDlgItemText(HWND, int, LPCSTR);
BOOL w32_SetProp(HWND, LPCSTR, HANDLE);

#endif
