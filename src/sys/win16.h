/* win16.h: the part of Windows 3.1 that the game uses.
 *
 * int was 16 bits, so the game's types are i16, u16 and i32, and handles are 16-bit numbers. Only pointers, and
 * LPARAM, which can carry one, have the machine's width. The names are macros for the w16_ functions in w16.c, so they
 * can't clash with a real Windows SDK.
 */
#ifndef WIN16_H
#define WIN16_H

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef int16_t i16;
typedef uint16_t u16;
typedef int32_t i32;
typedef uint32_t u32;
typedef uint8_t u8;

typedef u16 HANDLE, HWND, HDC, HGLOBAL, HPALETTE, HMENU, HINSTANCE, HICON, HCURSOR, HRSRC, HGDIOBJ, HBRUSH, HFONT,
    HPEN, UINT, WPARAM, WORD;
typedef i16 BOOL, HFILE;
typedef u8 BYTE;
typedef u32 DWORD, COLORREF;
typedef i32 LONG;
typedef intptr_t LPARAM;
typedef i32 LRESULT;
typedef char *LPSTR;
typedef const char *LPCSTR;
typedef void *FARPROC;
typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);

typedef struct { i16 x, y; } POINT;
typedef struct { i16 left, top, right, bottom; } RECT;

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
} PAINTSTRUCT;

typedef struct {
    UINT style;
    WNDPROC lpfnWndProc;
    i16 cbClsExtra, cbWndExtra;
    HINSTANCE hInstance;
    HICON hIcon;
    HCURSOR hCursor;
    HBRUSH hbrBackground;
    LPCSTR lpszMenuName, lpszClassName;
} WNDCLASS;

typedef struct {
    i16 lfHeight, lfWidth, lfEscapement, lfOrientation, lfWeight;
    BYTE lfItalic, lfUnderline, lfStrikeOut, lfCharSet, lfOutPrecision, lfClipPrecision, lfQuality, lfPitchAndFamily;
    char lfFaceName[32];
} LOGFONT;

typedef struct {
    i16 tmHeight, tmAscent, tmDescent, tmInternalLeading, tmExternalLeading, tmAveCharWidth, tmMaxCharWidth, tmWeight;
} TEXTMETRIC;

typedef struct {
    DWORD biSize;
    LONG biWidth, biHeight;
    WORD biPlanes, biBitCount;
    DWORD biCompression, biSizeImage;
    LONG biXPelsPerMeter, biYPelsPerMeter;
    DWORD biClrUsed, biClrImportant;
} BITMAPINFOHEADER;

typedef struct {
    UINT CtlType, CtlID, itemID, itemAction, itemState;
    HWND hwndItem;
    HDC hDC;
    RECT rcItem;
    LPARAM itemData;
} DRAWITEMSTRUCT;

typedef struct {
    UINT CtlType, CtlID, itemID, itemWidth, itemHeight;
    LPARAM itemData;
} MEASUREITEMSTRUCT;

typedef struct {
    DWORD lStructSize;
    HWND hwndOwner;
    LPCSTR lpstrFilter;
    DWORD nFilterIndex;
    LPSTR lpstrFile;
    DWORD nMaxFile;
    LPSTR lpstrFileTitle;
    DWORD nMaxFileTitle;
    DWORD Flags;
    LPCSTR lpstrDefExt;
} OPENFILENAME;

typedef struct { WORD nErrCode; char szPathName[128]; } OFSTRUCT;

typedef struct {
    LPARAM dwCallback;
    UINT wDeviceID;
    LPCSTR lpstrDeviceType, lpstrElementName, lpstrAlias;
} MCI_OPEN_PARMS;
typedef struct { LPARAM dwCallback; DWORD dwFrom, dwTo; } MCI_PLAY_PARMS;
typedef struct { LPARAM dwCallback; DWORD dwReturn, dwItem, dwTrack; } MCI_STATUS_PARMS;

#define API(ret, name, args) ret w16_##name args;
#include "w16_api.h"
#undef API

/* the C run-time's, as Borland's was */
i16 bc_rand(void);
void bc_srand(u16 seed);
char *bc_itoa(i16 v, char *buf, int radix);
char *bc_ltoa(i32 v, char *buf, int radix);

