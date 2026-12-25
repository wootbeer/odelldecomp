#include "odell.h"

i16 g_sizeCost[3] = {
    100, 400, 800
};
i16 g_abilityCost[5] = {
    0, 200, 400, 600, 800
};
char g_unused_0dae[2];

/* 4:0000 */
BOOL DlgCreateAFish(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    i16 i;
    i16 pos;
    i16 bar;
    i16 dc;
    i16 old;
    i16 refused;
    i16 len;
    i16 res;
    i16 *models;
    POINT at;
    /* the compiler's temporary for a switch is at switch_temp_1e */
    /* the compiler's temporary for a switch is at switch_temp_1c */

    switch (msg) {
    case WM_INITDIALOG:
        g_unread_0d90 = 1;
        g_ownDib = Dib_Create(310, 275);
        g_ownBackdrop = Res_Lock(g_fishRes, MAKEINTRESOURCE(IMG_GUIDE_WATER), "IMAGE");
        if (g_ownBackdrop != NULL)
            Img_Draw(g_ownDib, g_ownBackdrop, 0, 0, 0, 0, 0, 0, 0, -1, 0);
        g_colours = Res_Lock(g_imgRes, MAKEINTRESOURCE(IMG_COLOURS), "IMAGE");
        CreateFish_Layout();
        g_ownSpeed = 0;
        g_ownEndurance = 0;
        g_ownAgility = 0;
        g_ownDayNight = DAY;
        g_ownSize = 0;
        g_ownAbility = ABILITY_NONE;
        g_ownShape = CreateFish_Shape();
        lstrcpy(g_ownName, "My Fish");
        g_pointsTotal = CREATE_POINTS;
        g_ownColour = 0;
        for (i = 0; i < 3; i++)
            SendDlgItemMessage(dlg, ID_CREATE_SIZE, CB_ADDSTRING, 0, 0);
        SendDlgItemMessage(dlg, ID_CREATE_SIZE, CB_SETCURSEL, 0, 0);
        for (i = 0; i < 5; i++)
            SendDlgItemMessage(dlg, ID_CREATE_ABILITY, CB_ADDSTRING, 0, 0);
        SendDlgItemMessage(dlg, ID_CREATE_ABILITY, CB_SETCURSEL, 0, 0);
        SendDlgItemMessage(dlg, ID_CREATE_DAY, BM_SETCHECK, 1, 0);
        bar = GetDlgItem(dlg, ID_CREATE_SPEED);
        SetScrollRange(bar, SB_CTL, 1, 11, 1);
        SetScrollPos(bar, SB_CTL, 0, 1);
        SetWindowText(GetDlgItem(dlg, ID_CREATE_SPEED_COST), itoa(g_ownSpeed, g_numberText, 10));
        bar = GetDlgItem(dlg, ID_CREATE_ENDURANCE);
        SetScrollRange(bar, SB_CTL, 1, 11, 1);
        SetScrollPos(bar, SB_CTL, 0, 1);
        SetWindowText(GetDlgItem(dlg, ID_CREATE_ENDURANCE_COST), itoa(g_ownEndurance, g_numberText, 10));
        bar = GetDlgItem(dlg, ID_CREATE_AGILITY);
        SetScrollRange(bar, SB_CTL, 1, 11, 1);
        SetScrollPos(bar, SB_CTL, 0, 1);
        SetWindowText(GetDlgItem(dlg, ID_CREATE_AGILITY_COST), itoa(g_ownAgility, g_numberText, 10));
        SendDlgItemMessage(dlg, ID_CREATE_DAY, BM_SETCHECK, 1, 0);
        g_pointsUsed = CreateFish_CountPoints(dlg, g_pointsTotal);
        SendDlgItemMessage(dlg, ID_CREATE_NAME, WM_SETTEXT, 0, g_ownName);
        SendDlgItemMessage(dlg, ID_CREATE_NAME, EM_LIMITTEXT, 20, 0);
        SetTimer(dlg, TIMER_ANIMATE, 100, 0);
        g_ownPos.x = 9;
        g_ownPos.y = 30;
        g_ownFlip = 0;
        g_ownTurning = 0;
        g_ownLoaded = -1;
        g_ownStep = 6;
        CreateFish_ChangeShape(dlg, g_colours);
        g_colourPicked = 0;
        SetFocus(GetDlgItem(dlg, ID_CREATE_NAME));
        Music_Select(TUNE_CREATE);
        Music_Start();
        Dlg_Centre(dlg);
        return 0;
    case WM_KILLFOCUS:
        Music_Stop();
        break;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
        if (GetActiveWindow() != dlg || g_mode != MODE_MINIMISED) {
            at.x = LOWORD(lParam);
            at.y = HIWORD(lParam);
            pos = -1;
            i = 0;
            do {
                if (PtInRect(&g_colourRects[i], at) != 0)
                    pos = i;
                
            } while (++i < 5 && pos < 0);
            if (pos >= 0 && pos != g_colourPicked) {
                old = g_colourPicked;
                g_colourPicked = pos;
                dc = GetDC(dlg);
                CreateFish_DrawColour(old, dc, g_colours);
                CreateFish_DrawColour(pos, dc, g_colours);
                ReleaseDC(dlg, dc);
                CreateFish_Recolour(g_ownImage, g_colours, pos);
                break;
            }
        } else
            return 1;
    case WM_TIMER:
        if (wParam == TIMER_ANIMATE) {
            if (g_mode != MODE_MINIMISED && g_ownLoaded >= 0)
                CreateFish_Animate(dlg);
            break;
        } else
            return 1;
    case WM_PAINT:
        {
        PAINTSTRUCT ps;
        
        dc = BeginPaint(dlg, &ps);
        for (i = 0; i < 5; i++)
            CreateFish_DrawColour(i, dc, g_colours);
        CreateFish_Paint(dc);
        EndPaint(dlg, &ps);
        break;
        }
    case WM_DRAWITEM:
        if (wParam == ID_CREATE_ABILITY || wParam == ID_CREATE_SIZE) {
            CreateFish_DrawItem((DRAWITEMSTRUCT *)lParam);
            return 1;
        } else
            break;
    case WM_COMMAND:
        switch (wParam) {
        case IDOK:
            EndDialog(dlg, 1);
            len = (i16)SendDlgItemMessage(dlg, ID_CREATE_NAME, EM_GETLINE, 0, g_ownName);
            if (len == 0)
                lstrcpy(g_ownName, "Unknown Fish");
            else
                g_ownName[len] = 0;
            i = (i16)SendDlgItemMessage(dlg, ID_CREATE_NIGHT, BM_GETCHECK, 0, 0);
            g_ownDayNight = i + 1;
            switch (g_ownAbility) {
            case ABILITY_NONE:
                g_ownSpecial = SPECIAL_NONE;
                break;
            case ABILITY_SONIC_BLAST:
                g_ownSpecial = SPECIAL_SONIC;
                break;
            case ABILITY_ELECTRIC_SHOCK:
                g_ownSpecial = SPECIAL_ELECTRIC;
                break;
            case ABILITY_SQUIRT_INK:
                g_ownSpecial = SPECIAL_INK;
                break;
            case ABILITY_POISONOUS:
                g_ownAbility = ABILITY_NONE;
                break;
            }
            res = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(RC_OWN_MODELS), RT_RCDATA));
            if (res != 0) {
                models = LockResource(res);
                i = g_ownSize + (g_ownShape + (g_ownAbility == ABILITY_POISONOUS)) * 3 + (g_ownDayNight - 1 << 3) * 3;
                g_ownModel = models[i];
                GlobalUnlock(res);
                FreeResource(res);
            }
            return 0;
        case IDCANCEL:
            if (g_ownImage != NULL)         /* the original tests a variable it never set here */
                CreateFish_Recolour(g_ownImage, g_colours, 0);
            EndDialog(dlg, 0);
            if (g_ownLoaded >= 0)
                CreateFish_Free();
            return 0;
        case ID_CREATE_SIZE:
        case ID_CREATE_ABILITY:
            if (HIWORD(lParam) == 1) {
                pos = (i16)SendMessage(LOWORD(lParam), CB_GETCURSEL, 0, 0);
                refused = 0;
                switch (wParam) {
                case ID_CREATE_SIZE:
                    if (pos >= g_sizesLeft) {
                        pos = g_ownSize;
                        refused = 1;
                    } else
                        g_ownSize = pos;
                    break;
                case ID_CREATE_ABILITY:
                    if (pos >= g_abilitiesLeft) {
                        pos = g_ownAbility;
                        refused = 1;
                    } else
                        g_ownAbility = pos;
                    break;
                default:
                    break;
                }
                if (refused != 0)
                    SendMessage(LOWORD(lParam), CB_SETCURSEL, pos, 0);
                else {
                    g_pointsUsed = CreateFish_CountPoints(dlg, g_pointsTotal);
                    if (wParam == ID_CREATE_SIZE) {
                        g_ownShape = CreateFish_Shape();
                        CreateFish_ChangeShape(dlg, g_colours);
                    }
                }
            }
            return 0;
        }
        break;
    case WM_HSCROLL:
        pos = GetScrollPos(HIWORD(lParam), SB_CTL);
        old = pos;
        switch (wParam) {
        case SB_LINEUP:
            pos--;
            break;
        case SB_LINEDOWN:
            pos++;
            break;
        case SB_PAGEUP:
            pos -= 3;
            break;
        case SB_PAGEDOWN:
            pos += 3;
            break;
        case SB_TOP:
            pos = 1;
            break;
        case SB_BOTTOM:
            pos = 11;
            break;
        case SB_THUMBPOSITION:
            pos = LOWORD(lParam);
            break;
        }
        if (pos < 1)
            pos = 1;
        if (pos > 11)
            pos = 11;
        if (pos > old) {
            while (g_pointsUsed + (pos - old) * 50 > g_pointsTotal)
                pos--;
        }
        if (pos != old) {
            SetScrollPos(HIWORD(lParam), SB_CTL, pos, 1);
            g_pointsUsed = CreateFish_CountPoints(dlg, g_pointsTotal);
            g_ownShape = CreateFish_Shape();
            CreateFish_ChangeShape(dlg, g_colours);
        }
        break;
    case WM_DESTROY:
        KillTimer(dlg, TIMER_ANIMATE);
        if (g_ownBackdrop != NULL)
            Res_Free(g_ownBackdrop);
        if (g_colours != NULL)
            Res_Free(g_colours);
        Dib_Free(g_ownDib);
        break;
    }
    return 0;
}

