#include "ODELL.H"

int g_0172[3] = {
    100, 400, 800
};
int g_0178[5] = {
    0, 200, 400, 600, 800
};
int g_0d5e;
int g_0d60;
void far *g_0d62;
RECT g_0d66[5];
int g_0d8e;
int g_0d90;
unsigned g_0d92;
int g_0d94;
int g_0d96;
POINT g_0d98;
int g_0d9c;
Dib far *g_0d9e;
Image far *g_0da2;
RECT g_0da6;
char g_0dae[2];
int g_0db0;
int g_0db2;
char g_0db4[25];
Image far *g_0dcd;
unsigned far *g_0dd1;

/* 4:0000 */
int FAR PASCAL DlgCreateAFish(unsigned a_e, unsigned a_c, unsigned a_a, long a_6)
{
    int v_4;
    int v_6;
    int v_8;
    int v_a;
    int v_c;
    int v_e;
    int v_10;
    int v_12;
    void far *v_16;
    POINT v_1a;
    /* the compiler's temporary for a switch is at switch_temp_1e */
    /* the compiler's temporary for a switch is at switch_temp_1c */

    switch (a_c) {
    case 272:
        g_0d90 = 1;
        g_0d9e = Dib_Create(310, 275);
        g_0da2 = Res_Lock(g_0d02, MAKEINTRESOURCE(0xbb8), "IMAGE");
        if (g_0da2 != NULL)
            sub_2_0e19(g_0d9e, g_0da2, 0, 0, 0, 0, 0, 0, 0, -1, 0);
        g_0d62 = Res_Lock(g_0cae, MAKEINTRESOURCE(0x3eb), "IMAGE");
        sub_4_0ffb();
        g_0cdc = 0;
        g_0cde = 0;
        g_0ce0 = 0;
        g_0cec = 1;
        g_0ce4 = 0;
        g_0ce6 = 0;
        g_0ce2 = sub_4_0f54();
        lstrcpy(g_0cc8, "My Fish");
        g_0d60 = 0x5dc;
        g_0cee = 0;
        for (v_4 = 0; v_4 < 3; v_4++)
            SendDlgItemMessage(a_e, 0x40d, 0x403, 0, 0);
        SendDlgItemMessage(a_e, 0x40d, 0x40e, 0, 0);
        for (v_4 = 0; v_4 < 5; v_4++)
            SendDlgItemMessage(a_e, 0x40e, 0x403, 0, 0);
        SendDlgItemMessage(a_e, 0x40e, 0x40e, 0, 0);
        SendDlgItemMessage(a_e, 0x40f, 0x401, 1, 0);
        v_8 = GetDlgItem(a_e, 0x40c);
        SetScrollRange(v_8, 2, 1, 11, 1);
        SetScrollPos(v_8, 2, 0, 1);
        SetWindowText(GetDlgItem(a_e, 0x3f7), itoa(g_0cdc, g_0db4, 10));
        v_8 = GetDlgItem(a_e, 0x413);
        SetScrollRange(v_8, 2, 1, 11, 1);
        SetScrollPos(v_8, 2, 0, 1);
        SetWindowText(GetDlgItem(a_e, 0x3f8), itoa(g_0cde, g_0db4, 10));
        v_8 = GetDlgItem(a_e, 0x415);
        SetScrollRange(v_8, 2, 1, 11, 1);
        SetScrollPos(v_8, 2, 0, 1);
        SetWindowText(GetDlgItem(a_e, 0x3f9), itoa(g_0ce0, g_0db4, 10));
        SendDlgItemMessage(a_e, 0x40f, 0x401, 1, 0);
        g_0d5e = sub_4_0b10(a_e, g_0d60);
        SendDlgItemMessage(a_e, 0x3fa, 12, 0, g_0cc8);
        SendDlgItemMessage(a_e, 0x3fa, 0x415, 20, 0);
        SetTimer(a_e, 900, 100, 0);
        g_0d98.x = 9;
        g_0d98.y = 30;
        g_0d96 = 0;
        g_0d94 = 0;
        g_0d9c = -1;
        g_0d92 = 6;
        sub_4_0d32(a_e, g_0d62);
        g_0d8e = 0;
        SetFocus(GetDlgItem(a_e, 0x3fa));
        Music_Select(2);
        Music_Start();
        sub_2_1eae(a_e);
        return 0;
    case 8:
        Music_Stop();
        break;
    case 513:
    case 516:
    case 519:
        if (GetActiveWindow() != a_e || g_0cac != 5) {
            v_1a.x = LOWORD(a_6);
            v_1a.y = HIWORD(a_6);
            v_6 = -1;
            v_4 = 0;
            do {
                if (PtInRect(&g_0d66[v_4], v_1a) != 0)
                    v_6 = v_4;
                
            } while (++v_4 < 5 && v_6 < 0);
            if (v_6 >= 0 && v_6 != g_0d8e) {
                v_c = g_0d8e;
                g_0d8e = v_6;
                v_a = GetDC(a_e);
                sub_4_11b1(v_c, v_a, g_0d62);
                sub_4_11b1(v_6, v_a, g_0d62);
                ReleaseDC(a_e, v_a);
                sub_4_134c(g_0dcd, g_0d62, v_6);
                break;
            }
        } else
            return 1;
    case 275:
        if (a_a == 900) {
            if (g_0cac != 5 && g_0d9c >= 0)
                sub_4_0de1(a_e);
            break;
        } else
            return 1;
    case 15:
        {
        PAINTSTRUCT v_3e;
        
        v_a = BeginPaint(a_e, &v_3e);
        for (v_4 = 0; v_4 < 5; v_4++)
            sub_4_11b1(v_4, v_a, g_0d62);
        sub_4_0cf4(v_a);
        EndPaint(a_e, &v_3e);
        break;
        }
    case 43:
        if (a_a == 0x40e || a_a == 0x40d) {
            sub_4_0909(a_6);
            return 1;
        } else
            break;
    case 273:
        switch (a_a) {
        case 1:
            EndDialog(a_e, 1);
            v_10 = (int)SendDlgItemMessage(a_e, 0x3fa, 0x414, 0, g_0cc8);
            if (v_10 == 0)
                lstrcpy(g_0cc8, "Unknown Fish");
            else
                g_0cc8[v_10] = 0;
            v_4 = (int)SendDlgItemMessage(a_e, 0x411, 0x400, 0, 0);
            g_0cec = v_4 + 1;
            switch (g_0ce6) {
            case 0:
                g_0ce8 = 0;
                break;
            case 1:
                g_0ce8 = 11;
                break;
            case 2:
                g_0ce8 = 2;
                break;
            case 3:
                g_0ce8 = 6;
                break;
            case 4:
                g_0ce6 = 0;
                break;
            }
            v_12 = LoadResource(g_0d06, FindResource(g_0d06, MAKEINTRESOURCE(146), MAKEINTRESOURCE(10)));
            if (v_12 != 0) {
                v_16 = LockResource(v_12);
                v_4 = g_0ce4 + (g_0ce2 + (g_0ce6 == 4)) * 3 + (g_0cec - 1 << 3) * 3;
                g_0cea = *(int far *)((char far *)v_16 + v_4 * 2);
                GlobalUnlock(v_12);
                FreeResource(v_12);
            }
            return 0;
        case 2:
            if (v_6 != 0)
                sub_4_134c(g_0dcd, g_0d62, 0);
            EndDialog(a_e, 0);
            if (g_0d9c >= 0)
                sub_4_1156();
            return 0;
        case 0x40d:
        case 0x40e:
            if (HIWORD(a_6) == 1) {
                v_6 = (int)SendMessage(LOWORD(a_6), 0x407, 0, 0);
                v_e = 0;
                switch (a_a) {
                case 0x40d:
                    if (v_6 >= g_0db2) {
                        v_6 = g_0ce4;
                        v_e = 1;
                    } else
                        g_0ce4 = v_6;
                    break;
                case 0x40e:
                    if (v_6 >= g_0db0) {
                        v_6 = g_0ce6;
                        v_e = 1;
                    } else
                        g_0ce6 = v_6;
                    break;
                default:
                    break;
                }
                if (v_e != 0)
                    SendMessage(LOWORD(a_6), 0x40e, v_6, 0);
                else {
                    g_0d5e = sub_4_0b10(a_e, g_0d60);
                    if (a_a == 0x40d) {
                        g_0ce2 = sub_4_0f54();
                        sub_4_0d32(a_e, g_0d62);
                    }
                }
            }
            return 0;
        }
        break;
    case 276:
        v_6 = GetScrollPos(HIWORD(a_6), 2);
        v_c = v_6;
        switch (a_a) {
        case 0:
            v_6--;
            break;
        case 1:
            v_6++;
            break;
        case 2:
            v_6 -= 3;
            break;
        case 3:
            v_6 += 3;
            break;
        case 6:
            v_6 = 1;
            break;
        case 7:
            v_6 = 11;
            break;
        case 4:
            v_6 = LOWORD(a_6);
            break;
        }
        if (v_6 < 1)
            v_6 = 1;
        if (v_6 > 11)
            v_6 = 11;
        if (v_6 > v_c) {
            while (g_0d5e + (v_6 - v_c) * 50 > g_0d60)
                v_6--;
        }
        if (v_6 != v_c) {
            SetScrollPos(HIWORD(a_6), 2, v_6, 1);
            g_0d5e = sub_4_0b10(a_e, g_0d60);
            g_0ce2 = sub_4_0f54();
            sub_4_0d32(a_e, g_0d62);
        }
        break;
    case 2:
        KillTimer(a_e, 900);
        if (g_0da2 != NULL)
            Res_Free(g_0da2);
        if (g_0d62 != NULL)
            Res_Free(g_0d62);
        Dib_Free(g_0d9e);
        break;
    }
    return 0;
}

