#include "odell.h"

RECT *g_paintedRects = NULL;
PaintedList *g_paintedFirst = NULL;
i16 *g_paintedKinds = NULL;
char g_unused_142a[2];

/* 7:03aa */
void Info_ShowAt(POINT *at, i16 slot)
{
    char name[55];
    char doing[55] = "";

    if (slot >= 0)
        Info_Describe(slot, name, doing);
    else {
        slot = Painted_At(at);
        if (slot >= 0)
            Painted_Name(slot, name);
    }
    if (slot >= 0) {
        if (lstrlen(doing) > 2)
            Info_Draw(g_hwnd, at, name, doing);
        else
            Info_Draw(g_hwnd, at, name, NULL);
        g_mode = MODE_INFO;
        Cursor_Set(0, 0);
    }
}

/* 7:0458 */
void Info_ShowSponge(POINT *at)
{
    char pad_2[1];           /* not used */
    char name[7] = "Sponge";

    Info_Draw(g_hwnd, at, name, NULL);
    g_mode = MODE_INFO;
    Cursor_Set(0, 0);
}

/* 7:04a8 */
void Painted_Load(i16 screen)
{
    i16 i;
    i16 j;
    i16 first;
    i16 end;

    g_pntRes = LoadLibrary("PNTRES.DLL");
    g_paintedRectsRes = LoadResource(g_pntRes, FindResource(g_pntRes, MAKEINTRESOURCE(screen + RC_PAINTED_RECTS),
        RT_RCDATA));
    g_paintedRects = LockResource(g_paintedRectsRes);
    g_paintedFirstRes = LoadResource(g_pntRes, FindResource(g_pntRes, MAKEINTRESOURCE(screen + RC_PAINTED_FIRST),
        RT_RCDATA));
    g_paintedFirst = LockResource(g_paintedFirstRes);
    g_paintedKindsRes = LoadResource(g_pntRes, FindResource(g_pntRes, MAKEINTRESOURCE(screen + RC_PAINTED_KINDS),
        RT_RCDATA));
    g_paintedKinds = LockResource(g_paintedKindsRes);
    g_paintedCount = g_paintedFirst->count;
    for (i = 0; i < g_paintedCount; i++) {
        SetRectEmpty(&g_paintedBounds[i]);
        first = g_paintedFirst->first[i];
        end = g_paintedFirst->first[i + 1];
        g_paintedRectCount[i] = end - first;
        g_paintedBounds[i] = g_paintedRects[first];
        for (j = first + 1; j < end; j++)
            UnionRect(&g_paintedBounds[i], &g_paintedRects[j], &g_paintedBounds[i]);
    }
}

/* 7:0615 */
void Painted_Free(void)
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
    if (g_pntRes > HINSTANCE_ERROR)
        FreeLibrary(g_pntRes);
}

/* 7:067e */
void Painted_Name(i16 n, char *text)
{
    i16 kind;

    kind = g_paintedKinds[n] - 1;
    LoadString(g_pntRes, kind + 1, text, 55);
    if (kind < 18)
        lstrcat(text, " Coral");
}

/* 7:06c6 */
void Info_Describe(i16 slot, char *name, char *doing)
{
    i16 withOther;
    i16 state;
    /* the compiler's temporary for a switch is at switch_temp_a */

    withOther = 0;
    *name = 0;
    *doing = 0;
    if (g_gameKind == GAME_CREATE && slot == 0)
        lstrcpy(name, g_ownName);
    else
        LoadString(g_instance, g_fish[slot].species + STR_SPECIES, name, 55);
    if (slot == 0)
        Info_AddText(doing, DOING_YOUR_FISH);
    else {
        state = LOWORD(g_fish[slot].state);
        state &= ~STATE_NEVER_SET;
        state &= ~STATE_PLAYER;
        state &= ~STATE_CAUGHT;
        state &= ~STATE_NEVER_SET_2;
        state &= ~STATE_LURED;
        state &= ~STATE_PAINTED;
        switch (g_fish[slot].state) {
        case 0:
            Info_AddText(doing, 1);
            break;
        case STATE_WANDERING:
            Info_AddText(doing, DOING_WANDERING);
            break;
        case STATE_FLEEING:
            Info_AddText(doing, DOING_FLEEING);
            withOther = 1;
            break;
        case STATE_PURSUING:
            Info_AddText(doing, DOING_PURSUING);
            withOther = 1;
            break;
        case STATE_ATTACKING:
            Info_AddText(doing, DOING_ATTACKING);
            withOther = 1;
            break;
        case STATE_EATING:
        case STATE_BITING:
            Info_AddText(doing, DOING_EATING);
            withOther = 1;
            break;
        case STATE_BEING_CLEANED:
            Info_AddText(doing, DOING_BEING_CLEANED);
            withOther = 1;
            break;
        case STATE_SEEKING_CLEANER:
            Info_AddText(doing, DOING_SEEKING_CLEANER);
            break;
        case STATE_GOING_TO_CLEAN:
            Info_AddText(doing, DOING_GOING_TO_CLEAN);
            break;
        case STATE_SPECIAL:
            if (g_fish[slot].species = SP_PAINTED_FROGFISH)
                Info_AddText(doing, DOING_LURING);
            else
                Info_AddText(doing, DOING_SPECIAL);
            break;
        case STATE_HIDDEN:
            Info_AddText(doing, DOING_HIDING);
            break;
        case STATE_SEEKING_HIDING:
            Info_AddText(doing, DOING_SEEKING_HIDING);
            break;
        case STATE_DEAD:
        case STATE_DYING:
            Info_AddText(doing, DOING_DYING);
            break;
        case STATE_CLEANING:
            Info_AddText(doing, DOING_CLEANING);
            withOther = 1;
            break;
        case STATE_LEAVING:
            Info_AddText(doing, DOING_LEAVING);
            break;
        case STATE_SCHOOLING:
            Info_AddText(doing, DOING_SCHOOLING);
            break;
        case STATE_LURED:
            Info_AddText(doing, DOING_LURED);
            withOther = 1;
            break;
        case STATE_PLAYER:
            break;
        default:
            break;
        }
    }
    if (withOther != 0) {
        i16 species;
        char otherName[56];
        
        species = g_fish[g_fish[slot].other].species;
        if (g_fish[slot].other != NONE) {
            char some[6] = "some ";
            
            switch (g_fish[g_fish[slot].other].species) {
            case SP_ALGAE:
            case SP_GRASS:
            case SP_PLANKTON:
            case SP_CORAL:
                doing[lstrlen(doing) - 2] = 0;
                lstrcat(doing, some);
                break;
            default:
                break;
            }
            if (g_gameKind == GAME_CREATE && species == SP_OWN_FISH) {
                lstrcpy(otherName, g_ownName);
                g_fish[slot].state = STATE_PLAYER;
            } else
                LoadString(g_instance, g_fish[g_fish[slot].other].species + STR_SPECIES, otherName, 55);
            lstrcat(doing, otherName);
        }
    }
}