/* 4:0842 */
void CreateFish_LoadForGame(void)
{
    i16 res;
    i16 colour;
    void *colours;

    colours = Res_Lock(g_imgRes, MAKEINTRESOURCE(IMG_COLOURS), "IMAGE");
    res = LoadResource(g_dataRes, FindResource(g_dataRes, MAKEINTRESOURCE(g_ownShape + RC_OWN_ANIMS), RT_RCDATA));
    if (res != 0) {
        g_ownFrames = LockResource(res);
        g_ownImage = Res_Lock(g_fishRes, MAKEINTRESOURCE(g_ownShape + g_ownSize * 7 + IMG_OWN), "IMAGE");
        if (g_ownColour != 0) {
            colour = g_ownColour;
            g_ownColour = 0;
            CreateFish_Recolour(g_ownImage, colours, colour);
        }
    }
    if (colours != NULL)
        Res_Free(colours);
}

/* 4:0909 */
void CreateFish_DrawItem(DRAWITEMSTRUCT *item)
{
    i16 brush;
    i32 oldText;
    i32 oldBack;
    i32 back;
    char cost[10];
    i16 grey;
    char *sizes[3] = { "Small", "Medium", "Large" };
    char *abilities[5] = { "None", "Sonic Blast", "Electric Shock", "Squirt Ink", "Poisonous" };
    char name[30];

    oldText = GetTextColor(item->hDC);
    back = GetBkColor(item->hDC);
    oldBack = back;
    if (item->itemState & ODS_SELECTED) {
        SetTextColor(item->hDC, GetSysColor(COLOR_HIGHLIGHTTEXT));
        back = GetSysColor(COLOR_HIGHLIGHT);
        SetBkColor(item->hDC, back);
    }
    brush = CreateSolidBrush(back);
    FillRect(item->hDC, &item->rcItem, brush);
    DeleteObject(brush);
    grey = 0;
    switch (item->CtlID) {
    case ID_CREATE_SIZE:
        strcpy(name, sizes[item->itemID]);
        itoa(g_sizeCost[item->itemID], cost, 10);
        if (item->itemID >= g_sizesLeft)
            grey = 1;
        break;
    case ID_CREATE_ABILITY:
        strcpy(name, abilities[item->itemID]);
        itoa(g_abilityCost[item->itemID], cost, 10);
        if (item->itemID >= g_abilitiesLeft)
            grey = 1;
        break;
    }
    if (grey != 0)
        SetTextColor(item->hDC, GetSysColor(COLOR_GRAYTEXT));
    DrawText(item->hDC, name, lstrlen(name), &item->rcItem, 0);
    DrawText(item->hDC, cost, lstrlen(cost), &item->rcItem, DT_RIGHT);
    SetTextColor(item->hDC, oldText);
    SetBkColor(item->hDC, oldBack);
}

