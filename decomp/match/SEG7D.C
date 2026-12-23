#include "ODELL.H"

int g_guideWait;
unsigned g_guideBrush;
LOGFONT g_guideLogFont;
unsigned g_guideFont;
unsigned g_guideSpeciesRes;
unsigned g_guideStep;
int g_guideTurning;
int g_guideFlip;
POINT g_guidePos;
int g_guideFish;
unsigned far *g_guideSpecies;
RECT g_guideRect;
Dib far *g_guideDib;
unsigned g_infoRes;
Image far *g_guideBottom;
Image far *g_guideWater;

/* 7:11ac */
int far GuideFish_Open(int dlg)
{
    g_guideBrush = CreateSolidBrush(0xffffff);
    g_infoRes = LoadLibrary("INFORES.DLL");
    g_guideSpeciesRes = LoadResource(g_fishRes, FindResource(g_fishRes, MAKEINTRESOURCE(0xbb9), MAKEINTRESOURCE(10)));
    g_guideSpecies = LockResource(g_guideSpeciesRes);
    g_guideDib = Dib_Create(310, 275);
    g_guideWater = Res_Lock(g_fishRes, MAKEINTRESOURCE(0xbb8), "IMAGE");
    g_guideBottom = Res_Lock(g_fishRes, MAKEINTRESOURCE(0xbbc), "IMAGE");
    GuideFish_Layout();
    Music_Select(0);
    Music_Start();
    g_guideFish = -1;
    SetTimer(dlg, 900, 100, 0);
    g_guideFont = (int)SendMessage(dlg, 49, 0, 0);
    if (g_guideFont != 0 && GetObject(g_guideFont, 50, (LPSTR)&g_guideLogFont) != 0) {
        g_guideLogFont.lfItalic = 1;
        g_guideFont = CreateFontIndirect(&g_guideLogFont);
        if (g_guideFont != 0)
            SendDlgItemMessage(dlg, 0x41d, 48, g_guideFont, 0);
    }
    return g_infoRes;
}

/* 7:12d2 */
int far GuideFish_Colours(int dc, long lParam)
{
    switch (HIWORD(lParam)) {
    case 4:
        return g_guideBrush;
    case 6:
        SetTextColor(dc, 0);
        SetBkColor(dc, 0xffffff);
        return g_guideBrush;
    }
    return 0;
}

/* 7:1318 */
int far GuideFish_Timer(int dlg, int timer)
{
    if (timer == 900) {
        if (g_mode != 5 && g_guideFish >= 0)
            GuideFish_Animate(dlg);
        return 0;
    } else
        return 1;
}

/* 7:134f */
int far GuideFish_Species(int n)
{
    return g_guideSpecies[n];
}

/* 7:136d */
void far GuideFish_Paint(int dlg)
{
    int dc;
    PAINTSTRUCT ps;

    dc = BeginPaint(dlg, &ps);
    if (g_guideDib != NULL)
        Dib_Show(dc, g_guideDib, 0, 0, g_guideRect.left, g_guideRect.top, g_guideRect.right - g_guideRect.left,
            g_guideRect.bottom - g_guideRect.top);
    EndPaint(dlg, &ps);
}

/* 7:13ce */
void far GuideFish_Show(int dlg)
{
    int dc;

    dc = GetDC(dlg);
    if (g_guideDib != NULL)
        Dib_Show(dc, g_guideDib, 0, 0, g_guideRect.left, g_guideRect.top, g_guideRect.right - g_guideRect.left,
            g_guideRect.bottom - g_guideRect.top);
    ReleaseDC(dlg, dc);
}

/* 7:1426 */
void far GuideFish_Close(int dlg)
{
    DeleteObject(g_guideBrush);
    KillTimer(dlg, 900);
    GlobalUnlock(g_guideSpeciesRes);
    FreeResource(g_guideSpeciesRes);
    if (g_guideFish >= 0)
        GuideFish_Unload(g_guideFish);
    if (g_guideWater != NULL)
        Res_Free(g_guideWater);
    if (g_guideBottom != NULL)
        Res_Free(g_guideBottom);
    if (g_infoRes > 32)
        FreeLibrary(g_infoRes);
    Dib_Free(g_guideDib);
    DeleteObject(g_guideFont);
}

/* 7:14bb */
void far GuideFish_Pick(int dlg, int n)
{
    int res;
    void far *text;
    char line[36];

    LoadString(g_infoRes, n + 168, &line, 35);
    SetWindowText(GetDlgItem(dlg, 0x41d), &line);
    LoadString(g_infoRes, n + (g_metric != 0 ? 376 : 272), &line, 35);
    SetWindowText(GetDlgItem(dlg, 0x41f), &line);
    LoadString(g_infoRes, n + 480, &line, 35);
    SetWindowText(GetDlgItem(dlg, 0x41e), &line);
    res = LoadResource(g_infoRes, FindResource(g_infoRes, (LPCSTR)(n + 500), MAKEINTRESOURCE(10)));
    text = LockResource(res);
    SetWindowText(GetDlgItem(dlg, 0x41b), text);
    GlobalUnlock(res);
    FreeResource(res);
    GuideFish_Start(dlg, n);
}

/* 7:15c5 */
void far GuideFish_Layout(void)
{
    long units;
    unsigned unitX;
    unsigned unitY;

    unitX = (int)GetDialogBaseUnits();
    unitY = HIWORD(GetDialogBaseUnits());
    units = (long)unitY * 73;
    g_guideRect.top = (int)(units / 8);
    units = (long)unitY * 76;
    g_guideRect.bottom = g_guideRect.top + (int)(units / 8);
    units = (long)unitX << 1;
    g_guideRect.left = (int)(units / 4);
    units = (long)unitX * 115;
    g_guideRect.right = g_guideRect.left + (int)(units / 4);
}

