#include "ODELL.H"

int g_titleDelay = 100;
RECT g_windowRect = { 0, 0, SCREEN_W, WINDOW_H };
long g_titleNext = 0;
long g_rulersUntil;
int g_bannerCell;
POINT g_bannerPos;
RECT g_bannerRect;
int g_bannerUp;
int g_bannerLoaded;
void far *g_banner;
int g_titleLastStep;
int g_titleStep;
Image far *g_titleFronts[5];
TitleImage g_titleImages[90];
int g_titleChange;
int g_titlePart;
Cell far *g_titleCells;
Step far *g_titleSteps[30];
char g_unused_45c4[4];
Track far *g_titleTracks;
unsigned g_titleFont;
unsigned g_titleTracksMem;
unsigned g_titleCellsMem;
unsigned g_attRes;
char g_unused_45d4[14];

/* 10:0000 */
void far Title_Start(int rulers, int list)
{
    LOGFONT font;

    font.lfHeight = 20;
    font.lfWidth = 0;
    font.lfEscapement = 0;
    font.lfOrientation = 0;
    font.lfWeight = FW_BOLD;
    font.lfItalic = 0;
    font.lfUnderline = 0;
    font.lfStrikeOut = 0;
    font.lfCharSet = 0;
    font.lfOutPrecision = OUT_TT_PRECIS;
    font.lfClipPrecision = 0;
    font.lfQuality = PROOF_QUALITY;
    font.lfPitchAndFamily = FF_SWISS;
    strncpy(font.lfFaceName, "Arial", 31);
    g_titleFont = CreateFontIndirect(&font);
    Dirty_Reset();
    g_attRes = LoadLibrary("ATTRES.DLL");
    g_mode = MODE_TITLE;
    if (rulers == 1) {
        g_titlePart = list;
        g_titleChange = 1;
    } else {
        Screen_LoadBackdrop();
        if (g_backdrop != NULL)
            Img_Draw(g_screenDib, g_backdrop, 0, 0, 0, 0, 0, 0, 0, -1, 0);
        InvalidateRect(g_hwnd, &g_windowRect, 0);
        g_titlePart = 0;
        g_titleChange = 0;
    }
    Title_Load(g_titlePart * 100);
    Title_Restart();
    g_bannerLoaded = 0;
    g_bannerUp = 0;
}

/* 10:0101 */
void far Title_Stop(void)
{
    if (g_bannerLoaded != 0)
        Res_Free(g_banner);
    Title_Free();
    if (g_attRes > HINSTANCE_ERROR)
        FreeLibrary(g_attRes);
    DeleteObject(g_titleFont);
}

/* 10:0141 */
void far Title_ShowRulers(int list)
{
    if (list != g_titlePart) {
        Title_Free();
        g_titlePart = list;
        Title_Load(g_titlePart * 100);
        Title_Restart();
        if (g_bannerLoaded != 0) {
            Res_Free(g_banner);
            g_bannerLoaded = 0;
            g_bannerUp = 0;
        }
    }
    g_mode = MODE_TITLE;
    g_titleChange = 1;
    Title_Tick();
}

/* 10:01a3 */
void far Title_Tick(void)
{
    RECT corner = { 0, 0, 1, 1 };
    int dc;

    if (g_titleChange != 0) {
        if (g_titleChange > 1 && g_mode == MODE_RULERS)
            g_mode = MODE_TITLE;
        if (g_mode == MODE_TITLE) {
            g_mode = MODE_RULERS;
            Screen_LoadBackdrop();
            if (g_backdrop != NULL)
                Img_Draw(g_screenDib, g_backdrop, 0, 0, 0, 0, 0, 0, 0, -1, 0);
            InvalidateRect(g_hwnd, &g_windowRect, 0);
            g_titleNext = GetTickCount();
            g_titleChange = 0;
        } else {
            g_mode = MODE_TITLE;
            g_titleChange = 0;
            Screen_LoadBackdrop();
            if (g_backdrop != NULL)
                Img_Draw(g_screenDib, g_backdrop, 0, 0, 0, 0, 0, 0, 0, -1, 0);
            InvalidateRect(g_hwnd, &g_windowRect, 0);
        }
    }
    if (g_mode == MODE_TITLE) {
        if (GetTickCount() < g_titleNext)
            return;
        g_titleNext = GetTickCount() + (long)g_titleDelay;
        Title_DrawFigures();
        g_titleStep++;
        if (g_titleStep > g_titleLastStep) {
            Title_Free();
            g_titlePart++;
            g_titlePart = g_titlePart % 3;
            Title_Load(g_titlePart * 100);
            Title_Restart();
            g_titleChange = 1;
        }
    } else if (GetTickCount() >= g_titleNext) {
        if (g_bannerUp != 0 && GetTickCount() > g_rulersUntil) {
            Res_Free(g_banner);
            g_titleChange = 1;
            g_bannerLoaded = 0;
            g_titleNext = GetTickCount() + (long)g_titleDelay;
            g_bannerUp = 0;
        }
        g_titleNext = GetTickCount() + (long)g_titleDelay;
        if (g_bannerLoaded == 0) {
            g_banner = Res_Lock(g_fishRes, MAKEINTRESOURCE(IMG_BANNER), "IMAGE");
            g_bannerCell = 0;
            g_bannerPos.x = 60;
            g_bannerPos.y = 330;
            GetClientRect(g_hwnd, &g_bannerRect);
            g_bannerLoaded = 1;
        } else {
            g_bannerCell++;
            g_bannerCell = g_bannerCell % 6;
            if (g_bannerPos.y > 5)
                g_bannerPos.y -= 3;
            else if (g_bannerUp == 0) {
                g_bannerUp = 1;
                g_rulersUntil = GetTickCount() + 4000;
            }
            dc = GetDC(g_hwnd);
            Dirty_Restore(g_screenDib, g_backdrop);
            Dirty_Add(corner);
            Dirty_Add(g_bannerRect);
            Title_DrawImage(g_banner, g_bannerCell, g_bannerPos.x, g_bannerPos.y, &g_bannerRect, 0);
            Dirty_Add(g_bannerRect);
            Title_DrawRulers(g_titlePart);
            Dirty_Merge();
            Dirty_Show(dc, g_screenDib);
            ReleaseDC(g_hwnd, dc);
        }
    }
}

