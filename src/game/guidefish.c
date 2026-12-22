#include "odell.h"

/* 7:1c1c */
i16 sub_7_1c1c(i16 a_6)
{
    i16 v_4;
    i16 v_6;

    v_4 = 0;
    v_6 = LoadResource(g_0d04, FindResource(g_0d04, MAKEINTRESOURCE(a_6 + 0xbb8), MAKEINTRESOURCE(10)));
    if (v_6 != 0) {
        g_0ef2[a_6].frames = LockResource(v_6);
        g_0ef2[a_6].image = Res_Lock(g_0d02, MAKEINTRESOURCE(a_6 + 0x7d0), "IMAGE");
        if (g_0ef2[a_6].frames != NULL && g_0ef2[a_6].image != NULL)
            v_4 = 1;
    }
    return v_4;
}

/* 7:1cea */
void sub_7_1cea(i16 a_6)
{
    GlobalUnlock(GlobalHandle(g_0ef2[a_6].frames));
    FreeResource(GlobalHandle(g_0ef2[a_6].frames));
    if (g_0ef2[a_6].image != NULL)
        Res_Free(g_0ef2[a_6].image);
}
