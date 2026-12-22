#include "ODELL.H"

RECT far *g_056c = NULL;
void far *g_0570 = NULL;
void far *g_0574 = NULL;
RECT g_141a;
RECT g_1422;
char g_142a[2];
int g_142c[20];
RECT g_1454[20];
int g_14f4;
unsigned g_14f6;
unsigned g_14f8;
unsigned g_14fa;
unsigned g_14fc;

/* 7:03aa */
void far sub_7_03aa(POINT far *a_6, int a_a)
{
    char v_3a[55];
    char v_72[55] = "";

    if (a_a >= 0)
        sub_7_06c6(a_a, &v_3a, v_72);
    else {
        a_a = sub_7_0d86(a_6);
        if (a_a >= 0)
            sub_7_067e(a_a, &v_3a);
    }
    if (a_a >= 0) {
        if (lstrlen(v_72) > 2)
            sub_7_0a03(g_hwnd, a_6, &v_3a, v_72);
        else
            sub_7_0a03(g_hwnd, a_6, &v_3a, NULL);
        g_0cac = 4;
        Cursor_Set(0, 0);
    }
}

/* 7:0458 */
void far sub_7_0458(POINT far *a_6)
{
    char pad_2[1];           /* not used */
    char v_a[7] = "Sponge";

    sub_7_0a03(g_hwnd, a_6, v_a, NULL);
    g_0cac = 4;
    Cursor_Set(0, 0);
}

/* 7:04a8 */
void far sub_7_04a8(int a_6)
{
    int v_4;
    int v_6;
    int v_8;
    int v_a;

    g_14fc = LoadLibrary("PNTRES.DLL");
    g_14fa = LoadResource(g_14fc, FindResource(g_14fc, (LPSTR)(unsigned)(a_6 + 609), MAKEINTRESOURCE(10)));
    g_056c = LockResource(g_14fa);
    g_14f8 = LoadResource(g_14fc, FindResource(g_14fc, (LPSTR)(unsigned)(a_6 + 618), MAKEINTRESOURCE(10)));
    g_0570 = LockResource(g_14f8);
    g_14f6 = LoadResource(g_14fc, FindResource(g_14fc, (LPSTR)(unsigned)(a_6 + 600), MAKEINTRESOURCE(10)));
    g_0574 = LockResource(g_14f6);
    g_14f4 = *(int far *)g_0570;
    for (v_4 = 0; v_4 < g_14f4; v_4++) {
        SetRectEmpty(&g_1454[v_4]);
        v_8 = *(int far *)((char far *)g_0570 + 2 + v_4 * 2);
        v_a = *(int far *)((char far *)g_0570 + 2 + (v_4 + 1) * 2);
        g_142c[v_4] = v_a - v_8;
        g_1454[v_4] = g_056c[v_8];
        for (v_6 = v_8 + 1; v_6 < v_a; v_6++)
            UnionRect(&g_1454[v_4], &g_056c[v_6], &g_1454[v_4]);
    }
}

/* 7:0615 */
void far sub_7_0615(void)
{
    if (g_14fa != 0) {
        GlobalUnlock(g_14fa);
        FreeResource(g_14fa);
    }
    if (g_14f8 != 0) {
        GlobalUnlock(g_14f8);
        FreeResource(g_14f8);
    }
    if (g_14f6 != 0) {
        GlobalUnlock(g_14f6);
        FreeResource(g_14f6);
    }
    if (g_14fc > 32)
        FreeLibrary(g_14fc);
}

/* 7:067e */
void far sub_7_067e(int a_6, char far *a_8)
{
    int v_4;

    v_4 = *(int far *)((char far *)g_0574 + a_6 * 2) - 1;
    LoadString(g_14fc, v_4 + 1, a_8, 55);
    if (v_4 < 18)
        lstrcat(a_8, " Coral");
}

