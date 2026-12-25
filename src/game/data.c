#include "odell.h"

char g_unused_0efa[1312];

/* 7:0000 */
void Data_Load(void)
{
    i16 res;
    void *data;
    i16 species;
    i16 i;

    g_speciesMem = GlobalAlloc(GHND, 82 * sizeof(Species));
    g_species = GlobalLock(g_speciesMem);
    g_fishMem = GlobalAlloc(GHND, 119 * sizeof(Fish));
    g_fish = GlobalLock(g_fishMem);
    res = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(RC_SPECIES), RT_RCDATA));
    data = LockResource(res);
    for (species = 0; species < SPECIES; species++) {
        for (i = 0; i < SPECIES; i++) {
            g_species[species].eats[i] = *(i16 *)data;
            data = (char *)data + 2;
        }
        for (i = 0; i < SPECIES; i++) {
            g_species[species].whenAttacked[i] = *(i16 *)data;
            data = (char *)data + 2;
        }
        for (i = 0; i < SPECIES; i++) {
            g_species[species].whenNear[i] = *(i16 *)data;
            data = (char *)data + 2;
        }
        for (i = 0; i < SPECIES; i++) {
            g_species[species].specialOn[i] = *(i16 *)data;
            data = (char *)data + 2;
        }
        g_species[species].special = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].region = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].slowSpeed = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].speed = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].fastSpeed = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].length = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].schools = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].cleaner = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].needsCleaning = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].active = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].unused_2a4 = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].endurance = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].camouflaged = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].movement = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].count = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].unused_2ae = *(i16 *)data;
        data = (char *)data + 2;
        g_species[species].loaded = 0;
    }
    GlobalUnlock(res);
    FreeResource(res);
}

/* 7:0365 */
void Data_Free(void)
{
    GlobalUnlock(g_speciesMem);
    GlobalUnlock(g_fishMem);
    GlobalFree(g_speciesMem);
    GlobalFree(g_fishMem);
    g_fish = NULL;
    g_species = NULL;
}