/* 7:09bd */
void Info_AddText(char *text, i16 n)
{
    char more[56];

    LoadString(g_instance, n + STR_DOING, more, 55);
    lstrcat(text, more);
    lstrcat(text, " ");
}

/* 7:0a03 */
void Info_Draw(i16 hwnd, POINT *at, char *name, char *doing)
{
    i32 oldText;
    i32 oldBack;
    i16 dc;
    RECT box;
    i16 pen;
    i16 oldPen;
    i16 brush;
    i16 oldBrush;
    i16 icon;
    i32 nameSize;
    i32 doingSize;
    i16 w;
    i16 h;
    u16 iconId;
    i16 iconUp;
    i16 iconLeft;
    char text[112];

    iconId = ICON_INFO_ABOVE;
    iconUp = 8;
    iconLeft = 0;
    if (at->x < 0)                 /* next to the window, on a wide display: at its edge */
        at->x = 0;
    else if (at->x > 511)
        at->x = 511;
    dc = GetDC(hwnd);
    g_infoRect.left = at->x + 2;
    g_infoRect.bottom = at->y - iconUp + 4;
    if (g_infoRect.bottom > SCREEN_H) {
        at->y = SCREEN_H - iconUp + 4;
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
    if (g_infoRect.right > SCREEN_W) {
        if (g_infoRect.right - SCREEN_W > 14) {
            iconId = ICON_INFO_LEFT;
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
        iconId = ICON_INFO_BELOW;
    }
    icon = LoadIcon(g_instance, MAKEINTRESOURCE(iconId));
    g_infoIconRect.left = at->x - iconLeft;
    g_infoIconRect.top = at->y - iconUp;
    g_infoIconRect.right = at->x + 16;
    g_infoIconRect.bottom = at->y + 16;
    DrawIcon(dc, g_infoIconRect.left, g_infoIconRect.top, icon);
    DestroyIcon(icon);
    pen = GetStockObject(BLACK_PEN);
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
    oldBack = SetBkColor(dc, RGB(255, 255, 255));
    lstrcpy(text, name);
    lstrcat(text, "\r\n");
    if (doing != NULL)
        lstrcat(text, doing);
    DrawText(dc, text, lstrlen(text), &box, 1);
    SetTextColor(dc, oldText);
    SetBkColor(dc, oldBack);
    ReleaseDC(hwnd, dc);
}

/* 7:0cba */
void Info_Hide(i16 hwnd)
{
    g_mode = MODE_PAUSED;
    InvalidateRect(hwnd, &g_infoRect, 0);
    InvalidateRect(hwnd, &g_infoIconRect, 0);
}

/* 7:0cea */
i16 Stage_SlotAt(POINT *at)
{
    i16 slot;
    RECT rect;
    Sprite *sprite;

    if (reef_wide) {
        sprite = Reef_SpriteAt(Reef_Point(*at), 5, 1);
        return sprite != NULL ? sprite->slot : -1;
    }
    slot = -1;
    sprite = g_stage->last;
    while (sprite != NULL) {
        rect = sprite->cur.rect;
        InflateRect(&rect, 5, 5);
        if (PtInRect(&rect, *at) != 0 && sprite->species != SP_GRASS)
            slot = sprite->slot;
        sprite = sprite->prev;
    }
    return slot;
}

/* 7:0d86 */
i16 Painted_At(POINT *at)
{
    POINT place = *at;
    i16 found;
    u16 i;
    i16 j;
    i16 first;
    i16 end;

    if (reef_wide)
        place = Reef_PaintAt(Reef_Point(place));
    found = -1;
    for (i = 0; found < 0 && i < g_paintedCount; i++) {
        if (PtInRect(&g_paintedBounds[i], place) != 0) {
            first = g_paintedFirst->first[i];
            end = g_paintedFirst->first[i + 1];
            for (j = first; found < 0 && j < end; j++) {
                if (PtInRect(&g_paintedRects[j], place) != 0)
                    found = i;
            }
        }
    }
    return found;
}

/* 7:0e41 */
i16 Painted_Kind(i16 n)
{
    return g_paintedKinds[n];
}