/* 4:0b10 */
i16 CreateFish_CountPoints(i16 dlg, i16 total)
{
    i16 used;
    i16 size;
    i16 ability;

    g_ownSpeed = (GetScrollPos(GetDlgItem(dlg, ID_CREATE_SPEED), SB_CTL) - 1) * 50;
    used = g_ownSpeed;
    SetWindowText(GetDlgItem(dlg, ID_CREATE_SPEED_COST), itoa(g_ownSpeed, g_numberText, 10));
    g_ownEndurance = (GetScrollPos(GetDlgItem(dlg, ID_CREATE_ENDURANCE), SB_CTL) - 1) * 50;
    used = used + g_ownEndurance;
    SetWindowText(GetDlgItem(dlg, ID_CREATE_ENDURANCE_COST), itoa(g_ownEndurance, g_numberText, 10));
    g_ownAgility = (GetScrollPos(GetDlgItem(dlg, ID_CREATE_AGILITY), SB_CTL) - 1) * 50;
    used = used + g_ownAgility;
    SetWindowText(GetDlgItem(dlg, ID_CREATE_AGILITY_COST), itoa(g_ownAgility, g_numberText, 10));
    size = (i16)SendDlgItemMessage(dlg, ID_CREATE_SIZE, CB_GETCURSEL, 0, 0);
    used += g_sizeCost[size];
    ability = (i16)SendDlgItemMessage(dlg, ID_CREATE_ABILITY, CB_GETCURSEL, 0, 0);
    used += g_abilityCost[ability];
    g_sizesLeft = size;
    while (g_sizesLeft < 3 && used - g_sizeCost[size] + g_sizeCost[g_sizesLeft] <= total)
        g_sizesLeft++;
    g_abilitiesLeft = ability;
    while (g_abilitiesLeft < 5 && used - g_abilityCost[ability] + g_abilityCost[g_abilitiesLeft] <= total)
        g_abilitiesLeft++;
    SetWindowText(GetDlgItem(dlg, ID_CREATE_POINTS), itoa(total - used, g_numberText, 10));
    return used;
}