/* 7:06c6 */
void far sub_7_06c6(int a_6, char far *a_8, char far *a_c)
{
    int v_4;
    int v_6;
    /* the compiler's temporary for a switch is at switch_temp_a */

    v_4 = 0;
    *a_8 = 0;
    *a_c = 0;
    if (g_0cb0 == 3 && a_6 == 0)
        lstrcpy(a_8, g_0cc8);
    else
        LoadString(g_0d06, g_fish[a_6].species + 0x44d, a_8, 55);
    if (a_6 == 0)
        sub_7_09bd(a_c, 22);
    else {
        v_6 = LOWORD(g_fish[a_6].state);
        v_6 &= ~0x10000;
        v_6 &= ~0x100000;
        v_6 &= ~0x200000;
        v_6 &= ~0x400000;
        v_6 &= ~0x800000;
        v_6 &= ~8;
        switch (g_fish[a_6].state) {
        case 0:
            sub_7_09bd(a_c, 1);
            break;
        case 1:
            sub_7_09bd(a_c, 2);
            break;
        case 2:
            sub_7_09bd(a_c, 3);
            v_4 = 1;
            break;
        case 4:
            sub_7_09bd(a_c, 4);
            v_4 = 1;
            break;
        case 16:
            sub_7_09bd(a_c, 5);
            v_4 = 1;
            break;
        case 0x20000:
        case 0x40000:
            sub_7_09bd(a_c, 6);
            v_4 = 1;
            break;
        case 32:
            sub_7_09bd(a_c, 8);
            v_4 = 1;
            break;
        case 64:
            sub_7_09bd(a_c, 9);
            break;
        case 0x4000:
            sub_7_09bd(a_c, 10);
            break;
        case 128:
            if (g_fish[a_6].species = 42)
                sub_7_09bd(a_c, 19);
            else
                sub_7_09bd(a_c, 11);
            break;
        case 256:
            sub_7_09bd(a_c, 12);
            break;
        case 512:
            sub_7_09bd(a_c, 13);
            break;
        case 0x400:
        case 0x8000:
            sub_7_09bd(a_c, 14);
            break;
        case 0x800:
            sub_7_09bd(a_c, 15);
            v_4 = 1;
            break;
        case 0x2000:
            sub_7_09bd(a_c, 16);
            break;
        case 0x1000:
            sub_7_09bd(a_c, 17);
            break;
        case 0x800000:
            sub_7_09bd(a_c, 21);
            v_4 = 1;
            break;
        case 0x100000:
            break;
        default:
            break;
        }
    }
    if (v_4 != 0) {
        int v_c;
        char v_4a[56];
        
        v_c = g_fish[g_fish[a_6].other].species;
        if (g_fish[a_6].other != 255) {
            char v_12[6] = "some ";
            
            switch (g_fish[g_fish[a_6].other].species) {
            case 77:
            case 78:
            case 79:
            case 80:
                a_c[lstrlen(a_c) - 2] = 0;
                lstrcat(a_c, &v_12);
                break;
            default:
                break;
            }
            if (g_0cb0 == 3 && v_c == 20) {
                lstrcpy(v_4a, g_0cc8);
                g_fish[a_6].state = 0x100000;
            } else
                LoadString(g_0d06, g_fish[g_fish[a_6].other].species + 0x44d, v_4a, 55);
            lstrcat(a_c, v_4a);
        }
    }
}

/* 7:09bd */
void far sub_7_09bd(char far *a_6, int a_a)
{
    char v_3a[56];

    LoadString(g_0d06, a_a + 0x4b0, &v_3a, 55);
    lstrcat(a_6, &v_3a);
    lstrcat(a_6, " ");
}