/* 4:0842 */
void far sub_4_0842(void)
{
    int v_4;
    int v_6;
    void far *v_a;

    v_a = Res_Lock(g_0cae, MAKEINTRESOURCE(0x3eb), "IMAGE");
    v_4 = LoadResource(g_0d04, FindResource(g_0d04, (LPSTR)(unsigned)(g_0ce2 + 0xc1c), MAKEINTRESOURCE(10)));
    if (v_4 != 0) {
        g_0dd1 = LockResource(v_4);
        g_0dcd = Res_Lock(g_0d02, (LPSTR)(unsigned)(g_0ce2 + g_0ce4 * 7 + 0x898), "IMAGE");
        if (g_0cee != 0) {
            v_6 = g_0cee;
            g_0cee = 0;
            sub_4_134c(g_0dcd, v_a, v_6);
        }
    }
    if (v_a != NULL)
        Res_Free(v_a);
}

/* 4:0909 */
void far sub_4_0909(DRAWITEMSTRUCT far *a_6)
{
    int v_4;
    long v_8;
    long v_c;
    long v_10;
    char v_1a[10];
    int v_1c;
    char far *v_28[3] = { "Small", "Medium", "Large" };
    char far *v_3c[5] = { "None", "Sonic Blast", "Electric Shock", "Squirt Ink", "Poisonous" };
    char v_5a[30];

    v_8 = GetTextColor(a_6->hDC);
    v_10 = GetBkColor(a_6->hDC);
    v_c = v_10;
    if (a_6->itemState & 1) {
        SetTextColor(a_6->hDC, GetSysColor(14));
        v_10 = GetSysColor(13);
        SetBkColor(a_6->hDC, v_10);
    }
    v_4 = CreateSolidBrush(v_10);
    FillRect(a_6->hDC, &a_6->rcItem, v_4);
    DeleteObject(v_4);
    v_1c = 0;
    switch (a_6->CtlID) {
    case 0x40d:
        strcpy(&v_5a, v_28[a_6->itemID]);
        itoa(g_0172[a_6->itemID], &v_1a, 10);
        if (a_6->itemID >= g_0db2)
            v_1c = 1;
        break;
    case 0x40e:
        strcpy(&v_5a, v_3c[a_6->itemID]);
        itoa(g_0178[a_6->itemID], &v_1a, 10);
        if (a_6->itemID >= g_0db0)
            v_1c = 1;
        break;
    }
    if (v_1c != 0)
        SetTextColor(a_6->hDC, GetSysColor(17));
    DrawText(a_6->hDC, &v_5a, lstrlen(&v_5a), &a_6->rcItem, 0);
    DrawText(a_6->hDC, &v_1a, lstrlen(&v_1a), &a_6->rcItem, 2);
    SetTextColor(a_6->hDC, v_8);
    SetBkColor(a_6->hDC, v_c);
}

