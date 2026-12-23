#include "ODELL.H"

RECT far *g_paintedRects = NULL;
void far *g_paintedFirst = NULL;
void far *g_paintedKinds = NULL;
RECT g_infoIconRect;
RECT g_infoRect;
char g_unused_142a[2];
int g_paintedRectCount[20];
RECT g_paintedBounds[20];
int g_paintedCount;
unsigned g_paintedKindsRes;
unsigned g_paintedFirstRes;
unsigned g_paintedRectsRes;
unsigned g_pntRes;

/* 7:03aa */
void far Info_ShowAt(POINT far *at, int slot)
{
    char name[55];
    char doing[55] = "";

    if (slot >= 0)
        Info_Describe(slot, &name, doing);
    else {
        slot = Painted_At(at);
        if (slot >= 0)
            Painted_Name(slot, &name);
    }
    if (slot >= 0) {
        if (lstrlen(doing) > 2)
            Info_Draw(g_hwnd, at, &name, doing);
        else
            Info_Draw(g_hwnd, at, &name, NULL);
        g_mode = 4;
        Cursor_Set(0, 0);
    }
}

/* 7:0458 */
void far Info_ShowSponge(POINT far *at)
{
    char pad_2[1];           /* not used */
    char name[7] = "Sponge";

    Info_Draw(g_hwnd, at, name, NULL);
    g_mode = 4;
    Cursor_Set(0, 0);
}

/* 7:04a8 */
void far Painted_Load(int screen)
{
    int i;
    int j;
    int first;
    int end;

    g_pntRes = LoadLibrary("PNTRES.DLL");
    g_paintedRectsRes = LoadResource(g_pntRes, FindResource(g_pntRes, (LPSTR)(unsigned)(screen + 609),
        MAKEINTRESOURCE(10)));
    g_paintedRects = LockResource(g_paintedRectsRes);
    g_paintedFirstRes = LoadResource(g_pntRes, FindResource(g_pntRes, (LPSTR)(unsigned)(screen + 618),
        MAKEINTRESOURCE(10)));
    g_paintedFirst = LockResource(g_paintedFirstRes);
    g_paintedKindsRes = LoadResource(g_pntRes, FindResource(g_pntRes, (LPSTR)(unsigned)(screen + 600),
        MAKEINTRESOURCE(10)));
    g_paintedKinds = LockResource(g_paintedKindsRes);
    g_paintedCount = *(int far *)g_paintedFirst;
    for (i = 0; i < g_paintedCount; i++) {
        SetRectEmpty(&g_paintedBounds[i]);
        first = *(int far *)((char far *)g_paintedFirst + 2 + i * 2);
        end = *(int far *)((char far *)g_paintedFirst + 2 + (i + 1) * 2);
        g_paintedRectCount[i] = end - first;
        g_paintedBounds[i] = g_paintedRects[first];
        for (j = first + 1; j < end; j++)
            UnionRect(&g_paintedBounds[i], &g_paintedRects[j], &g_paintedBounds[i]);
    }
}

/* 7:0615 */
void far Painted_Free(void)
{
    if (g_paintedRectsRes != 0) {
        GlobalUnlock(g_paintedRectsRes);
        FreeResource(g_paintedRectsRes);
    }
    if (g_paintedFirstRes != 0) {
        GlobalUnlock(g_paintedFirstRes);
        FreeResource(g_paintedFirstRes);
    }
    if (g_paintedKindsRes != 0) {
        GlobalUnlock(g_paintedKindsRes);
        FreeResource(g_paintedKindsRes);
    }
    if (g_pntRes > 32)
        FreeLibrary(g_pntRes);
}

/* 7:067e */
void far Painted_Name(int n, char far *text)
{
    int kind;

    kind = *(int far *)((char far *)g_paintedKinds + n * 2) - 1;
    LoadString(g_pntRes, kind + 1, text, 55);
    if (kind < 18)
        lstrcat(text, " Coral");
}