/* 7:0a03 */
void far sub_7_0a03(int a_6, POINT far *a_8, char far *a_c, char far *a_10)
{
    long v_6;
    long v_a;
    int v_c;
    RECT v_14;
    int v_16;
    int v_18;
    int v_1a;
    int v_1c;
    int v_1e;
    long v_22;
    long v_26;
    int v_28;
    int v_2a;
    unsigned v_2c;
    int v_2e;
    int v_30;
    char v_a0[112];

    v_2c = 143;
    v_2e = 8;
    v_30 = 0;
    v_c = GetDC(a_6);
    g_1422.left = a_8->x + 2;
    g_1422.bottom = a_8->y - v_2e + 4;
    if (g_1422.bottom > 320) {
        a_8->y = 320 - v_2e + 4;
        g_1422.bottom = a_8->y - v_2e + 4;
    }
    v_22 = GetTextExtent(v_c, a_c, lstrlen(a_c));
    v_26 = 0;
    if (a_10 != NULL)
        v_26 = GetTextExtent(v_c, a_10, lstrlen(a_10));
    v_28 = LOWORD(v_22) > LOWORD(v_26) ? LOWORD(v_22) : LOWORD(v_26);
    v_28 += 20;
    v_2a = HIWORD(v_22) + HIWORD(v_26) + 10;
    g_1422.right = g_1422.left + v_28;
    if (g_1422.right > 512) {
        if (g_1422.right - 512 > 14) {
            v_2c = 145;
            v_30 = 8;
        }
        g_1422.right = 511;
        g_1422.left = g_1422.right - v_28;
    }
    g_1422.top = g_1422.bottom - v_2a;
    if (g_1422.top < 0) {
        v_2e = 0;
        g_1422.top = a_8->y;
        g_1422.bottom = g_1422.top + v_2a;
        v_2c = 144;
    }
    v_1e = LoadIcon(g_0d06, MAKEINTRESOURCE(v_2c));
    g_141a.left = a_8->x - v_30;
    g_141a.top = a_8->y - v_2e;
    g_141a.right = a_8->x + 16;
    g_141a.bottom = a_8->y + 16;
    DrawIcon(v_c, g_141a.left, g_141a.top, v_1e);
    DestroyIcon(v_1e);
    v_16 = GetStockObject(7);
    v_18 = SelectObject(v_c, v_16);
    v_1a = GetStockObject(0);
    v_1c = SelectObject(v_c, v_1a);
    v_14 = g_1422;
    v_14.left += 4;
    v_14.top += 4;
    v_14.right -= 4;
    v_14.bottom -= 4;
    RoundRect(v_c, g_1422.left, g_1422.top, g_1422.right, g_1422.bottom, 16, 16);
    SelectObject(v_c, v_18);
    SelectObject(v_c, v_1c);
    v_6 = SetTextColor(v_c, 0);
    v_a = SetBkColor(v_c, 0xffffff);
    lstrcpy(&v_a0, a_c);
    lstrcat(&v_a0, "\r\n");
    if (a_10 != NULL)
        lstrcat(&v_a0, a_10);
    DrawText(v_c, &v_a0, lstrlen(&v_a0), &v_14, 1);
    SetTextColor(v_c, v_6);
    SetBkColor(v_c, v_a);
    ReleaseDC(a_6, v_c);
}

/* 7:0cba */
void far sub_7_0cba(int a_6)
{
    g_0cac = 3;
    InvalidateRect(a_6, &g_1422, 0);
    InvalidateRect(a_6, &g_141a, 0);
}

/* 7:0cea */
int far sub_7_0cea(POINT far *a_6)
{
    int v_4;
    int v_6;
    RECT v_e;
    Sprite far *v_12;

    v_4 = g_firstOnScreen[g_fish->screen];
    v_6 = -1;
    v_12 = g_stage->last;
    while (v_12 != NULL) {
        v_e = v_12->cur.rect;
        InflateRect(&v_e, 5, 5);
        if (PtInRect(&v_e, *a_6) != 0 && v_12->species != 78)
            v_6 = v_12->slot;
        v_12 = v_12->prev;
    }
    return v_6;
}

/* 7:0d86 */
int far sub_7_0d86(POINT far *a_6)
{
    int v_4;
    unsigned v_6;
    int v_8;
    int v_a;
    int v_c;

    v_4 = -1;
    for (v_6 = 0; v_4 < 0 && v_6 < g_14f4; v_6++) {
        if (PtInRect(&g_1454[v_6], *a_6) != 0) {
            v_a = *(int far *)((char far *)g_0570 + 2 + v_6 * 2);
            v_c = *(int far *)((char far *)g_0570 + 2 + (v_6 + 1) * 2);
            for (v_8 = v_a; v_4 < 0 && v_8 < v_c; v_8++) {
                if (PtInRect(&g_056c[v_8], *a_6) != 0)
                    v_4 = v_6;
            }
        }
    }
    return v_4;
}

/* 7:0e41 */
int far sub_7_0e41(int a_6)
{
    return *(int far *)((char far *)g_0574 + a_6 * 2);
}