/* 4:0b10 */
int far sub_4_0b10(int a_6, int a_8)
{
    int v_4;
    int v_6;
    int v_8;

    g_0cdc = (GetScrollPos(GetDlgItem(a_6, 0x40c), 2) - 1) * 50;
    v_4 = g_0cdc;
    SetWindowText(GetDlgItem(a_6, 0x3f7), itoa(g_0cdc, g_0db4, 10));
    g_0cde = (GetScrollPos(GetDlgItem(a_6, 0x413), 2) - 1) * 50;
    v_4 = v_4 + g_0cde;
    SetWindowText(GetDlgItem(a_6, 0x3f8), itoa(g_0cde, g_0db4, 10));
    g_0ce0 = (GetScrollPos(GetDlgItem(a_6, 0x415), 2) - 1) * 50;
    v_4 = v_4 + g_0ce0;
    SetWindowText(GetDlgItem(a_6, 0x3f9), itoa(g_0ce0, g_0db4, 10));
    v_6 = (int)SendDlgItemMessage(a_6, 0x40d, 0x407, 0, 0);
    v_4 += g_0172[v_6];
    v_8 = (int)SendDlgItemMessage(a_6, 0x40e, 0x407, 0, 0);
    v_4 += g_0178[v_8];
    g_0db2 = v_6;
    while (v_4 - g_0172[v_6] + g_0172[g_0db2] <= a_8 && g_0db2 < 3)
        g_0db2++;
    g_0db0 = v_8;
    while (v_4 - g_0178[v_8] + g_0178[g_0db0] <= a_8 && g_0db0 < 5)
        g_0db0++;
    SetWindowText(GetDlgItem(a_6, 0x3fb), itoa(a_8 - v_4, g_0db4, 10));
    return v_4;
}

