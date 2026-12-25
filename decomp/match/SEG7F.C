#include "ODELL.H"

/* 7:1d68 */
void far Screen_LoadBackdrop(void)
{
    int id;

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
    g_backdrop = Res_Lock(g_imgRes, (LPSTR)(unsigned)id, "IMAGE");
    return;
}
