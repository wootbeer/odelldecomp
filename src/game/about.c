#include "odell.h"

/* 10:0ed2 */
void sub_10_0ed2(HWND a_6, i16 a_a)
{
    i16 v_4;
    i16 v_6;
    char v_10[10];
    Product v_16e;
    char v_26e[256];

    if ((v_4 = _lopen("PRODUCT.PF", 32)) != -1) {
        v_6 = _lread(v_4, (LPSTR)&v_16e, sizeof v_16e);
        _lclose(v_4);
        if (v_6 == 0)
            FatalAppExit(0, "Unable to read PRODUCT.PF.");
        SetWindowText(GetDlgItem(a_6, 1003), v_16e.f_135);
        lstrcpy(v_26e, "Version: ");
        lstrcat(v_26e, itoa(v_16e.major, v_10, 10));
        lstrcat(v_26e, ".");
        lstrcat(v_26e, itoa(v_16e.minor, v_10, 10));
        SetWindowText(GetDlgItem(a_6, 1001), v_26e);
        SetWindowText(GetDlgItem(a_6, 1002), v_16e.f_16);
        SetWindowText(GetDlgItem(a_6, 1006), v_16e.f_3f);
        SetWindowText(GetDlgItem(a_6, 1007), v_16e.f_68);
        SetWindowText(GetDlgItem(a_6, 1004), v_16e.f_91);
        if (a_a == 0)
            return;
        if (v_16e.f_04 == 0) {
            SetWindowText(GetDlgItem(a_6, 1012), "");
            SetWindowText(GetDlgItem(a_6, 1010), "");
        } else {
            if (lstrlen(v_16e.owner) == 0)
                FatalAppExit(0, "This product needs to be idented with the MECC Copy/Label Utility.");
            else
                SetWindowText(GetDlgItem(a_6, 1010), v_16e.owner);
        }
    } else {                            /* the original stops here; it is only this window's text */
        SetWindowText(GetDlgItem(a_6, 1003), "Odell Down Under");
        SetWindowText(GetDlgItem(a_6, 1001), "Version: 1.0");
        SetWindowText(GetDlgItem(a_6, 1002), "");
        SetWindowText(GetDlgItem(a_6, 1006), "");
        SetWindowText(GetDlgItem(a_6, 1007), "");
        SetWindowText(GetDlgItem(a_6, 1004), "Copyright 1994, MECC");
        SetWindowText(GetDlgItem(a_6, 1012), "");
        SetWindowText(GetDlgItem(a_6, 1010), "");
    }
}
