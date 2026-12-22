#include "ODELL.H"

/* 8:1a32 */
int far sub_8_1a32(int a_6)
{
    int v_4;

    v_4 = 0;
    if (a_6 == 20)
        g_3c34[a_6].f_10 = 1;
    else
        g_3c34[a_6].f_10 = 0;
    if (a_6 == 20) {
        sub_8_1cd8();
        if (g_3c34[a_6].image == NULL) {
            g_3c34[a_6].image = g_0dcd;
            g_3c34[a_6].frames = (int far *)g_0dd1;
        }
        return 1;
    }
    if (g_3c34[a_6].image != NULL)
        v_4 = 1;
    if (v_4 == 0) {
        g_3c34[a_6].image = NULL;
        g_3c34[a_6].res = LoadResource(g_0d04, FindResource(g_0d04, (LPSTR)(unsigned)(a_6 + 0xbb8), MAKEINTRESOURCE(10)));
        if (g_3c34[a_6].res != 0) {
            g_3c34[a_6].frames = LockResource(g_3c34[a_6].res);
            g_3c34[a_6].image = Res_Lock(g_0d02, (LPSTR)(unsigned)(a_6 + 0x7d0), "IMAGE");
            if (g_3c34[a_6].image == NULL) {
                GlobalUnlock(g_3c34[a_6].res);
                FreeResource(g_3c34[a_6].res);
            } else {
                g_3c34[a_6].count = g_3c34[a_6].image->count;
                v_4 = 1;
            }
        }
    }
    return v_4;
}

/* 8:1c19 */
void far sub_8_1c19(unsigned a_6)
{
    void far *v_6;

    v_6 = MAKELONG(0, a_6);
    if (g_3c34[a_6].image != NULL) {
        if (a_6 != 20) {
            Res_Free(g_3c34[a_6].image);
            GlobalUnlock(g_3c34[a_6].res);
            FreeResource(g_3c34[a_6].res);
        }
        g_3c34[a_6].image = NULL;
        g_3c34[a_6].frames = NULL;
    }
}