/* 4:0cc5 */
void far sub_4_0cc5(int a_6)
{
    int v_4;

    v_4 = GetDC(a_6);
    sub_4_0cf4(v_4);
    ReleaseDC(a_6, v_4);
}

/* 4:0cf4 */
void far sub_4_0cf4(int a_6)
{
    if (g_0d9e != NULL)
        Dib_Show(a_6, g_0d9e, 0, 0, g_0da6.left, g_0da6.top, g_0da6.right - g_0da6.left, g_0da6.bottom - g_0da6.top);
}

/* 4:0d32 */
void far sub_4_0d32(int a_6, void far *a_8)
{
    int v_4;
    int v_6;

    if (g_0d9c >= 0)
        sub_4_1156();
    g_0d9c = g_0ce2;
    v_4 = LoadResource(g_0d04, FindResource(g_0d04, (LPSTR)(unsigned)(g_0d9c + 0xc1c), MAKEINTRESOURCE(10)));
    if (v_4 != 0) {
        g_0dd1 = LockResource(v_4);
        g_0dcd = Res_Lock(g_0d02, (LPSTR)(unsigned)(g_0d9c + g_0ce4 * 7 + 0x898), "IMAGE");
        if (g_0cee != 0) {
            v_6 = g_0cee;
            g_0cee = 0;
            sub_4_134c(g_0dcd, a_8, v_6);
        }
    }
    sub_4_0de1(a_6);
}

/* 4:0de1 */
void far sub_4_0de1(int a_6)
{
    if (g_0da2 != NULL)
        sub_2_0e19(g_0d9e, g_0da2, 0, 0, 0, 0, 0, 0, 0, -1, 0);
    if (g_0d94 != 0) {
        if (g_0dd1[2] <= g_0d92) {
            g_0d92 = *g_0dd1;
            g_0d94 = 0;
        }
    } else {
        g_0d98.x += 3 - g_0d96 * 6;
        if (g_0d96 == 0 && g_0da6.right - Img_CellWidth(g_0dcd, g_0d92) - g_0da6.left <= g_0d98.x) {
            if (*g_0dd1 == 2)
                g_0d96 = !g_0d96;
            else {
                g_0d94 = 1;
                g_0d92 = g_0dd1[1];
            }
        }
        if (g_0d96 != 0 && g_0d98.x <= 9) {
            if (*g_0dd1 == 2)
                g_0d96 = !g_0d96;
            else {
                g_0d94 = 1;
                g_0d92 = g_0dd1[1];
            }
        }
        if (g_0d94 == 0 && g_0dd1[1] <= g_0d92)
            g_0d92 = *g_0dd1;
    }
    if (g_0dcd != NULL) {
        if (g_0dd1[g_0d92] & -0x8000)
            g_0d96 = !g_0d96;
        sub_2_0e19(g_0d9e, g_0dcd, g_0dd1[g_0d92] & 0x7fff, 0, 0, 0, 0, g_0d98.x, g_0d98.y, 0, g_0d96);
        g_0d92++;
    }
    sub_4_0cc5(a_6);
}

/* 4:0f54 */
int far sub_4_0f54(void)
{
    int v_4;

    v_4 = 3;
    if (g_0ce0 == g_0cde && g_0cde > g_0cdc)
        v_4 = 4;
    else if (g_0cdc == g_0cde && g_0cde > g_0ce0)
        v_4 = 5;
    else if (g_0ce0 == g_0cdc && g_0cdc > g_0cde)
        v_4 = 6;
    else if (g_0cdc > g_0ce0 && g_0cdc > g_0cde)
        v_4 = 1;
    else if (g_0ce0 > g_0cdc && g_0ce0 > g_0cde)
        v_4 = 0;
    else if (g_0cde > g_0cdc && g_0cde > g_0ce0)
        v_4 = 2;
    return v_4;
}

