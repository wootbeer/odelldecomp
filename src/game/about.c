#include "odell.h"

/* 10:0ed2 */
void About_ReadProduct(HWND dlg, i16 withOwner)
{
    i16 file;
    i16 got;
    char digits[10];
    Product product;
    char text[256];

    if ((file = _lopen("PRODUCT.PF", OF_SHARE_DENY_WRITE | OF_READ)) != -1) {
        got = _lread(file, (LPSTR)&product, sizeof product);
        _lclose(file);
        if (got == 0)
            FatalAppExit(0, "Unable to read PRODUCT.PF.");
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_PRODUCT), product.product);
        lstrcpy(text, "Version: ");
        lstrcat(text, itoa(product.major, digits, 10));
        lstrcat(text, ".");
        lstrcat(text, itoa(product.minor, digits, 10));
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_VERSION), text);
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_COPYRIGHT), product.copyright);
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_ADDRESS), product.address);
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_ADDRESS2), product.address2);
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_PHONE), product.phone);
        if (withOwner == 0)
            return;
        if (product.labelled == 0) {
            SetWindowText(GetDlgItem(dlg, ID_ABOUT_LICENSED), "");
            SetWindowText(GetDlgItem(dlg, ID_ABOUT_OWNER), "");
        } else {
            if (lstrlen(product.owner) == 0)
                FatalAppExit(0, "This product needs to be idented with the MECC Copy/Label Utility.");
            else
                SetWindowText(GetDlgItem(dlg, ID_ABOUT_OWNER), product.owner);
        }
    } else {                            /* the original stops here; it is only this window's text */
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_PRODUCT), "Odell Down Under");
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_VERSION), "Version: 1.0");
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_COPYRIGHT), "");
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_ADDRESS), "");
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_ADDRESS2), "");
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_PHONE), "Copyright 1994, MECC");
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_LICENSED), "");
        SetWindowText(GetDlgItem(dlg, ID_ABOUT_OWNER), "");
    }
}