/* 4:0cc5 */
void CreateFish_Show(i16 dlg)
{
    i16 dc;

    dc = GetDC(dlg);
    CreateFish_Paint(dc);
    ReleaseDC(dlg, dc);
}

/* 4:0cf4 */
void CreateFish_Paint(i16 dc)
{
    if (g_ownDib != NULL)
        Dib_Show(dc, g_ownDib, 0, 0, g_ownRect.left, g_ownRect.top, g_ownRect.right - g_ownRect.left,
            g_ownRect.bottom - g_ownRect.top);
}

/* 4:0d32 */
void CreateFish_ChangeShape(i16 dlg, void *colours)
{
    i16 res;
    i16 colour;

    if (g_ownLoaded >= 0)
        CreateFish_Free();
    g_ownLoaded = g_ownShape;
    res = LoadResource(g_dataRes, FindResource(g_dataRes, MAKEINTRESOURCE(g_ownLoaded + RC_OWN_ANIMS), RT_RCDATA));
    if (res != 0) {
        g_ownFrames = LockResource(res);
        g_ownImage = Res_Lock(g_fishRes, MAKEINTRESOURCE(g_ownLoaded + g_ownSize * 7 + IMG_OWN), "IMAGE");
        if (g_ownColour != 0) {
            colour = g_ownColour;
            g_ownColour = 0;
            CreateFish_Recolour(g_ownImage, colours, colour);
        }
    }
    CreateFish_Animate(dlg);
}