/* 10:04a9 */
void far Title_Load(int first)
{
    CellList far *cells;
    void far *steps;
    int i;
    int track;
    int image;
    int cell;
    int res;
    int cellsRes;
    int found;

    g_titleCellsMem = GlobalAlloc(GHND, 1600);
    g_titleCells = GlobalLock(g_titleCellsMem);
    g_titleTracksMem = GlobalAlloc(GHND, 420);
    g_titleTracks = GlobalLock(g_titleTracksMem);
    for (track = 1; track < TITLE_TRACKS; track++) {
        found = FindResource(g_attRes, (LPSTR)(unsigned)(first + track + RC_TITLE_TRACKS), RT_RCDATA);
        if (found != 0)
            res = LoadResource(g_attRes, found);
        if (res != 0 && found != 0) {
            SetRectEmpty(&g_titleTracks[track].rect);
            g_titleTracks[track].res = res;
            g_titleTracks[track].loaded = 1;
            steps = LockResource(res);
            g_titleLastStep = *(int far *)steps - 1;
            GlobalUnlock(res);
        } else
            g_titleTracks[track].loaded = 0;
    }
    if (g_mode == MODE_TITLE) {
        for (i = 0; i < TITLE_FRONTS; i++)
            g_titleFronts[i] = Res_Lock(g_fishRes, (LPSTR)(unsigned)(i + IMG_TITLE_FRONTS), "IMAGE");
    }
    for (i = 0; i < TITLE_IMAGES; i++)
        g_titleImages[i].loaded = 0;
    cellsRes = LoadResource(g_attRes, FindResource(g_attRes, (LPSTR)(unsigned)(first + RC_TITLE_CELLS), RT_RCDATA));
    cells = LockResource(cellsRes);
    for (i = 0; i < cells->count; i++) {
        cell = cells->cell[i].number;
        g_titleCells[cell] = cells->cell[i];
        image = cells->cell[i].image;
        if (g_titleImages[image].loaded == 0) {
            g_titleImages[image].loaded = 1;
            g_titleImages[image].image = Res_Lock(g_fishRes, (LPSTR)(unsigned)(image + IMG_SPECIES), "IMAGE");
        }
    }
    GlobalUnlock(cellsRes);
    FreeResource(cellsRes);
}

/* 10:06f0 */
void far Title_Free(void)
{
    int i;

    GlobalUnlock(g_titleCellsMem);
    GlobalFree(g_titleCellsMem);
    for (i = 1; i < TITLE_TRACKS; i++) {
        if (g_titleTracks[i].res != 0) {
            GlobalUnlock(g_titleTracks[i].res);
            FreeResource(g_titleTracks[i].res);
        }
    }
    if (g_mode == MODE_TITLE) {
        for (i = 0; i < TITLE_FRONTS; i++)
            Res_Free(g_titleFronts[i]);
    }
    for (i = 0; i < TITLE_IMAGES; i++) {
        if (g_titleImages[i].loaded != 0) {
            g_titleImages[i].loaded = 0;
            if (g_titleImages[i].image != NULL)
                Res_Free(g_titleImages[i].image);
        }
    }
    GlobalUnlock(g_titleTracksMem);
    GlobalFree(g_titleTracksMem);
}

/* 10:07e6 */
void far Title_Restart(void)
{
    g_titleStep = 0;
}

