#include "ODELL.H"

unsigned g_0ef6;
unsigned g_0ef8;
char g_0efa[1312];

/* 7:0000 */
void far Data_Load(void)
{
    int v_4;
    void far *v_8;
    int v_a;
    int v_c;

    g_0ef8 = GlobalAlloc(66, 0xdf94);
    g_0ef2 = GlobalLock(g_0ef8);
    g_0ef6 = GlobalAlloc(66, 0x1650);
    g_fish = GlobalLock(g_0ef6);
    v_4 = LoadResource(g_0d06, FindResource(g_0d06, MAKEINTRESOURCE(141), MAKEINTRESOURCE(10)));
    v_8 = LockResource(v_4);
    for (v_a = 0; v_a < 82; v_a++) {
        for (v_c = 0; v_c < 82; v_c++) {
            g_0ef2[v_a].eats[v_c] = *(int far *)v_8;
            LOWORD(v_8) += 2;
        }
        for (v_c = 0; v_c < 82; v_c++) {
            g_0ef2[v_a].f_0a4[v_c] = *(int far *)v_8;
            LOWORD(v_8) += 2;
        }
        for (v_c = 0; v_c < 82; v_c++) {
            g_0ef2[v_a].f_148[v_c] = *(int far *)v_8;
            LOWORD(v_8) += 2;
        }
        for (v_c = 0; v_c < 82; v_c++) {
            g_0ef2[v_a].f_1ec[v_c] = *(int far *)v_8;
            LOWORD(v_8) += 2;
        }
        g_0ef2[v_a].special = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].region = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].f_294 = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].speed = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].f_298 = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].length = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].f_29c = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].f_29e = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].f_2a0 = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].active = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].f_2a4 = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].endurance = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].f_2a8 = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].f_2aa = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].count = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].f_2ae = *(int far *)v_8;
        LOWORD(v_8) += 2;
        g_0ef2[v_a].loaded = 0;
    }
    GlobalUnlock(v_4);
    FreeResource(v_4);
}

/* 7:0365 */
void far sub_7_0365(void)
{
    GlobalUnlock(g_0ef8);
    GlobalUnlock(g_0ef6);
    GlobalFree(g_0ef8);
    GlobalFree(g_0ef6);
    g_fish = NULL;
    g_0ef2 = NULL;
}
