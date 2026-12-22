#include "ODELL.H"

/* 3:0c88 */
int far sub_3_0c88(long a_6, int a_a)
{
    int v_4;

    v_4 = 1;
    while ((long)a_a * ((long)(v_4 * v_4)) < a_6)
        v_4++;
    v_4 = 11 - v_4;
    if (v_4 < 1)
        v_4 = 1;
    return v_4 - 1;
}