/* 7:06c6 */
void far Info_Describe(int slot, char far *name, char far *doing)
{
    int withOther;
    int state;
    /* the compiler's temporary for a switch is at switch_temp_a */

    withOther = 0;
    *name = 0;
    *doing = 0;
    if (g_gameKind == 3 && slot == 0)
        lstrcpy(name, g_ownName);
    else
        LoadString(g_instance, g_fish[slot].species + 0x44d, name, 55);
    if (slot == 0)
        Info_AddText(doing, 22);
    else {
        state = LOWORD(g_fish[slot].state);
        state &= ~0x10000;
        state &= ~0x100000;
        state &= ~0x200000;
        state &= ~0x400000;
        state &= ~0x800000;
        state &= ~8;
        switch (g_fish[slot].state) {
        case 0:
            Info_AddText(doing, 1);
            break;
        case 1:
            Info_AddText(doing, 2);
            break;
        case 2:
            Info_AddText(doing, 3);
            withOther = 1;
            break;
        case 4:
            Info_AddText(doing, 4);
            withOther = 1;
            break;
        case 16:
            Info_AddText(doing, 5);
            withOther = 1;
            break;
        case 0x20000:
        case 0x40000:
            Info_AddText(doing, 6);
            withOther = 1;
            break;
        case 32:
            Info_AddText(doing, 8);
            withOther = 1;
            break;
        case 64:
            Info_AddText(doing, 9);
            break;
        case 0x4000:
            Info_AddText(doing, 10);
            break;
        case 128:
            if (g_fish[slot].species = 42)
                Info_AddText(doing, 19);
            else
                Info_AddText(doing, 11);
            break;
        case 256:
            Info_AddText(doing, 12);
            break;
        case 512:
            Info_AddText(doing, 13);
            break;
        case 0x400:
        case 0x8000:
            Info_AddText(doing, 14);
            break;
        case 0x800:
            Info_AddText(doing, 15);
            withOther = 1;
            break;
        case 0x2000:
            Info_AddText(doing, 16);
            break;
        case 0x1000:
            Info_AddText(doing, 17);
            break;
        case 0x800000:
            Info_AddText(doing, 21);
            withOther = 1;
            break;
        case 0x100000:
            break;
        default:
            break;
        }
    }
    if (withOther != 0) {
        int species;
        char otherName[56];
        
        species = g_fish[g_fish[slot].other].species;
        if (g_fish[slot].other != 255) {
            char some[6] = "some ";
            
            switch (g_fish[g_fish[slot].other].species) {
            case 77:
            case 78:
            case 79:
            case 80:
                doing[lstrlen(doing) - 2] = 0;
                lstrcat(doing, &some);
                break;
            default:
                break;
            }
            if (g_gameKind == 3 && species == 20) {
                lstrcpy(otherName, g_ownName);
                g_fish[slot].state = 0x100000;
            } else
                LoadString(g_instance, g_fish[g_fish[slot].other].species + 0x44d, otherName, 55);
            lstrcat(doing, otherName);
        }
    }
}

/* 7:09bd */
void far Info_AddText(char far *text, int n)
{
    char more[56];

    LoadString(g_instance, n + 0x4b0, &more, 55);
    lstrcat(text, &more);
    lstrcat(text, " ");
}

