#include "odell.h"

/* 7:1c1c */
i16 Species_LoadPictures(i16 species)
{
    i16 ok;
    i16 res;

    ok = 0;
    res = LoadResource(g_dataRes, FindResource(g_dataRes, MAKEINTRESOURCE(species + 0xbb8), MAKEINTRESOURCE(10)));
    if (res != 0) {
        g_species[species].frames = LockResource(res);
        g_species[species].image = Res_Lock(g_fishRes, MAKEINTRESOURCE(species + 0x7d0), "IMAGE");
        if (g_species[species].frames != NULL && g_species[species].image != NULL)
            ok = 1;
    }
    return ok;
}

/* 7:1cea */
void Species_FreePictures(i16 species)
{
    GlobalUnlock(GlobalHandle(g_species[species].frames));
    FreeResource(GlobalHandle(g_species[species].frames));
    if (g_species[species].image != NULL)
        Res_Free(g_species[species].image);
}
