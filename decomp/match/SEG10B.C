#include "ODELL.H"

/* 10:0ed2 */
void far About_ReadProduct(HWND dlg, int withOwner)
{
    int file;
    int got;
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
    } else
        FatalAppExit(0, "Unable to open PRODUCT.PF.");
}