/* 7:0a03 */
void far Info_Draw(int hwnd, POINT far *at, char far *name, char far *doing)
{
    long oldText;
    long oldBack;
    int dc;
    RECT box;
    int pen;
    int oldPen;
    int brush;
    int oldBrush;
    int icon;
    long nameSize;
    long doingSize;
    int w;
    int h;
    unsigned iconId;
    int iconUp;
    int iconLeft;
    char text[112];

    iconId = 143;
    iconUp = 8;
    iconLeft = 0;
    dc = GetDC(hwnd);
    g_infoRect.left = at->x + 2;
    g_infoRect.bottom = at->y - iconUp + 4;
    if (g_infoRect.bottom > 320) {
        at->y = 320 - iconUp + 4;
        g_infoRect.bottom = at->y - iconUp + 4;
    }
    nameSize = GetTextExtent(dc, name, lstrlen(name));
    doingSize = 0;
    if (doing != NULL)
        doingSize = GetTextExtent(dc, doing, lstrlen(doing));
    w = LOWORD(nameSize) > LOWORD(doingSize) ? LOWORD(nameSize) : LOWORD(doingSize);
    w += 20;
    h = HIWORD(nameSize) + HIWORD(doingSize) + 10;
    g_infoRect.right = g_infoRect.left + w;
    if (g_infoRect.right > 512) {
        if (g_infoRect.right - 512 > 14) {
            iconId = 145;
            iconLeft = 8;
        }
        g_infoRect.right = 511;
        g_infoRect.left = g_infoRect.right - w;
    }
    g_infoRect.top = g_infoRect.bottom - h;
    if (g_infoRect.top < 0) {
        iconUp = 0;
        g_infoRect.top = at->y;
        g_infoRect.bottom = g_infoRect.top + h;
        iconId = 144;
    }
    icon = LoadIcon(g_instance, MAKEINTRESOURCE(iconId));
    g_infoIconRect.left = at->x - iconLeft;
    g_infoIconRect.top = at->y - iconUp;
    g_infoIconRect.right = at->x + 16;
    g_infoIconRect.bottom = at->y + 16;
    DrawIcon(dc, g_infoIconRect.left, g_infoIconRect.top, icon);
    DestroyIcon(icon);
    pen = GetStockObject(7);
    oldPen = SelectObject(dc, pen);
    brush = GetStockObject(0);
    oldBrush = SelectObject(dc, brush);
    box = g_infoRect;
    box.left += 4;
    box.top += 4;
    box.right -= 4;
    box.bottom -= 4;
    RoundRect(dc, g_infoRect.left, g_infoRect.top, g_infoRect.right, g_infoRect.bottom, 16, 16);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    oldText = SetTextColor(dc, 0);
    oldBack = SetBkColor(dc, 0xffffff);
    lstrcpy(&text, name);
    lstrcat(&text, "\r\n");
    if (doing != NULL)
        lstrcat(&text, doing);
    DrawText(dc, &text, lstrlen(&text), &box, 1);
    SetTextColor(dc, oldText);
    SetBkColor(dc, oldBack);
    ReleaseDC(hwnd, dc);
}

/* 7:0cba */
void far Info_Hide(int hwnd)
{
    g_mode = 3;
    InvalidateRect(hwnd, &g_infoRect, 0);
    InvalidateRect(hwnd, &g_infoIconRect, 0);
}

/* 7:0cea */
int far Stage_SlotAt(POINT far *at)
{
    int first;
    int slot;
    RECT rect;
    Sprite far *sprite;

    first = g_firstOnScreen[g_fish->screen];
    slot = -1;
    sprite = g_stage->last;
    while (sprite != NULL) {
        rect = sprite->cur.rect;
        InflateRect(&rect, 5, 5);
        if (PtInRect(&rect, *at) != 0 && sprite->species != 78)
            slot = sprite->slot;
        sprite = sprite->prev;
    }
    return slot;
}

/* 7:0d86 */
int far Painted_At(POINT far *at)
{
    int found;
    unsigned i;
    int j;
    int first;
    int end;

    found = -1;
    for (i = 0; found < 0 && i < g_paintedCount; i++) {
        if (PtInRect(&g_paintedBounds[i], *at) != 0) {
            first = *(int far *)((char far *)g_paintedFirst + 2 + i * 2);
            end = *(int far *)((char far *)g_paintedFirst + 2 + (i + 1) * 2);
            for (j = first; found < 0 && j < end; j++) {
                if (PtInRect(&g_paintedRects[j], *at) != 0)
                    found = i;
            }
        }
    }
    return found;
}

/* 7:0e41 */
int far Painted_Kind(int n)
{
    return *(int far *)((char far *)g_paintedKinds + n * 2);
}
