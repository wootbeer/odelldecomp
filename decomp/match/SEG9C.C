#include "ODELL.H"

/* 9:1a90 */
void far sub_9_1a90(long a_6, char far *a_a)
{
    unsigned v_4;
    int v_6;
    int v_8;
    int v_a;
    char v_10a[256];

    v_8 = 0;
    v_a = 0;
    ltoa(a_6, v_10a, 10);
    v_4 = lstrlen(v_10a);
    if (v_4 > 3) {
        v_6 = v_4;
        while (v_10a[v_8] != 0) {
            a_a[v_a] = v_10a[v_8];
            v_8++;
            v_a++;
            if (v_4 != v_8 && (v_4 - v_8) % 3 == 0) {
                a_a[v_a] = ',';
                v_a++;
                v_6++;
            }
        }
        a_a[v_6] = 0;
    } else
        lstrcpy(a_a, v_10a);
}
