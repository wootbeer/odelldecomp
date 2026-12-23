#include "ODELL.H"

/* 7:1c1c */
int far Species_LoadPictures(int species)
{
    int ok;
    int res;

    ok = 0;
    res = LoadResource(g_dataRes, FindResource(g_dataRes, (LPSTR)(unsigned)(species + 0xbb8), MAKEINTRESOURCE(10)));
    if (res != 0) {
        g_species[species].frames = LockResource(res);
        g_species[species].image = Res_Lock(g_fishRes, (LPSTR)(unsigned)(species + 0x7d0), "IMAGE");
        if (g_species[species].frames != NULL && g_species[species].image != NULL)
            ok = 1;
    }
    return ok;
}

/* 7:1cea */
void far Species_FreePictures(int species)
{
    GlobalUnlock(HIWORD(g_species[species].frames) - 1);
    FreeResource(HIWORD(g_species[species].frames) - 1);
    if (g_species[species].image != NULL)
        Res_Free(g_species[species].image);
}