#ifndef W16_IMPL             /* w16.c has its own names for all this */

typedef struct { BYTE peRed, peGreen, peBlue, peFlags; } PALETTEENTRY;
typedef struct {
    WORD palVersion, palNumEntries;
    PALETTEENTRY palPalEntry[1];
} LOGPALETTE;

#define LOWORD(l) ((u16)(l))
#define HIWORD(l) ((u16)((u32)(l) >> 16))
#define MAKELONG(lo, hi) ((i32)((u32)(u16)(lo) | (u32)(u16)(hi) << 16))
#define MAKEINTRESOURCE(i) ((LPSTR)(uintptr_t)(u16)(i))
#define RGB(r, g, b) ((COLORREF)((u32)(u8)(r) | (u32)(u8)(g) << 8 | (u32)(u8)(b) << 16))
#define PALETTEINDEX(i) ((COLORREF)(0x01000000 | (u32)(u16)(i)))
#define WinMain game_WinMain     /* the port has its own main */
#define TRUE 1
#define FALSE 0

/* what Windows 3.1 called them, where the game uses the name */
#define LB_ADDSTRING 0x401
#define LB_GETTEXT 0x40a
#define LB_GETCOUNT 0x40c
#define BM_GETCHECK 0x400
#define OF_EXIST 0x4000
#define MCI_OPEN 0x803
#define MCI_CLOSE 0x804
#define MCI_PLAY 0x806
#define MCI_STOP 0x808
#define MCI_STATUS 0x814
#define MCI_NOTIFY 1
#define MCI_WAIT 2
#define MCI_FROM 4
#define MCI_STATUS_ITEM 0x100
#define MCI_OPEN_ELEMENT 0x200
#define MCI_OPEN_TYPE 0x2000
#define MCI_STATUS_POSITION 2
#define BLACK_PEN 7
#define BM_SETCHECK 0x401
#define CBN_DBLCLK 2
#define CBN_SELCHANGE 1
#define CB_ADDSTRING 0x403
#define CB_GETCURSEL 0x407
#define CB_SETCURSEL 0x40e
#define COLOR_GRAYTEXT 17
#define COLOR_HIGHLIGHT 13
#define COLOR_HIGHLIGHTTEXT 14
#define COLOR_WINDOW 5
#define CS_CLASSDC 0x40
#define CTLCOLOR_BTN 3
#define CTLCOLOR_DLG 4
#define CTLCOLOR_STATIC 6
#define DIB_PAL_COLORS 1
#define DT_CENTER 1
#define DT_EXPANDTABS 0x40
#define DT_EXTERNALLEADING 0x200
#define DT_NOCLIP 0x100
#define DT_NOPREFIX 0x800
#define DT_RIGHT 2
#define DT_WORDBREAK 16
#define EM_GETLINE 0x414
#define EM_LIMITTEXT 0x415
#define FF_SWISS 0x20
#define FW_BOLD 700
#define FW_THIN 100
#define GHND 0x42
#define GMEM_FIXED 0
#define GMEM_MOVEABLE 2
#define GMEM_ZEROINIT 0x40
#define HINSTANCE_ERROR 0x20
#define IDCANCEL 2
#define IDC_ARROW MAKEINTRESOURCE(0x7f00)
#define IDNO 7
#define IDOK 1
#define IDYES 6
#define LB_DELETESTRING 0x403
#define LB_GETCURSEL 0x409
#define LB_RESETCONTENT 0x405
#define LB_SETCURSEL 0x407
#define MB_ICONEXCLAMATION 0x30
#define MB_ICONQUESTION 0x20
#define MB_OK 0
#define MB_YESNO 4
#define MB_YESNOCANCEL 3
#define MCI_NOTIFY_ABORTED 4
#define MCI_NOTIFY_SUCCESSFUL 1
#define MCI_SEQ_STATUS_PORT 0x4003
#define MF_DISABLED 2
#define MF_ENABLED 0
#define MF_GRAYED 1
#define MK_LBUTTON 1
#define MK_MBUTTON 16
#define MK_RBUTTON 2
#define MM_MCINOTIFY 0x3b9
#define NULL_BRUSH 5
#define ODS_SELECTED 1
#define OFN_CREATEPROMPT 0x2000
#define OFN_HIDEREADONLY 4
#define OFN_OVERWRITEPROMPT 2
#define OF_CREATE 0x1000
#define OF_READ 0
#define OF_READWRITE 2
#define OF_SHARE_DENY_WRITE 0x20
#define OF_SHARE_EXCLUSIVE 16
#define OF_WRITE 1
#define OUT_TT_PRECIS 4
#define PROOF_QUALITY 2
#define RT_RCDATA MAKEINTRESOURCE(10)
#define SB_BOTTOM 7
#define SB_CTL 2
#define SB_LINEDOWN 1
#define SB_LINEUP 0
#define SB_PAGEDOWN 3
#define SB_PAGEUP 2
#define SB_THUMBPOSITION 4
#define SB_TOP 6
#define SEEK_END 2
#define SM_CXBORDER 5
#define SM_CXSCREEN 0
#define SM_CYBORDER 6
#define SM_CYCAPTION 4
#define SM_CYMENU 15
#define SM_CYSCREEN 1
#define SND_ASYNC 1
#define SND_MEMORY 4
#define SRCCOPY 0xcc0020
#define SW_HIDE 0
#define SW_SHOW 5
#define VK_ESCAPE 27
#define VK_SPACE 32
#define WM_ACTIVATEAPP 28
#define WM_CHAR 0x102
#define WM_CLOSE 16
#define WM_COMMAND 0x111
#define WM_CREATE 1
#define WM_CTLCOLOR 25
#define WM_DESTROY 2
#define WM_DRAWITEM 0x2b
#define WM_GETFONT 0x31
#define WM_HSCROLL 0x114
#define WM_INITDIALOG 0x110
#define WM_KEYDOWN 0x100
#define WM_KEYUP 0x101
#define WM_KILLFOCUS 8
#define WM_LBUTTONDOWN 0x201
#define WM_LBUTTONUP 0x202
#define WM_MBUTTONDOWN 0x207
#define WM_MBUTTONUP 0x208
#define WM_MOUSEMOVE 0x200
#define WM_PAINT 15
#define WM_PALETTECHANGED 0x311
#define WM_QUERYNEWPALETTE 0x30f
#define WM_QUIT 18
#define WM_RBUTTONDOWN 0x204
#define WM_RBUTTONUP 0x205
#define WM_SETFONT 0x30
#define WM_SETTEXT 12
#define WM_TIMER 0x113
#define WS_CAPTION 0xc00000
#define WS_CHILD 0x40000000
#define WS_MINIMIZEBOX 0x20000
#define WS_SYSMENU 0x80000
#define WS_VISIBLE 0x10000000


