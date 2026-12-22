#include "ODELL.H"

/* 8:1cd8 */
void far sub_8_1cd8(void)
{
    g_1582[20].x = (Img_CellWidth(g_0dcd, 0) >> 2) * 3;
    g_1582[20].y = Img_CellHeight(g_0dcd, 0) >> 1;
}