/* 7:165e */
void far GuideFish_Start(int dlg, int n)
{
    if (g_guideFish >= 0)
        GuideFish_Unload(g_guideFish);
    g_guideFish = g_guideSpecies[n];
    g_guideWait = 5;
    if (g_guideFish & -0x8000) {
        GuideFish_DrawStill();
        GuideFish_Show(dlg);
        g_guideFish = -1;
    } else {
        if (g_species[g_guideFish].loaded == 0)
            Species_LoadPictures(g_guideFish);
        switch (g_species[g_guideFish].movement) {
        case 0:
            g_guidePos.y = 30;
            g_guidePos.x = 9;
            break;
        case 1:
            g_guidePos.y = g_guideRect.bottom - g_guideRect.top - 12 - Img_CellHeight(g_species[g_guideFish].image, 0);
            g_guidePos.x = 9;
            break;
        case 2:
            g_guidePos.y = g_guideRect.bottom - g_guideRect.top - 60 - Img_CellHeight(g_species[g_guideFish].image, 0);
            g_guidePos.x = g_guideRect.left + 50;
            break;
        }
        g_guideFlip = 0;
        g_guideTurning = 0;
        g_guideStep = *g_species[g_guideFish].frames;
        GuideFish_Animate(dlg);
    }
}

/* 7:1797 */
void far GuideFish_Animate(int dlg)
{
    if (g_species[g_guideFish].movement == 2) {
        if (g_guideWait++ < 5)
            return;
        else
            g_guideWait = 0;
    }
    if (g_species[g_guideFish].movement == 0) {
        if (g_guideWater != NULL)
            Img_Draw(g_guideDib, g_guideWater, 0, 0, 0, 0, 0, 0, 0, -1, 0);
    } else if (g_guideBottom != NULL)
        Img_Draw(g_guideDib, g_guideBottom, 0, 0, 0, 0, 0, 0, 0, -1, 0);
    if (g_guideTurning != 0) {
        if (g_species[g_guideFish].frames[2] <= g_guideStep) {
            g_guideStep = *g_species[g_guideFish].frames;
            g_guideTurning = 0;
        }
    } else if (g_species[g_guideFish].movement != 2) {
        g_guidePos.x += 3 - g_guideFlip * 6;
        if (g_guideFlip == 0 && g_guideRect.right - Img_CellWidth(g_species[g_guideFish].image,
            g_species[g_guideFish].frames[g_guideStep]) - g_guideRect.left <= g_guidePos.x) {
            if (*g_species[g_guideFish].frames == 2)
                g_guideFlip = !g_guideFlip;
            else {
                g_guideTurning = 1;
                g_guideStep = g_species[g_guideFish].frames[1];
            }
        }
        if (g_guideFlip != 0 && g_guidePos.x <= g_guideRect.left) {
            if (*g_species[g_guideFish].frames == 2)
                g_guideFlip = !g_guideFlip;
            else {
                g_guideTurning = 1;
                g_guideStep = g_species[g_guideFish].frames[1];
            }
        }
        if (g_guideTurning == 0 && g_species[g_guideFish].frames[1] <= g_guideStep)
            g_guideStep = *g_species[g_guideFish].frames;
    } else if (g_species[g_guideFish].frames[1] <= g_guideStep)
        g_guideStep = *g_species[g_guideFish].frames;
    if (g_species[g_guideFish].image != NULL) {
        if (g_species[g_guideFish].frames[g_guideStep] & -0x8000)
            g_guideFlip = !g_guideFlip;
        Img_Draw(g_guideDib, g_species[g_guideFish].image, g_species[g_guideFish].frames[g_guideStep] & 0x7fff, 0, 0,
            0, 0, g_guidePos.x, g_guidePos.y, 0, g_guideFlip);
        g_guideStep++;
    }
    GuideFish_Show(dlg);
}

/* 7:1aa7 */
void far GuideFish_DrawStill(void)
{
    void far *img;
    int dc;
    RECT rect;
    int brush;
    int oldBrush;
    int x;
    int y;

    dc = Dib_CreateDC(g_guideDib);
    if (dc != 0) {
        brush = CreateSolidBrush(0x10000e2);
        oldBrush = SelectObject(dc, brush);
        rect.top = 0;
        rect.left = 0;
        rect.bottom = g_guideRect.bottom - g_guideRect.top;
        rect.right = g_guideRect.right - g_guideRect.left;
        FillRect(dc, &rect, brush);
        SelectObject(dc, oldBrush);
        DeleteObject(brush);
        DeleteDC(dc);
    }
    img = Res_Lock(g_fishRes, (LPCSTR)((g_guideFish & 0x7fff) + 0x834), "IMAGE");
    if (img != NULL) {
        x = g_guideRect.right - g_guideRect.left - Img_CellWidth(img, 0) >> 1;
        y = g_guideRect.bottom - g_guideRect.top - Img_CellHeight(img, 0) >> 1;
        Img_Draw(g_guideDib, img, 0, 0, 0, 0, 0, x, y, 0, 0);
        Res_Free(img);
    }
}

/* 7:1bc1 */
void far GuideFish_Unload(int species)
{
    if (g_species[species].loaded != 0) {
        Species_FreePictures(species);
        g_species[species].loaded = 0;
        g_species[species].image = NULL;
    }
}
