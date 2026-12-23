#include "ODELL.H"

/* 7:1d68 */
void far Screen_LoadBackdrop(void)
{
    int id;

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
    g_backdrop = Res_Lock(g_imgRes, (LPSTR)(unsigned)id, "IMAGE");
    return;
}