#define IsWindow w16_IsWindow
#define GetDlgItem w16_GetDlgItem
#define SetWindowText w16_SetWindowText
#define GlobalAlloc w16_GlobalAlloc
#define GlobalLock w16_GlobalLock
#define GlobalUnlock w16_GlobalUnlock
#define GlobalHandle w16_GlobalHandle
#define GlobalFree w16_GlobalFree
#define SendDlgItemMessage w16_SendDlgItemMessage
#define SendMessage w16_SendMessage
#define PostMessage w16_PostMessage
#define FindResource w16_FindResource
#define LoadResource w16_LoadResource
#define LockResource w16_LockResource
#define FreeResource w16_FreeResource
#define LoadString w16_LoadString
#define EndDialog w16_EndDialog
#define DeleteObject w16_DeleteObject
#define GetMenu w16_GetMenu
#define SelectObject w16_SelectObject
#define EnableMenuItem w16_EnableMenuItem
#define CheckMenuItem w16_CheckMenuItem
#define GetSystemMetrics w16_GetSystemMetrics
#define SetTextColor w16_SetTextColor
#define GetTextColor w16_GetTextColor
#define SetBkColor w16_SetBkColor
#define GetBkColor w16_GetBkColor
#define SetBkMode w16_SetBkMode
#define GetBkMode w16_GetBkMode
#define GetTickCount w16_GetTickCount
#define DialogBoxParam w16_DialogBoxParam
#define SetCursor w16_SetCursor
#define LoadCursor w16_LoadCursor
#define DestroyCursor w16_DestroyCursor
#define LoadIcon w16_LoadIcon
#define DestroyIcon w16_DestroyIcon
#define DrawIcon w16_DrawIcon
#define FillRect w16_FillRect
#define CreateSolidBrush w16_CreateSolidBrush
#define CreatePen w16_CreatePen
#define GetDC w16_GetDC
#define ReleaseDC w16_ReleaseDC
#define CreateDC w16_CreateDC
#define DeleteDC w16_DeleteDC
#define PtInRect w16_PtInRect
#define InflateRect w16_InflateRect
#define OffsetRect w16_OffsetRect
#define SetRect w16_SetRect
#define SetRectEmpty w16_SetRectEmpty
#define IntersectRect w16_IntersectRect
#define UnionRect w16_UnionRect
#define InvalidateRect w16_InvalidateRect
#define EnableWindow w16_EnableWindow
#define SetFocus w16_SetFocus
#define OpenFile w16_OpenFile
#define MessageBox w16_MessageBox
#define GetTextExtent w16_GetTextExtent
#define GetDialogBaseUnits w16_GetDialogBaseUnits
#define DrawText w16_DrawText
#define TextOut w16_TextOut
#define GetTextMetrics w16_GetTextMetrics
#define ShowWindow w16_ShowWindow
#define UpdateWindow w16_UpdateWindow
#define LoadLibrary w16_LoadLibrary
#define FreeLibrary w16_FreeLibrary
#define GetSysColor w16_GetSysColor
#define CreatePalette w16_CreatePalette
#define SelectPalette w16_SelectPalette
#define RealizePalette w16_RealizePalette
#define UnrealizeObject w16_UnrealizeObject
#define GetStockObject w16_GetStockObject
#define BeginPaint w16_BeginPaint
#define EndPaint w16_EndPaint
#define GetWindowRect w16_GetWindowRect
#define GetClientRect w16_GetClientRect
#define SetTimer w16_SetTimer
#define KillTimer w16_KillTimer
#define SetScrollPos w16_SetScrollPos
#define GetScrollPos w16_GetScrollPos
#define SetScrollRange w16_SetScrollRange
#define StretchDIBits w16_StretchDIBits
#define MoveTo w16_MoveTo
#define LineTo w16_LineTo
#define Rectangle w16_Rectangle
#define RoundRect w16_RoundRect
#define FatalAppExit w16_FatalAppExit
#define CreateFontIndirect w16_CreateFontIndirect
#define PeekMessage w16_PeekMessage
#define TranslateMessage w16_TranslateMessage
#define DispatchMessage w16_DispatchMessage
#define GetCursorPos w16_GetCursorPos
#define GetActiveWindow w16_GetActiveWindow
#define DestroyWindow w16_DestroyWindow
#define DefWindowProc w16_DefWindowProc
#define CreateWindow w16_CreateWindow
#define MoveWindow w16_MoveWindow
#define RegisterClass w16_RegisterClass
#define PostQuitMessage w16_PostQuitMessage
#define GetSaveFileName w16_GetSaveFileName
#define GetOpenFileName w16_GetOpenFileName
#define GetObject w16_GetObject
#define CheckRadioButton w16_CheckRadioButton
#define _lopen w16__lopen
#define _lcreat w16__lcreat
#define _lclose w16__lclose
#define _lread w16__lread
#define _lwrite w16__lwrite
#define _llseek w16__llseek
#define lstrlen w16_lstrlen
#define lstrcpy w16_lstrcpy
#define lstrcat w16_lstrcat
#define wsprintf w16_wsprintf
#define sndPlaySound w16_sndPlaySound
#define mciSendCommand w16_mciSendCommand
#undef SendDlgItemMessage
#define SendDlgItemMessage(dlg, id, msg, wp, lp) w16_SendDlgItemMessage(dlg, id, msg, wp, (LPARAM)(lp))
#define DialogBox(inst, name, owner, proc) DialogBoxParam(inst, name, owner, proc, 0)
#define MakeProcInstance(proc, inst) ((FARPROC)(proc))
#define FreeProcInstance(proc) ((void)(proc))

#undef rand
#undef srand
#undef itoa
#undef ltoa
#define rand bc_rand
#define srand bc_srand
#define itoa bc_itoa
#define ltoa bc_ltoa

#endif

#endif
