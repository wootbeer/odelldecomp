#include "odell.h"

/* 10:0ed2 */
void About_ReadProduct(HWND dlg, i16 withOwner)
{
    i16 file;
    i16 got;
    char digits[10];
    Product product;
    char text[256];

    if ((file = _lopen("PRODUCT.PF", 32)) != -1) {
        got = _lread(file, (LPSTR)&product, sizeof product);
        _lclose(file);
        if (got == 0)
            FatalAppExit(0, "Unable to read PRODUCT.PF.");
        SetWindowText(GetDlgItem(dlg, 1003), product.product);
        lstrcpy(text, "Version: ");
        lstrcat(text, itoa(product.major, digits, 10));
        lstrcat(text, ".");
        lstrcat(text, itoa(product.minor, digits, 10));
        SetWindowText(GetDlgItem(dlg, 1001), text);
        SetWindowText(GetDlgItem(dlg, 1002), product.copyright);
        SetWindowText(GetDlgItem(dlg, 1006), product.address);
        SetWindowText(GetDlgItem(dlg, 1007), product.address2);
        SetWindowText(GetDlgItem(dlg, 1004), product.phone);
        if (withOwner == 0)
            return;
        if (product.labelled == 0) {
            SetWindowText(GetDlgItem(dlg, 1012), "");
            SetWindowText(GetDlgItem(dlg, 1010), "");
        } else {
            if (lstrlen(product.owner) == 0)
                FatalAppExit(0, "This product needs to be idented with the MECC Copy/Label Utility.");
            else
                SetWindowText(GetDlgItem(dlg, 1010), product.owner);
        }
    } else {                            /* the original stops here; it is only this window's text */
        SetWindowText(GetDlgItem(dlg, 1003), "Odell Down Under");
        SetWindowText(GetDlgItem(dlg, 1001), "Version: 1.0");
        SetWindowText(GetDlgItem(dlg, 1002), "");
        SetWindowText(GetDlgItem(dlg, 1006), "");
        SetWindowText(GetDlgItem(dlg, 1007), "");
        SetWindowText(GetDlgItem(dlg, 1004), "Copyright 1994, MECC");
        SetWindowText(GetDlgItem(dlg, 1012), "");
        SetWindowText(GetDlgItem(dlg, 1010), "");
    }
}
