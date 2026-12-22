#include "ODELL.H"

char far *g_0d3c;
unsigned g_0d40;
char g_0d42[16];

/* 3:025c */
int far sub_3_025c(void)
{
    int v_4;
    int v_6;
    OFSTRUCT v_8e;

    if ((g_0d40 = GlobalAlloc(66, 600)) == 0)
        return 0;
    g_0d3c = GlobalLock(g_0d40);
    if (OpenFile("RULE.LST", &v_8e, 0x4000) >= 0) {
        v_4 = OpenFile("RULE.LST", &v_8e, 32);
        if (v_4 != 0) {
            v_6 = _lread(v_4, g_0d3c, 600);
            _lclose(v_4);
        }
    }
    return 1;
}

/* 3:02e7 */
void far sub_3_02e7(void)
{
    int v_4;

    for (v_4 = 0; v_4 < 600; v_4++)
        g_0d3c[v_4] = 0;
}

/* 3:0315 */
int far sub_3_0315(void)
{
    GlobalUnlock(g_0d40);
    return GlobalFree(g_0d40) == 0;
}

/* 3:0342 */
void far sub_3_0342(int a_6, int a_8)
{
    char far *v_6;
    int v_8;

    v_6 = g_0d3c;
    v_6 = v_6 + a_8 * 10 * sizeof(RulerEntry);
    for (v_8 = 0; v_8 < 10; v_8++) {
        if (*v_6 != 0)
            SendDlgItemMessage(a_6, 0x3ee, LB_ADDSTRING, 0, (long)v_6);
        v_6 = v_6 + sizeof(RulerEntry);
    }
}

/* 3:03b1 */
void far sub_3_03b1(int a_6, int a_8)
{
    char far *v_6;
    int v_8;
    int v_a;
    int v_c;

    v_6 = g_0d3c;
    v_6 = v_6 + a_8 * 10 * sizeof(RulerEntry);
    v_c = (int)SendDlgItemMessage(a_6, 0x3ee, LB_GETCOUNT, 0, 0);
    for (v_8 = 0; v_8 < 10; v_8++) {
        if (v_8 < v_c)
            SendDlgItemMessage(a_6, 0x3ee, LB_GETTEXT, v_8, (long)v_6);
        else {
            for (v_a = 0; v_a < sizeof(RulerEntry); v_a++)
                v_6[v_a] = 0;
        }
        v_6 = v_6 + sizeof(RulerEntry);
    }
}

/* 3:0450 */
int far sub_3_0450(DWORD a_6, int a_a)
{
    char far *v_6;
    int v_8;
    int v_a;

    v_6 = g_0d3c;
    v_8 = 0;
    v_a = 0;
    v_6 = v_6 + a_a * 10 * sizeof(RulerEntry);
    do {
        if (*v_6 == 0)
            v_8 = 1;
        else {
            v_6 = v_6 + 16;
            if (*(DWORD far *)v_6 <= a_6)
                v_8 = 1;
            else {
                v_6 = v_6 + sizeof(DWORD);
                v_a++;
            }
        }
    } while (v_8 == 0 && v_a < 10);
    return v_8;
}

/* 3:04de */
void far sub_3_04de(DWORD a_6, int a_a, char far *a_c)
{
    int v_4;
    int v_6;
    OFSTRUCT v_8e;

    if (OpenFile("RULE.LST", &v_8e, 0x4000) >= 0) {
        v_4 = OpenFile("RULE.LST", &v_8e, 34);
        if (v_4 != 0) {
            v_6 = _lread(v_4, g_0d3c, 600);
            _llseek(v_4, 0, 0);
        }
    } else
        v_4 = OpenFile("RULE.LST", &v_8e, 0x1022);
    if (v_4 != 0 && v_8e.nErrCode == 0 && sub_3_062e(a_6, a_a, a_c) != 0)
        v_6 = _lwrite(v_4, g_0d3c, 600);
    _lclose(v_4);
}

/* 3:0597 */
void far sub_3_0597(void)
{
    int v_4;
    OFSTRUCT v_8c;

    if (OpenFile("RULE.LST", &v_8c, OF_EXIST) >= 0)
        v_4 = OpenFile("RULE.LST", &v_8c, 0x21);
    else
        v_4 = OpenFile("RULE.LST", &v_8c, 0x1021);
    if (v_4 != 0 && v_8c.nErrCode == 0)
        _lwrite(v_4, g_0d3c, 600);
    _lclose(v_4);
}

/* 3:060a */
char far * far sub_3_060a(int a_6)
{
    return g_0d3c + a_6 * 10 * sizeof(RulerEntry);
}

/* 3:062e */
int far sub_3_062e(DWORD a_6, int a_a, char far *a_c)
{
    char far *v_6;
    int v_8;
    int v_a;
    int v_c;
    int v_e;

    v_6 = g_0d3c;
    v_8 = 0;
    v_a = 0;
    v_6 = v_6 + a_a * 10 * sizeof(RulerEntry);
    do {
        if (*v_6 == 0)
            v_8 = 1;
        else {
            v_6 = v_6 + 16;
            if (*(DWORD far *)v_6 <= a_6) {
                v_8 = 1;
                v_6 = v_6 - 16;
            } else {
                v_6 = v_6 + sizeof(DWORD);
                v_a++;
            }
        }
    } while (v_8 == 0 && v_a < 10);
    if (v_8 != 0) {
        for (v_c = 10 - v_a - 1; v_c > 0; v_c--) {
            for (v_e = 0; v_e < 20; v_e++)
                v_6[v_c * sizeof(RulerEntry) + v_e] = v_6[(v_c - 1) * sizeof(RulerEntry) + v_e];
        }
        lstrcpy(v_6, a_c);
        v_6 = v_6 + 16;
        *(DWORD far *)v_6 = a_6;
    }
    return v_8;
}
