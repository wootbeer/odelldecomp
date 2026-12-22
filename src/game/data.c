#include "odell.h"

char g_0efa[1312];

/* 7:0000 */
void Data_Load(void)
{
    i16 v_4;
    void *v_8;
    i16 v_a;
    i16 v_c;

    g_0ef8 = GlobalAlloc(66, 82 * sizeof(Species));
    g_0ef2 = GlobalLock(g_0ef8);
    g_0ef6 = GlobalAlloc(66, 119 * sizeof(Fish));
    g_fish = GlobalLock(g_0ef6);
    v_4 = LoadResource(g_0d06, FindResource(g_0d06, MAKEINTRESOURCE(141), MAKEINTRESOURCE(10)));
    v_8 = LockResource(v_4);
    for (v_a = 0; v_a < 82; v_a++) {
        for (v_c = 0; v_c < 82; v_c++) {
            g_0ef2[v_a].eats[v_c] = *(i16 *)v_8;
            v_8 = (char *)v_8 + 2;
        }
        for (v_c = 0; v_c < 82; v_c++) {
            g_0ef2[v_a].f_0a4[v_c] = *(i16 *)v_8;
            v_8 = (char *)v_8 + 2;
        }
        for (v_c = 0; v_c < 82; v_c++) {
            g_0ef2[v_a].f_148[v_c] = *(i16 *)v_8;
            v_8 = (char *)v_8 + 2;
        }
        for (v_c = 0; v_c < 82; v_c++) {
            g_0ef2[v_a].f_1ec[v_c] = *(i16 *)v_8;
            v_8 = (char *)v_8 + 2;
        }
        g_0ef2[v_a].special = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].region = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].f_294 = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].speed = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].f_298 = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].length = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].f_29c = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].f_29e = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].f_2a0 = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].active = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].f_2a4 = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].endurance = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].f_2a8 = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].f_2aa = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].count = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].f_2ae = *(i16 *)v_8;
        v_8 = (char *)v_8 + 2;
        g_0ef2[v_a].loaded = 0;
    }
    GlobalUnlock(v_4);
    FreeResource(v_4);
}

/* 7:0365 */
void sub_7_0365(void)
{
    GlobalUnlock(g_0ef8);
    GlobalUnlock(g_0ef6);
    GlobalFree(g_0ef8);
    GlobalFree(g_0ef6);
    g_fish = NULL;
    g_0ef2 = NULL;
}