/* 4:0de1 */
void CreateFish_Animate(i16 dlg)
{
    if (g_ownBackdrop != NULL)
        Img_Draw(g_ownDib, g_ownBackdrop, 0, 0, 0, 0, 0, 0, 0, -1, 0);
    if (g_ownTurning != 0) {
        if (g_ownFrames[2] <= g_ownStep) {
            g_ownStep = *g_ownFrames;
            g_ownTurning = 0;
        }
    } else {
        g_ownPos.x += 3 - g_ownFlip * 6;
        if (g_ownFlip == 0 && g_ownRect.right - Img_CellWidth(g_ownImage, g_ownStep) - g_ownRect.left <= g_ownPos.x) {
            if (*g_ownFrames == 2)
                g_ownFlip = !g_ownFlip;
            else {
                g_ownTurning = 1;
                g_ownStep = g_ownFrames[1];
            }
        }
        if (g_ownFlip != 0 && g_ownPos.x <= 9) {
            if (*g_ownFrames == 2)
                g_ownFlip = !g_ownFlip;
            else {
                g_ownTurning = 1;
                g_ownStep = g_ownFrames[1];
            }
        }
        if (g_ownTurning == 0 && g_ownFrames[1] <= g_ownStep)
            g_ownStep = *g_ownFrames;
    }
    if (g_ownImage != NULL) {
        if (g_ownFrames[g_ownStep] & CELL_TURNS)
            g_ownFlip = !g_ownFlip;
        Img_Draw(g_ownDib, g_ownImage, g_ownFrames[g_ownStep] & CELL_NUMBER, 0, 0, 0, 0, g_ownPos.x, g_ownPos.y, 0,
            g_ownFlip);
        g_ownStep++;
    }
    CreateFish_Show(dlg);
}

/* 4:0f54 */
i16 CreateFish_Shape(void)
{
    i16 shape;

    shape = 3;
    if (g_ownAgility == g_ownEndurance && g_ownEndurance > g_ownSpeed)
        shape = 4;
    else if (g_ownSpeed == g_ownEndurance && g_ownEndurance > g_ownAgility)
        shape = 5;
    else if (g_ownAgility == g_ownSpeed && g_ownSpeed > g_ownEndurance)
        shape = 6;
    else if (g_ownSpeed > g_ownAgility && g_ownSpeed > g_ownEndurance)
        shape = 1;
    else if (g_ownAgility > g_ownSpeed && g_ownAgility > g_ownEndurance)
        shape = 0;
    else if (g_ownEndurance > g_ownSpeed && g_ownEndurance > g_ownAgility)
        shape = 2;
    return shape;
}

