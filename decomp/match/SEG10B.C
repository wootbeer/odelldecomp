#include "ODELL.H"

/* 10:0ed2 */
void far About_ReadProduct(HWND dlg, int withOwner)
{
    int file;
    int got;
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
    } else
        FatalAppExit(0, "Unable to open PRODUCT.PF.");
}
