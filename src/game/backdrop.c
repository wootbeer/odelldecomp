#include "odell.h"

/* 7:1d68 */
void Screen_LoadBackdrop(void)
{
    i16 id;

    if (g_backdrop != NULL)
        Res_Free(g_backdrop);
    switch (g_mode) {
    case 0:
        id = 0x3e8;
        break;
    case 1:
        id = 0x3ea;
        break;
    default:
        Dirty_Reset();
        id = g_fish->screen + 0x44c;
        break;
    }
    g_backdrop = Res_Lock(g_imgRes, MAKEINTRESOURCE(id), "IMAGE");
    return;
}