/* 4:0ffb */
void CreateFish_Layout(void)
{
    i16 i;
    i32 units;
    u16 unitX;
    u16 unitY;

    unitX = (i16)GetDialogBaseUnits();
    unitY = HIWORD(GetDialogBaseUnits());
    units = (i32)unitY * 56;
    g_ownRect.top = (i16)(units / 8);
    units = (i32)unitY * 100;
    g_ownRect.bottom = g_ownRect.top + (i16)(units / 8);
    units = (i32)unitX * 52;
    g_ownRect.left = (i16)(units / 4);
    units = (i32)unitX * 100;
    g_ownRect.right = g_ownRect.left + (i16)(units / 4);
    for (i = 0; i < 5; i++) {
        units = ((i32)i * 14 + 55) * ((i32)unitY);
        g_colourRects[i].top = (i16)(units / 8);
        units = (i32)unitY * 10;
        g_colourRects[i].bottom = g_colourRects[i].top + (i16)(units / 8);
        units = (i32)unitX * 7;
        g_colourRects[i].left = (i16)(units / 4);
        units = (i32)unitX * 35;
        g_colourRects[i].right = g_colourRects[i].left + (i16)(units / 4);
    }
}

/* 4:1156 */
void CreateFish_Free(void)
{
    if (g_ownFrames != NULL) {
        GlobalUnlock(GlobalHandle(g_ownFrames));
        FreeResource(GlobalHandle(g_ownFrames));
        g_ownFrames = NULL;
    }
    if (g_ownImage != NULL) {
        Res_Free(g_ownImage);
        g_ownImage = NULL;
    }
}

/* 4:11b1 */
void CreateFish_DrawColour(i16 n, i16 dc, Image *colours)
{
    ImgFrame *f;
    u8 *row;
    i16 brush;
    i16 oldBrush;
    i16 pen;
    i16 oldPen;
    i32 colour;
    i32 face;

    f = &colours->frame[0];
    row = (u8 *)colours + f->bits + 4;
    row += n * f->pitch;
    SelectPalette(dc, g_palette, 0);
    RealizePalette(dc);
    colour = PALETTEINDEX(*row);
    brush = CreateSolidBrush(colour);
    oldBrush = SelectObject(dc, brush);
    FillRect(dc, &g_colourRects[n], brush);
    SelectObject(dc, oldBrush);
    DeleteObject(brush);
    if (n == g_colourPicked)
        pen = CreatePen(0, 3, 0);
    else {
        face = GetSysColor(COLOR_WINDOW);
        pen = CreatePen(0, 3, face);
    }
    oldPen = SelectObject(dc, pen);
    brush = GetStockObject(NULL_BRUSH);
    oldBrush = SelectObject(dc, brush);
    Rectangle(dc, g_colourRects[n].left - 2, g_colourRects[n].top - 2, g_colourRects[n].right + 2,
        g_colourRects[n].bottom + 2);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(pen);
    DeleteObject(brush);
}

/* 4:134c */
void CreateFish_Recolour(Image *img, Image *colours, i16 colour)
{
    ImgFrame *f;
    u8 *to;
    u8 *from;
    u8 *row;
    i16 x;
    i16 i;
    i16 cell;
    i16 y;
    u8 count;

    f = &colours->frame[0];
    count = f->w;
    to = (u8 *)colours + f->bits + 4;
    from = to + g_ownColour * f->pitch;
    to += colour * f->pitch;
    for (cell = 0; cell < img->count; cell++) {
        f = &img->frame[cell];
        for (y = 0; y < f->h; y++) {
            row = (u8 *)img + f->bits + y * f->pitch + 4;
            for (x = 0; x < f->w; x++) {
                for (i = 0; i < count; i++) {
                    if (row[x] == from[i])
                        row[x] = to[i];
                }
            }
        }
    }
    g_ownColour = colour;
}