/* 4:0ffb */
void far sub_4_0ffb(void)
{
    int v_4;
    long v_8;
    unsigned v_a;
    unsigned v_c;

    v_a = (int)GetDialogBaseUnits();
    v_c = HIWORD(GetDialogBaseUnits());
    v_8 = (long)v_c * 56;
    g_0da6.top = (int)(v_8 / 8);
    v_8 = (long)v_c * 100;
    g_0da6.bottom = g_0da6.top + (int)(v_8 / 8);
    v_8 = (long)v_a * 52;
    g_0da6.left = (int)(v_8 / 4);
    v_8 = (long)v_a * 100;
    g_0da6.right = g_0da6.left + (int)(v_8 / 4);
    for (v_4 = 0; v_4 < 5; v_4++) {
        v_8 = ((long)v_4 * 14 + 55) * ((long)v_c);
        g_0d66[v_4].top = (int)(v_8 / 8);
        v_8 = (long)v_c * 10;
        g_0d66[v_4].bottom = g_0d66[v_4].top + (int)(v_8 / 8);
        v_8 = (long)v_a * 7;
        g_0d66[v_4].left = (int)(v_8 / 4);
        v_8 = (long)v_a * 35;
        g_0d66[v_4].right = g_0d66[v_4].left + (int)(v_8 / 4);
    }
}

/* 4:1156 */
void far sub_4_1156(void)
{
    if (g_0dd1 != NULL) {
        GlobalUnlock(HIWORD(g_0dd1) - 1);
        FreeResource(HIWORD(g_0dd1) - 1);
        g_0dd1 = NULL;
    }
    if (g_0dcd != NULL) {
        Res_Free(g_0dcd);
        g_0dcd = NULL;
    }
}

/* 4:11b1 */
void far sub_4_11b1(int a_6, int a_8, Image far *a_a)
{
    ImgFrame far *v_6;
    unsigned char huge *v_a;
    int v_c;
    int v_e;
    int v_10;
    int v_12;
    long v_16;
    long v_1a;

    v_6 = &a_a->frame[0];
    v_a = (unsigned char huge *)a_a + v_6->bits + 4;
    v_a += a_6 * v_6->f_04;
    SelectPalette(a_8, g_0094, 0);
    RealizePalette(a_8);
    v_16 = PALETTEINDEX(*v_a);
    v_c = CreateSolidBrush(v_16);
    v_e = SelectObject(a_8, v_c);
    FillRect(a_8, &g_0d66[a_6], v_c);
    SelectObject(a_8, v_e);
    DeleteObject(v_c);
    if (a_6 == g_0d8e)
        v_10 = CreatePen(0, 3, 0);
    else {
        v_1a = GetSysColor(5);
        v_10 = CreatePen(0, 3, v_1a);
    }
    v_12 = SelectObject(a_8, v_10);
    v_c = GetStockObject(5);
    v_e = SelectObject(a_8, v_c);
    Rectangle(a_8, g_0d66[a_6].left - 2, g_0d66[a_6].top - 2, g_0d66[a_6].right + 2, g_0d66[a_6].bottom + 2);
    SelectObject(a_8, v_12);
    SelectObject(a_8, v_e);
    DeleteObject(v_10);
    DeleteObject(v_c);
}

/* 4:134c */
void far sub_4_134c(Image far *a_6, Image far *a_a, int a_e)
{
    ImgFrame far *v_6;
    unsigned char huge *v_a;
    unsigned char huge *v_e;
    unsigned char huge *v_12;
    int v_14;
    int v_16;
    int v_18;
    int v_1a;
    unsigned char v_1b;

    v_6 = &a_a->frame[0];
    v_1b = v_6->w;
    v_a = (unsigned char huge *)a_a + v_6->bits + 4;
    v_e = v_a + g_0cee * v_6->f_04;
    v_a += a_e * v_6->f_04;
    for (v_18 = 0; v_18 < a_6->count; v_18++) {
        v_6 = &a_6->frame[v_18];
        for (v_1a = 0; v_1a < v_6->h; v_1a++) {
            v_12 = (unsigned char huge *)a_6 + v_6->bits + v_1a * v_6->f_04 + 4;
            for (v_14 = 0; v_14 < v_6->w; v_14++) {
                for (v_16 = 0; v_16 < v_1b; v_16++) {
                    if (v_12[v_14] == v_e[v_16])
                        v_12[v_14] = v_a[v_16];
                }
            }
        }
    }
    g_0cee = a_e;
}