/* 10:07fa */
void far Title_DrawFigures(void)
{
    int i;
    int far *steps;
    Cell cell;
    TitleImage picture;
    int dc;
    Dib far *dib;
    int frontX[5] = { 150, 407, 0, 182, 251 };
    int frontY[5] = { 63, 266, 280, 275, 296 };

    dc = GetDC(g_hwnd);
    dib = g_screenDib;
    Dirty_Restore(g_screenDib, g_backdrop);
    if (g_titleStep > 131 && g_titleStep < 137 && g_titleTracks[17].loaded != 0) {
        steps = LockResource(g_titleTracks[17].res);
        g_titleSteps[17] = (Step far *)(steps + 1);
        cell = g_titleCells[g_titleSteps[17][g_titleStep].cell];
        picture = g_titleImages[cell.image];
        if (picture.loaded != 0) {
            Dirty_Add(g_titleTracks[17].rect);
            Title_DrawImage(picture.image, cell.frame, g_titleSteps[17][g_titleStep].x - 78,
                g_titleSteps[17][g_titleStep].y - 77, &g_titleTracks[17].rect, cell.flip);
            Dirty_Add(g_titleTracks[17].rect);
        }
    }
    Img_Draw(dib, g_titleFronts[0], 0, 0, 0, 0, 0, frontX[0], frontY[0], 0, 0);
    for (i = 1; i < TITLE_TRACKS; i++) {
        if ((i != 17 || g_titleStep <= 131 || g_titleStep >= 137) && g_titleTracks[i].loaded != 0) {
            steps = LockResource(g_titleTracks[i].res);
            g_titleSteps[i] = (Step far *)(steps + 1);
            cell = g_titleCells[g_titleSteps[i][g_titleStep].cell];
            picture = g_titleImages[cell.image];
            if (picture.loaded != 0) {
                Dirty_Add(g_titleTracks[i].rect);
                Title_DrawImage(picture.image, cell.frame, g_titleSteps[i][g_titleStep].x - 78,
                    g_titleSteps[i][g_titleStep].y - 77, &g_titleTracks[i].rect, cell.flip);
                Dirty_Add(g_titleTracks[i].rect);
            } else {
                Dirty_Add(g_titleTracks[i].rect);
                SetRectEmpty(&g_titleTracks[i].rect);
            }
        }
    }
    for (i = 1; i < 5; i++)
        Img_Draw(dib, g_titleFronts[i], 0, 0, 0, 0, 0, frontX[i], frontY[i], 0, 0);
    Dirty_Merge();
    Dirty_Show(dc, g_screenDib);
    ReleaseDC(g_hwnd, dc);
}

/* 10:0b91 */
void far Title_DrawImage(Image far *img, int cell, int x, int y, RECT far *rect, int flip)
{
    ImgFrame far *f;
    char huge *src;
    unsigned char far *dst;
    unsigned row;
    Dib far *dib;
    int srcX;
    int srcY;
    int w;
    int h;

    srcX = 0;
    srcY = 0;
    dib = g_screenDib;
    f = &img->frame[cell];
    src = (char huge *)img + f->bits;
    w = f->w;
    h = f->h;
    if (flip != 0)
        x = x + (f->width - (f->w + f->x));
    else
        x += f->x;
    y += f->y;
    if (g_mode == MODE_TITLE) {
        x = x - ((unsigned)f->width >> 1);
        y = y - ((unsigned)f->height >> 1);
    }
    if (y < 0) {
        h += y;
        if (h < 0)
            h = 0;
        srcY -= y;
        y = 0;
    }
    if ((long)y > dib->bmi.biHeight)
        y = LOWORD(dib->bmi.biHeight) - 1;
    if ((long)(y + h) > dib->bmi.biHeight)
        h = LOWORD(dib->bmi.biHeight) - y;
    if (x < 0) {
        w += x;
        if (w < 0)
            w = 0;
        if (flip == 0)
            srcX -= x;
        x = 0;
    }
    if ((long)x > dib->bmi.biWidth)
        x = LOWORD(dib->bmi.biWidth) - 1;
    if ((long)(x + w) > dib->bmi.biWidth) {
        if (flip != 0)
            srcX = srcX + (w - (LOWORD(dib->bmi.biWidth) - x));
        w = LOWORD(dib->bmi.biWidth) - x;
    }
    row = LOWORD(dib->bmi.biHeight) - y - h;
    dst = dib->bits;
    if (w > 0 && h > 0) {
        if (flip != 0)
            Blit_DrawFlipped(src, srcX, srcY, dst, x, (long)row, f->pitch, dib->bmi.biWidth, w, h, 0);
        else
            Blit_Draw(src, srcX, srcY, dst, x, (long)row, f->pitch, dib->bmi.biWidth, w, h, 0);
    } else {
        rect->left = 0;
        rect->top = 0;
        rect->right = 1;
        rect->bottom = 1;
    }
    rect->left = x;
    rect->top = y;
    rect->right = w > 0 ? x + w : 1;
    rect->bottom = h > 0 ? y + h : 1;
}

/* 10:0e5a */
void far Title_DrawRulers(int list)
{
    int dc;
    RECT rect;
    int oldFont;

    GetClientRect(g_hwnd, &rect);
    rect.left += 30;
    rect.right -= 30;
    rect.top += 70;
    dc = Dib_CreateDC(g_screenDib);
    if (dc != 0) {
        oldFont = SelectObject(dc, g_titleFont);
        Rulers_DrawList(dc, list, &rect);
        SelectObject(dc, oldFont);
        DeleteDC(dc);
    }
}
