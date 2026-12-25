#include "odell.h"

/* 7:1d68 */
void Screen_LoadBackdrop(void)
{
    i16 id;

    if (g_backdrop != NULL)
        Res_Free(g_backdrop);
    switch (g_mode) {
    case MODE_TITLE:
        id = IMG_TITLE;
        break;
    case MODE_RULERS:
        id = IMG_RULERS;
        break;
    default:
        Dirty_Reset();
        id = g_fish->screen + IMG_SCREENS;
        break;
    }
    g_backdrop = Res_Lock(g_imgRes, MAKEINTRESOURCE(id), "IMAGE");
    return;
}
