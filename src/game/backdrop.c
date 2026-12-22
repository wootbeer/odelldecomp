#include "odell.h"

/* 7:1d68 */
void Screen_LoadBackdrop(void)
{
    i16 v_4;

    if (g_0ca6 != NULL)
        Res_Free(g_0ca6);
    switch (g_0cac) {
    case 0:
        v_4 = 0x3e8;
        break;
    case 1:
        v_4 = 0x3ea;
        break;
    default:
        sub_9_0ce6();
        v_4 = g_fish->screen + 0x44c;
        break;
    }
    g_0ca6 = Res_Lock(g_0cae, MAKEINTRESOURCE(v_4), "IMAGE");
    return;
}
